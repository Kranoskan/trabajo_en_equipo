
#include "algoritmos/evaluacion.h"

#include <algorithm>
#include <cstddef>
#include <vector>

evaluacion::evaluacion(const std::vector<trabajador>& trabajadores)
    : trabajadores(trabajadores),
      numTareas(trabajadores.empty()
                    ? 0
                    : static_cast<int>(trabajadores.front().tiempo_tarea.size())) {}

bool evaluacion::factible(const solucion& resultado) const {
    // Comprobar que existen trabajadores y tareas
    if (trabajadores.empty() || numTareas <= 0) {
        return false;
    }

    // Debe haber al menos una tarea para cada trabajador
    if (numTareas < static_cast<int>(trabajadores.size())) {
        return false;
    }

    // Debe haber una lista de tareas por trabajador
    if (resultado.size() != trabajadores.size()) {
        return false;
    }

    std::vector<bool> tareasAsignadas(
        static_cast<std::size_t>(numTareas), false);

    for (std::size_t w = 0; w < resultado.size(); ++w) {

        // Todos los trabajadores deben tener al menos una tarea
        if (resultado[w].empty()) {
            return false;
        }

        for (int tarea : resultado[w]) {

            // Comprobar que la tarea pertenece al rango válido
            if (tarea < 0 || tarea >= numTareas) {
                return false;
            }

            // Comprobar que la tarea no esté duplicada
            if (tareasAsignadas[static_cast<std::size_t>(tarea)]) {
                return false;
            }

            tareasAsignadas[static_cast<std::size_t>(tarea)] = true;
        }
    }

    // Comprobar que todas las tareas están asignadas
    for (bool asignada : tareasAsignadas) {
        if (!asignada) {
            return false;
        }
    }

    return true;
}

double evaluacion::obtenerTransicion(const trabajador& tr,
                                     int tareaAnterior,
                                     int tareaActual) const {
    if (tareaAnterior < 0 || tareaActual < 0) {
        return 0.0;
    }

    const std::size_t i = static_cast<std::size_t>(tareaAnterior);
    const std::size_t j = static_cast<std::size_t>(tareaActual);

    if (i < tr.tiempo_transicion.size() &&
        j < tr.tiempo_transicion[i].size()) {
        return tr.tiempo_transicion[i][j];
    }

    return 0.0;
}

float evaluacion::getTiempoTrabajador(
    int idTrabajador,
    const std::vector<int>& tareas) const {

    if (idTrabajador < 0 ||
        static_cast<std::size_t>(idTrabajador) >= trabajadores.size()) {
        return 0.0f;
    }

    const trabajador& tr =
        trabajadores[static_cast<std::size_t>(idTrabajador)];

    double tiempoTotal = 0.0;
    int tareaPrevia = -1;

    for (int tarea : tareas) {

        // No calcular tiempos para tareas inválidas
        if (tarea < 0 ||
            static_cast<std::size_t>(tarea) >= tr.tiempo_tarea.size()) {
            return 0.0f;
        }

        // Añadir el tiempo de transición entre tareas consecutivas
        if (tareaPrevia != -1) {
            tiempoTotal += obtenerTransicion(tr, tareaPrevia, tarea);
        }

        // Añadir el tiempo de ejecución de la tarea
        tiempoTotal += tr.tiempo_tarea[static_cast<std::size_t>(tarea)];

        tareaPrevia = tarea;
    }

    return static_cast<float>(tiempoTotal);
}

float evaluacion::getTiempo(const solucion& resultado) const {
    if (trabajadores.empty() ||
        resultado.size() != trabajadores.size()) {
        return 0.0f;
    }

    float makespan = 0.0f;

    for (std::size_t w = 0; w < resultado.size(); ++w) {
        const float tiempoW =
            getTiempoTrabajador(static_cast<int>(w), resultado[w]);

        makespan = std::max(makespan, tiempoW);
    }

    return makespan;
}
