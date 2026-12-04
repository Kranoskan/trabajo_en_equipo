#include "generador_datos_aleatorios.h"
#include "lector.h"

#include <exception>
#include <iostream>
#include <list>
#include <vector>

void listarIndividuos(const std::list<trabajador>& poblacion) {
    for (std::list<trabajador>::const_iterator it = poblacion.begin();
         it != poblacion.end(); ++it) {
        std::cout << it->ID << ": ";
        for (std::vector<int>::const_iterator tiempo =
                 it->tiempo_tarea.begin();
             tiempo != it->tiempo_tarea.end(); ++tiempo) {
            if (tiempo != it->tiempo_tarea.begin()) {
                std::cout << ", ";
            }
            std::cout << *tiempo;
        }
        std::cout << " | transiciones: ";
        for (std::vector<std::vector<double> >::const_iterator fila =
                 it->tiempo_transicion.begin();
             fila != it->tiempo_transicion.end(); ++fila) {
            std::cout << '\n';
            for (std::vector<double>::const_iterator transicion =
                     fila->begin();
                 transicion != fila->end(); ++transicion) {
                if (transicion != fila->begin()) {
                    std::cout << ", ";
                }
                std::cout << *transicion;
            }
        }
        std::cout << '\n';
    }
}

int main() {
    int Max_tiempo = 0;
    int Num_individuos = 0;
    int Num_tareas = 0;
    double Max_transicion = 0.0;

    try {
        lector lectorParametros;
        lectorParametros.leerParametros("parametros.txt", Max_tiempo,
                                        Num_individuos, Num_tareas,
                                        Max_transicion);

        generador_datos_aleatorios generador(Max_tiempo, Num_individuos,
                                             Num_tareas, Max_transicion);
        const std::list<trabajador> poblacion = generador.getPoblacion();
        //listarIndividuos(poblacion);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
