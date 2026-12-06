#include "algoritmos/greedy.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <numeric>
#include <vector>

greedy::greedy(const std::vector<trabajador>& trabajadores,
               const std::vector<double>& parametros)
    : trabajadores(trabajadores),
      parametros(parametros),
      evaluador(this->trabajadores) {}

void greedy::run() {
    const double EPS = 1e-9;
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

    // Parametros: orden de tareas, criterio de eleccion del trabajador
    const int orden = (parametros.size() > 0 && std::llround(parametros[0]) == 1) ? 1 : 2;
    const int criterio = (parametros.size() > 1 && std::llround(parametros[1]) == 2) ? 2 : 1;

    // Orden en que se procesan las tareas
    std::vector<int> ordenTareas(static_cast<std::size_t>(numTareas));
    std::iota(ordenTareas.begin(), ordenTareas.end(), 0);
    if (orden == 2) {
        std::vector<double> media(static_cast<std::size_t>(numTareas), 0.0);
        for (int t = 0; t < numTareas; ++t) {
            for (int w = 0; w < numTrabajadores; ++w) {
                media[t] += trabajadores[w].tiempo_tarea[t];
            }
            media[t] /= numTrabajadores;
        }
        std::stable_sort(ordenTareas.begin(), ordenTareas.end(),
                         [&media](int a, int b) { return media[a] > media[b]; });
    }

    solucion sol(static_cast<std::size_t>(numTrabajadores));
    std::vector<double> cargas(static_cast<std::size_t>(numTrabajadores), 0.0);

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
        double mejorPrimario = std::numeric_limits<double>::infinity();
        double mejorSecundario = std::numeric_limits<double>::infinity();
        double mejorCarga = 0.0;

        for (int w = 0; w < numTrabajadores; ++w) {
            // Si quedan tantas tareas como trabajadores vacios, esta tarea
            // debe ir a un trabajador vacio
            if (!sol[w].empty() && restantes <= vacios) {
                continue;
            }

            sol[w].push_back(tarea);
            const double nuevaCarga = evaluador.getTiempoTrabajador(w, sol[w]);
            sol[w].pop_back();

            double makespan = nuevaCarga;
            for (int otro = 0; otro < numTrabajadores; ++otro) {
                if (otro != w && cargas[otro] > makespan) {
                    makespan = cargas[otro];
                }
            }

            double primario;
            double secundario;
            if (criterio == 1) {
                primario = makespan;
                secundario = nuevaCarga;
            } else {
                primario = nuevaCarga - cargas[w];  // incremento de tiempo
                secundario = makespan;
            }

            if (primario < mejorPrimario - EPS ||
                (std::fabs(primario - mejorPrimario) <= EPS &&
                 secundario < mejorSecundario - EPS)) {
                mejorPrimario = primario;
                mejorSecundario = secundario;
                mejorCarga = nuevaCarga;
                mejorW = w;
            }
        }

        sol[mejorW].push_back(tarea);
        cargas[mejorW] = mejorCarga;
    }

    mejorSolucion = sol;
}

solucion greedy::getResultado() const {
    return mejorSolucion;
}