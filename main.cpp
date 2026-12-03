#include "generador_datos_aleatorios.h"
#include "lector.h"

#include <exception>
#include <iostream>
#include <list>

void listarIndividuos(const std::list<individuo>& poblacion) {
    for (std::list<individuo>::const_iterator it = poblacion.begin();
         it != poblacion.end(); ++it) {
        std::cout << it->ID << ": " << it->tiempo << '\n';
    }
}

int main() {
    int Max_tiempo = 0;
    int Num_individuos = 0;

    try {
        lector lectorParametros;
        lectorParametros.leerParametros("parametros.txt", Max_tiempo,
                                        Num_individuos);

        generador_datos_aleatorios generador(Max_tiempo, Num_individuos);
        const std::list<individuo> poblacion = generador.getPoblacion();
        listarIndividuos(poblacion);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
