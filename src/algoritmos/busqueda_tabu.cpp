#include "algoritmos/busqueda_tabu.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

namespace {

struct Movimiento {
    int tipo;  // 0 = insercion, 1 = swap
    int w1;
    std::size_t pos1;
    int w2;
    std::size_t pos2;
    int tarea1;
    int tarea2;
};

solucion construirSolucionInicial(const std::vector<trabajador>& trabajadores,
                                  const evaluacion& eval, int numTareas,
                                  std::mt19937& rng) {
    const int numTrabajadores = static_cast<int>(trabajadores.size());
    solucion sol(static_cast<std::size_t>(numTrabajadores));
    std::vector<float> cargas(static_cast<std::size_t>(numTrabajadores), 0.0f);

    std::vector<int> ordenTareas(static_cast<std::size_t>(numTareas));
    std::iota(ordenTareas.begin(), ordenTareas.end(), 0);
    std::shuffle(ordenTareas.begin(), ordenTareas.end(), rng);

    for (std::size_t idx = 0; idx < ordenTareas.size(); ++idx) {
        const int tarea = ordenTareas[idx];
        int mejorW = 0;
        float mejorMakespan = std::numeric_limits<float>::infinity();
        float mejorCargaW = std::numeric_limits<float>::infinity();

        for (int w = 0; w < numTrabajadores; ++w) {
            sol[w].push_back(tarea);
            const float nuevaCarga = eval.getTiempoTrabajador(w, sol[w]);
            sol[w].pop_back();

            float makespanCand = nuevaCarga;
            for (int otro = 0; otro < numTrabajadores; ++otro) {
                if (otro != w && cargas[otro] > makespanCand) {
                    makespanCand = cargas[otro];
                }
            }

            if (makespanCand < mejorMakespan ||
                (makespanCand == mejorMakespan && nuevaCarga < mejorCargaW)) {
                mejorMakespan = makespanCand;
                mejorCargaW = nuevaCarga;
                mejorW = w;
            }
        }

        sol[mejorW].push_back(tarea);
        cargas[mejorW] = mejorCargaW;
    }

    return sol;
}

void aplicarMovimiento(solucion& sol, const Movimiento& mov) {
    if (mov.tipo == 0) {
        // Insercion: mover tarea de (w1, pos1) a (w2, pos2)
        const int tarea = sol[mov.w1][mov.pos1];
        sol[mov.w1].erase(sol[mov.w1].begin() +
                          static_cast<std::ptrdiff_t>(mov.pos1));
        std::size_t destino = mov.pos2;
        if (mov.w1 == mov.w2 && destino > sol[mov.w2].size()) {
            destino = sol[mov.w2].size();
        }
        sol[mov.w2].insert(
            sol[mov.w2].begin() + static_cast<std::ptrdiff_t>(destino), tarea);
    } else {
        // Swap entre (w1, pos1) y (w2, pos2)
        std::swap(sol[mov.w1][mov.pos1], sol[mov.w2][mov.pos2]);
    }
}

float calcularMakespanConCargas(const std::vector<float>& cargas) {
    float maxVal = 0.0f;
    for (std::size_t i = 0; i < cargas.size(); ++i) {
        if (cargas[i] > maxVal) {
            maxVal = cargas[i];
        }
    }
    return maxVal;
}

}  // namespace

busqueda_tabu::busqueda_tabu(const std::vector<trabajador>& trabajadores,
                             const std::vector<double>& parametros)
    : trabajadores(trabajadores),
      parametros(parametros),
      evaluador(this->trabajadores) {}

void busqueda_tabu::run() {
    if (trabajadores.empty()) {
        mejorSolucion = solucion();
        return;
    }

    const int numTrabajadores = static_cast<int>(trabajadores.size());
    const int numTareas =
        static_cast<int>(trabajadores.front().tiempo_tarea.size());
    if (numTareas <= 0) {
        mejorSolucion = solucion(static_cast<std::size_t>(numTrabajadores));
        return;
    }

    const int maxIteraciones =
        (parametros.size() > 0 && parametros[0] >= 1.0)
            ? static_cast<int>(std::llround(parametros[0]))
            : 500;
    const int tenenciaTabu =
        (parametros.size() > 1 && parametros[1] >= 1.0)
            ? static_cast<int>(std::llround(parametros[1]))
            : std::max(5, numTareas / 2);
    const int tamVecindario =
        (parametros.size() > 2 && parametros[2] >= 1.0)
            ? static_cast<int>(std::llround(parametros[2]))
            : std::max(20, numTareas * 2);
    const int maxSinMejora =
        (parametros.size() > 3 && parametros[3] >= 1.0)
            ? static_cast<int>(std::llround(parametros[3]))
            : std::max(25, maxIteraciones / 4);

    std::mt19937 rng(std::random_device{}());

    solucion actual =
        construirSolucionInicial(trabajadores, evaluador, numTareas, rng);
    std::vector<float> cargasActuales(static_cast<std::size_t>(numTrabajadores),
                                      0.0f);
    for (int w = 0; w < numTrabajadores; ++w) {
        cargasActuales[w] = evaluador.getTiempoTrabajador(w, actual[w]);
    }

    mejorSolucion = actual;
    float mejorMakespan = calcularMakespanConCargas(cargasActuales);

    // Matriz tabu[tarea][trabajador]: iteracion hasta la cual esta prohibido
    // asignar 'tarea' a 'trabajador'
    std::vector<std::vector<int> > listaTabu(
        static_cast<std::size_t>(numTareas),
        std::vector<int>(static_cast<std::size_t>(numTrabajadores), 0));

    std::uniform_int_distribution<int> distTipo(0, 1);
    std::uniform_int_distribution<int> distTrab(0, numTrabajadores - 1);

    int iterSinMejora = 0;

    for (int iter = 1; iter <= maxIteraciones; ++iter) {
        bool hayCandidato = false;
        Movimiento mejorMov{0, 0, 0, 0, 0, -1, -1};
        float mejorMakespanVecino = std::numeric_limits<float>::infinity();
        float mejorCargaAfectada = std::numeric_limits<float>::infinity();

        // Identificar trabajador mas cargado para sesgar la busqueda hacia el
        int wCritico = 0;
        for (int w = 1; w < numTrabajadores; ++w) {
            if (cargasActuales[w] > cargasActuales[wCritico]) {
                wCritico = w;
            }
        }

        for (int v = 0; v < tamVecindario; ++v) {
            Movimiento mov;
            mov.tipo = distTipo(rng);

            // 50% de las veces partimos del trabajador critico para reducir el makespan
            mov.w1 = (v % 2 == 0 && !actual[wCritico].empty()) ? wCritico
                                                               : distTrab(rng);
            if (actual[mov.w1].empty()) {
                continue;
            }

            std::uniform_int_distribution<std::size_t> distPos1(
                0, actual[mov.w1].size() - 1);
            mov.pos1 = distPos1(rng);
            mov.tarea1 = actual[mov.w1][mov.pos1];
            mov.w2 = distTrab(rng);

            if (mov.tipo == 0) {
                // Insercion
                const std::size_t maxPos2 = (mov.w1 == mov.w2)
                                                ? actual[mov.w2].size() - 1
                                                : actual[mov.w2].size();
                if (mov.w1 == mov.w2 && actual[mov.w1].size() <= 1) {
                    continue;
                }
                std::uniform_int_distribution<std::size_t> distPos2(0, maxPos2);
                mov.pos2 = distPos2(rng);
                if (mov.w1 == mov.w2 && mov.pos1 == mov.pos2) {
                    continue;
                }
                mov.tarea2 = -1;
            } else {
                // Swap
                if (actual[mov.w2].empty()) {
                    continue;
                }
                if (mov.w1 == mov.w2 && actual[mov.w1].size() <= 1) {
                    continue;
                }
                std::uniform_int_distribution<std::size_t> distPos2(
                    0, actual[mov.w2].size() - 1);
                mov.pos2 = distPos2(rng);
                if (mov.w1 == mov.w2 && mov.pos1 == mov.pos2) {
                    continue;
                }
                mov.tarea2 = actual[mov.w2][mov.pos2];
            }

            // Evaluacion incremental del candidato
            solucion candidato = actual;
            aplicarMovimiento(candidato, mov);

            const float nuevaCarga1 =
                evaluador.getTiempoTrabajador(mov.w1, candidato[mov.w1]);
            const float nuevaCarga2 =
                (mov.w1 == mov.w2)
                    ? nuevaCarga1
                    : evaluador.getTiempoTrabajador(mov.w2, candidato[mov.w2]);

            float makespanCand = std::max(nuevaCarga1, nuevaCarga2);
            for (int w = 0; w < numTrabajadores; ++w) {
                if (w != mov.w1 && w != mov.w2 &&
                    cargasActuales[w] > makespanCand) {
                    makespanCand = cargasActuales[w];
                }
            }

            // Comprobar estado tabu y criterio de aspiracion
            bool esTabu = (listaTabu[mov.tarea1][mov.w2] > iter);
            if (mov.tipo == 1 && mov.tarea2 >= 0) {
                esTabu = esTabu || (listaTabu[mov.tarea2][mov.w1] > iter);
            }

            const bool cumpleAspiracion = (makespanCand < mejorMakespan);
            if (esTabu && !cumpleAspiracion) {
                continue;
            }

            const float sumaAfectada = nuevaCarga1 + nuevaCarga2;
            if (!hayCandidato || makespanCand < mejorMakespanVecino ||
                (makespanCand == mejorMakespanVecino &&
                 sumaAfectada < mejorCargaAfectada)) {
                hayCandidato = true;
                mejorMov = mov;
                mejorMakespanVecino = makespanCand;
                mejorCargaAfectada = sumaAfectada;
            }
        }

        if (hayCandidato) {
            aplicarMovimiento(actual, mejorMov);
            cargasActuales[mejorMov.w1] =
                evaluador.getTiempoTrabajador(mejorMov.w1, actual[mejorMov.w1]);
            if (mejorMov.w1 != mejorMov.w2) {
                cargasActuales[mejorMov.w2] = evaluador.getTiempoTrabajador(
                    mejorMov.w2, actual[mejorMov.w2]);
            }

            // Registrar en lista tabu el retorno de la(s) tarea(s) a su trabajador origen
            listaTabu[mejorMov.tarea1][mejorMov.w1] = iter + tenenciaTabu;
            if (mejorMov.tipo == 1 && mejorMov.tarea2 >= 0) {
                listaTabu[mejorMov.tarea2][mejorMov.w2] = iter + tenenciaTabu;
            }

            if (mejorMakespanVecino < mejorMakespan) {
                mejorMakespan = mejorMakespanVecino;
                mejorSolucion = actual;
                iterSinMejora = 0;
            } else {
                ++iterSinMejora;
            }
        } else {
            ++iterSinMejora;
        }

        // Diversificacion si hay estancamiento prolongado
        if (iterSinMejora >= maxSinMejora && numTrabajadores > 1) {
            for (int p = 0; p < 2; ++p) {
                const int wOrigen = distTrab(rng);
                const int wDestino = distTrab(rng);
                if (!actual[wOrigen].empty()) {
                    std::uniform_int_distribution<std::size_t> dPos(
                        0, actual[wOrigen].size() - 1);
                    const std::size_t idx = dPos(rng);
                    const int t = actual[wOrigen][idx];
                    actual[wOrigen].erase(actual[wOrigen].begin() +
                                          static_cast<std::ptrdiff_t>(idx));
                    actual[wDestino].push_back(t);
                }
            }
            for (int w = 0; w < numTrabajadores; ++w) {
                cargasActuales[w] =
                    evaluador.getTiempoTrabajador(w, actual[w]);
            }
            const float makespanPerturbado =
                calcularMakespanConCargas(cargasActuales);
            if (makespanPerturbado < mejorMakespan &&
                evaluador.factible(actual)) {
                mejorMakespan = makespanPerturbado;
                mejorSolucion = actual;
            }
            iterSinMejora = 0;
        }
    }
}

solucion busqueda_tabu::getResultado() const {
    return mejorSolucion;
}