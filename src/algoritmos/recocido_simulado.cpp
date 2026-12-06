#include "algoritmos/recocido_simulado.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

namespace {

solucion construirSolucionInicial(const std::vector<trabajador>& trabajadores,
                                  const evaluacion& eval, int numTareas,
                                  std::mt19937& rng) {
    const int numTrabajadores = static_cast<int>(trabajadores.size());
    solucion sol(static_cast<std::size_t>(numTrabajadores));
    std::vector<double> cargas(static_cast<std::size_t>(numTrabajadores), 0.0);

    std::vector<int> ordenTareas(static_cast<std::size_t>(numTareas));
    std::iota(ordenTareas.begin(), ordenTareas.end(), 0);
    std::shuffle(ordenTareas.begin(), ordenTareas.end(), rng);

    for (int idx = 0; idx < numTareas; ++idx) {
        const int tarea = ordenTareas[idx];
        const int restantes = numTareas - idx;  // incluye la actual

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

}  // namespace

recocido_simulado::recocido_simulado(
    const std::vector<trabajador>& trabajadores,
    const std::vector<double>& parametros)
    : trabajadores(trabajadores),
      parametros(parametros),
      evaluador(this->trabajadores) {}

void recocido_simulado::run() {
    const double EPS = 1e-9;
    const double PESO_SUMA = 1e-4;  // desempate por carga total

    mejorSolucion = solucion();
    if (trabajadores.empty()) {
        return;
    }

    const int numTrabajadores = static_cast<int>(trabajadores.size());
    const int numTareas =
        static_cast<int>(trabajadores.front().tiempo_tarea.size());
    if (numTareas <= 0) {
        mejorSolucion = solucion(static_cast<std::size_t>(numTrabajadores));
        return;
    }

    // Parametros: T0, Tf, alpha, iteraciones por temperatura
    const double t0 =
        (parametros.size() > 0 && parametros[0] > 0.0) ? parametros[0] : 5.0;
    double tf =
        (parametros.size() > 1 && parametros[1] > 0.0) ? parametros[1] : 0.01;
    if (tf >= t0) {
        tf = t0 * 1e-3;
    }
    const double alpha = (parametros.size() > 2 && parametros[2] > 0.0 &&
                          parametros[2] < 1.0)
                             ? parametros[2]
                             : 0.95;
    const int iterPorTemp =
        (parametros.size() > 3 && parametros[3] >= 1.0)
            ? static_cast<int>(std::llround(parametros[3]))
            : 100;

    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<double> uni(0.0, 1.0);
    std::uniform_int_distribution<int> distTipo(0, 1);
    std::uniform_int_distribution<int> distTrab(0, numTrabajadores - 1);

    solucion actual =
        construirSolucionInicial(trabajadores, evaluador, numTareas, rng);
    std::vector<double> cargas(static_cast<std::size_t>(numTrabajadores), 0.0);
    double suma = 0.0;
    double makespan = 0.0;
    for (int w = 0; w < numTrabajadores; ++w) {
        cargas[w] = evaluador.getTiempoTrabajador(w, actual[w]);
        suma += cargas[w];
        makespan = std::max(makespan, cargas[w]);
    }
    double coste = makespan + PESO_SUMA * suma;

    mejorSolucion = actual;
    double mejorMakespan = makespan;
    double mejorCoste = coste;

    for (double temp = t0; temp > tf; temp *= alpha) {
        for (int k = 0; k < iterPorTemp; ++k) {
            // --- Generar un movimiento valido ---
            const int tipo = distTipo(rng);
            const int w1 = distTrab(rng);
            if (actual[w1].empty()) {
                continue;
            }
            std::uniform_int_distribution<std::size_t> distPos1(
                0, actual[w1].size() - 1);
            const std::size_t pos1 = distPos1(rng);
            const int w2 = distTrab(rng);
            std::size_t pos2 = 0;

            if (tipo == 0) {
                // Insercion
                if (w1 == w2 && actual[w1].size() <= 1) {
                    continue;
                }
                if (w1 != w2 && actual[w1].size() == 1) {
                    continue;  // vaciaria a w1
                }
                const std::size_t maxPos2 =
                    (w1 == w2) ? actual[w2].size() - 1 : actual[w2].size();
                std::uniform_int_distribution<std::size_t> distPos2(0, maxPos2);
                pos2 = distPos2(rng);
                if (w1 == w2 && pos1 == pos2) {
                    continue;
                }
            } else {
                // Swap
                if (actual[w2].empty()) {
                    continue;
                }
                if (w1 == w2 && actual[w1].size() <= 1) {
                    continue;
                }
                std::uniform_int_distribution<std::size_t> distPos2(
                    0, actual[w2].size() - 1);
                pos2 = distPos2(rng);
                if (w1 == w2 && pos1 == pos2) {
                    continue;
                }
            }

            // --- Aplicar guardando copias para poder deshacer ---
            const std::vector<int> copia1 = actual[w1];
            const std::vector<int> copia2 = actual[w2];

            if (tipo == 0) {
                const int tarea = actual[w1][pos1];
                actual[w1].erase(actual[w1].begin() +
                                 static_cast<std::ptrdiff_t>(pos1));
                actual[w2].insert(
                    actual[w2].begin() + static_cast<std::ptrdiff_t>(pos2),
                    tarea);
            } else {
                std::swap(actual[w1][pos1], actual[w2][pos2]);
            }

            // --- Evaluar solo los trabajadores afectados ---
            const double nuevaC1 =
                evaluador.getTiempoTrabajador(w1, actual[w1]);
            const double nuevaC2 =
                (w1 == w2) ? nuevaC1
                           : evaluador.getTiempoTrabajador(w2, actual[w2]);

            double nuevoMakespan = std::max(nuevaC1, nuevaC2);
            for (int w = 0; w < numTrabajadores; ++w) {
                if (w != w1 && w != w2 && cargas[w] > nuevoMakespan) {
                    nuevoMakespan = cargas[w];
                }
            }
            double nuevaSuma = suma - cargas[w1] + nuevaC1;
            if (w1 != w2) {
                nuevaSuma += nuevaC2 - cargas[w2];
            }
            const double nuevoCoste = nuevoMakespan + PESO_SUMA * nuevaSuma;

            // --- Criterio de aceptacion de Metropolis ---
            const double delta = nuevoCoste - coste;
            const bool acepta =
                (delta <= 0.0) || (uni(rng) < std::exp(-delta / temp));

            if (acepta) {
                cargas[w1] = nuevaC1;
                if (w1 != w2) {
                    cargas[w2] = nuevaC2;
                }
                suma = nuevaSuma;
                makespan = nuevoMakespan;
                coste = nuevoCoste;

                if (makespan < mejorMakespan - EPS ||
                    (std::fabs(makespan - mejorMakespan) <= EPS &&
                     coste < mejorCoste - EPS)) {
                    mejorMakespan = makespan;
                    mejorCoste = coste;
                    mejorSolucion = actual;
                }
            } else {
                actual[w1] = copia1;
                if (w1 != w2) {
                    actual[w2] = copia2;
                }
            }
        }
    }
}

solucion recocido_simulado::getResultado() const {
    return mejorSolucion;
}
