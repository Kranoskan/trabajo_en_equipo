#include "generador_datos_aleatorios.h"

#include <stdexcept>

generador_datos_aleatorios::generador_datos_aleatorios(int maxTiempo,
                                                       int numIndividuos)
    : Max_tiempo(maxTiempo),
      Num_individuos(numIndividuos),
      motor(std::random_device()()) {
    if (Max_tiempo <= 0 || Num_individuos <= 0) {
        throw std::invalid_argument(
            "Max_tiempo y Num_individuos deben ser mayores que cero");
    }
}

std::list<individuo> generador_datos_aleatorios::getPoblacion() {
    std::list<individuo> poblacion;
    std::uniform_int_distribution<int> distribucion(1, Max_tiempo);

    for (int indice = 0; indice < Num_individuos; ++indice) {
        individuo nuevo;
        nuevo.ID = indice + 1;
        nuevo.tiempo = distribucion(motor);
        poblacion.push_back(nuevo);
    }
    return poblacion;
}
