#include "algoritmos/aleatorio.h"

#include <cstddef>
#include <numeric>
#include <random>
#include <vector>

aleatorio::aleatorio(const std::vector<trabajador>& trabajadores,
                     const std::vector<double>&)
    : trabajadores(trabajadores) {}

void aleatorio::run() {
    resultado.assign(trabajadores.size(), std::vector<int>());
    if (trabajadores.empty()) {
        return;
    }

    const std::size_t numTareas = trabajadores.front().tiempo_tarea.size();
    std::vector<int> tareasDisponibles(numTareas);
    std::iota(tareasDisponibles.begin(), tareasDisponibles.end(), 0);

    std::mt19937 rng(std::random_device{}());
    std::size_t siguienteTarea = 0;
    while (siguienteTarea < numTareas) {
        for (std::size_t w = 0;
             w < trabajadores.size() && siguienteTarea < numTareas; ++w) {
            std::uniform_int_distribution<std::size_t> distribucion(
                0, tareasDisponibles.size() - 1);
            const std::size_t indice = distribucion(rng);
            resultado[w].push_back(tareasDisponibles[indice]);
            tareasDisponibles[indice] = tareasDisponibles.back();
            tareasDisponibles.pop_back();
            ++siguienteTarea;
        }
    }
}

solucion aleatorio::getResultado() const {
    return resultado;
}
