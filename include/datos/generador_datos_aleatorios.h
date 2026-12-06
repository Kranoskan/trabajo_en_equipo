#ifndef GENERADOR_DATOS_ALEATORIOS_H
#define GENERADOR_DATOS_ALEATORIOS_H

#include "modelo/trabajador.h"

#include <list>
#include <random>

class generador_datos_aleatorios {
public:
    generador_datos_aleatorios(int maxTiempo, int numTrabajadores, int numTareas,
                               double maxTransicion);
    std::list<trabajador> getPoblacion();

private:
    int Max_tiempo;
    int Num_trabajadores;
    int Num_tareas;
    double Max_transicion;
    std::mt19937 motor;
};

#endif
