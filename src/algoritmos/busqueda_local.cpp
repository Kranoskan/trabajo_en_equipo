#include "algoritmos/busqueda_local.h"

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
};

solucion construirSolucionInicial(const std::vector<trabajador>& trabajadores,
                                  const evaluacion& eval, int numTareas,
                                  std::mt19937& rng) {
    const int numTrabajadores = static_cast<int>(trabajadores.size());
    solucion sol(static_cast<std::size_t>(numTrabajadores));
    std::vector<double> cargas(static_cast<std::size_t>(numTrabajadores), 0.0);

    std::vector<int> ordenTareas(static_cast<std::size_t>(numTareas));
    std::iota(ordenTareas.begin(), ordenTareas.end(), 0);
    std::shuffle(ordenTareas.begin(), ordenTareas.end(), rng);

    for (std::size_t idx = 0; idx < ordenTareas.size(); ++idx) {
        const int tarea = ordenTareas[idx];
        const int restantes = numTareas - static_cast<int>(idx);  // incluye la actual

        int vacios = 0;
        for (int w = 0; w < numTrabajadores; ++w) {
            if (sol[w].empty()) {
                ++vacios;
            }
        }

        int mejorW = -1;
        double mejorMakespan = std::numeric_limits<double>::infinity();
        double mejorCargaW = std::numeric_limits<double>::infinity();

        for (int w = 0; w < numTrabajadores; ++w) {
            // Si quedan tantas tareas como trabajadores vacíos, esta tarea
            // debe ir a un trabajador vacío
            if (!sol[w].empty() && restantes <= vacios) {
                continue;
            }

            sol[w].push_back(tarea);
            const double nuevaCarga = eval.getTiempoTrabajador(w, sol[w]);
            sol[w].pop_back();

            double makespanCand = nuevaCarga;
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

double calcularMakespanConCargas(const std::vector<double>& cargas) {
    double maxVal = 0.0;
    for (std::size_t i = 0; i < cargas.size(); ++i) {
        if (cargas[i] > maxVal) {
            maxVal = cargas[i];
        }
    }
    return maxVal;
}

// Descenso local sobre vecindario de inserciones y swaps.
// estrategia 0 = mejor vecino, 1 = primer vecino que mejora.
double descenderHastaOptimoLocal(solucion& actual,
                                 std::vector<double>& cargasActuales,
                                 const evaluacion& evaluador,
                                 int maxPasos,
                                 int estrategia) {
    const double EPS = 1e-9;
    const int numTrabajadores = static_cast<int>(actual.size());
    double makespanActual = calcularMakespanConCargas(cargasActuales);

    for (int paso = 0; paso < maxPasos; ++paso) {
        bool hayMejora = false;
        Movimiento mejorMov = {0, 0, 0, 0, 0};
        double mejorMakespanVecino = makespanActual;
        double mejorSumaAfectada = std::numeric_limits<double>::infinity();

        // Evalúa un movimiento y lo guarda si mejora al mejor vecino actual
        auto evaluarMovimiento = [&](const Movimiento& mov) {
            solucion cand = actual;
            aplicarMovimiento(cand, mov);

            const double c1 = evaluador.getTiempoTrabajador(mov.w1, cand[mov.w1]);
            const double c2 =
                (mov.w1 == mov.w2)
                    ? c1
                    : evaluador.getTiempoTrabajador(mov.w2, cand[mov.w2]);

            double ms = std::max(c1, c2);
            for (int k = 0; k < numTrabajadores; ++k) {
                if (k != mov.w1 && k != mov.w2 && cargasActuales[k] > ms) {
                    ms = cargasActuales[k];
                }
            }

            const double suma = c1 + c2;
            const bool mejora =
                (ms < makespanActual - EPS) ||
                (std::fabs(ms - makespanActual) <= EPS &&
                 suma + EPS < cargasActuales[mov.w1] + cargasActuales[mov.w2]);

            if (mejora &&
                (!hayMejora || ms < mejorMakespanVecino - EPS ||
                 (std::fabs(ms - mejorMakespanVecino) <= EPS &&
                  suma < mejorSumaAfectada))) {
                hayMejora = true;
                mejorMov = mov;
                mejorMakespanVecino = ms;
                mejorSumaAfectada = suma;
            }
        };

        for (int w1 = 0; w1 < numTrabajadores && !(estrategia == 1 && hayMejora);
             ++w1) {
            for (std::size_t pos1 = 0;
                 pos1 < actual[w1].size() && !(estrategia == 1 && hayMejora);
                 ++pos1) {
                for (int w2 = 0;
                     w2 < numTrabajadores && !(estrategia == 1 && hayMejora);
                     ++w2) {
                    // 1. Inserción en todas las posiciones de w2
                    // (no se permite vaciar a w1)
                    const bool vaciaria =
                        (w1 != w2 && actual[w1].size() == 1);
                    if (!vaciaria) {
                        const std::size_t maxIns =
                            (w1 == w2) ? actual[w2].size() - 1
                                       : actual[w2].size();
                        for (std::size_t pos2 = 0;
                             pos2 <= maxIns && !(estrategia == 1 && hayMejora);
                             ++pos2) {
                            if (w1 == w2 && pos1 == pos2) {
                                continue;
                            }
                            evaluarMovimiento(Movimiento{0, w1, pos1, w2, pos2});
                        }
                    }
                    if (estrategia == 1 && hayMejora) {
                        break;
                    }

                    // 2. Swap con todas las tareas de w2 (nunca vacía a nadie)
                    for (std::size_t pos2 = 0;
                         pos2 < actual[w2].size() &&
                         !(estrategia == 1 && hayMejora);
                         ++pos2) {
                        if (w1 == w2 && pos2 <= pos1) {
                            continue;
                        }
                        evaluarMovimiento(Movimiento{1, w1, pos1, w2, pos2});
                    }
                }
            }
        }

        if (!hayMejora) {
            break;
        }

        aplicarMovimiento(actual, mejorMov);
        cargasActuales[mejorMov.w1] =
            evaluador.getTiempoTrabajador(mejorMov.w1, actual[mejorMov.w1]);
        if (mejorMov.w1 != mejorMov.w2) {
            cargasActuales[mejorMov.w2] =
                evaluador.getTiempoTrabajador(mejorMov.w2, actual[mejorMov.w2]);
        }
        makespanActual = calcularMakespanConCargas(cargasActuales);
    }

    return makespanActual;
}

}  // namespace

busqueda_local::busqueda_local(const std::vector<trabajador>& trabajadores,
                               const std::vector<double>& parametros)
    : trabajadores(trabajadores),
      parametros(parametros),
      evaluador(this->trabajadores) {}

void busqueda_local::run() {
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
            : 200;
    const int numReinicios =
        (parametros.size() > 1 && parametros[1] >= 1.0)
            ? static_cast<int>(std::llround(parametros[1]))
            : 15;
    const int estrategia =
        (parametros.size() > 2 && std::llround(parametros[2]) == 1) ? 1 : 0;

    std::mt19937 rng(std::random_device{}());

    double mejorMakespanGlobal = std::numeric_limits<double>::infinity();

    for (int r = 0; r < numReinicios; ++r) {
        solucion actual =
            construirSolucionInicial(trabajadores, evaluador, numTareas, rng);
        std::vector<double> cargas(static_cast<std::size_t>(numTrabajadores),
                                   0.0);
        for (int w = 0; w < numTrabajadores; ++w) {
            cargas[w] = evaluador.getTiempoTrabajador(w, actual[w]);
        }

        const double makespanLocal = descenderHastaOptimoLocal(
            actual, cargas, evaluador, maxIteraciones, estrategia);

        if (makespanLocal < mejorMakespanGlobal) {
            mejorMakespanGlobal = makespanLocal;
            mejorSolucion = actual;
        }
    }
}

solucion busqueda_local::getResultado() const {
    return mejorSolucion;
}