#include "datos/generador_datos_aleatorios.h"

#include <cmath>
#include <stdexcept>

generador_datos_aleatorios::generador_datos_aleatorios(int maxTiempo,
                                                       int numTrabajadores,
                                                       int numTareas,
                                                       double maxTransicion)
    : Max_tiempo(maxTiempo),
      Num_trabajadores(numTrabajadores),
      Num_tareas(numTareas),
      Max_transicion(maxTransicion),
      motor(std::random_device()()) {
    if (Max_tiempo <= 0 || Num_trabajadores <= 0 || Num_tareas <= 0 ||
        !std::isfinite(Max_transicion) || Max_transicion < 0) {
        throw std::invalid_argument(
            "Parametros invalidos: los enteros deben ser positivos y "
            "Max_transicion no puede ser negativo");
    }
}

std::list<trabajador> generador_datos_aleatorios::getPoblacion() {
    std::list<trabajador> poblacion;
    std::uniform_int_distribution<int> distribucion(1, Max_tiempo);
    std::uniform_real_distribution<double> distribucionTransicion(
        0.0, Max_transicion);

    for (int indice = 0; indice < Num_trabajadores; ++indice) {
        trabajador nuevo;
        nuevo.ID = indice + 1;
        nuevo.tiempo_tarea.reserve(Num_tareas);
        nuevo.tiempo_transicion.reserve(Num_tareas);
        for (int tarea = 0; tarea < Num_tareas; ++tarea) {
            nuevo.tiempo_tarea.push_back(distribucion(motor));
            nuevo.tiempo_transicion.push_back(std::vector<double>());
            std::vector<double>& fila = nuevo.tiempo_transicion.back();
            fila.reserve(Num_tareas);
            for (int siguienteTarea = 0; siguienteTarea < Num_tareas;
                 ++siguienteTarea) {
                if (Max_transicion == 0.0) {
                    fila.push_back(0.0);
                } else {
                    const double tiempo =
                        distribucionTransicion(motor);
                    fila.push_back(std::round(tiempo * 10.0) / 10.0);
                }
            }
        }
        poblacion.push_back(nuevo);
    }
    return poblacion;
}
