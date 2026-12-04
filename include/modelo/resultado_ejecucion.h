#ifndef RESULTADO_EJECUCION_H
#define RESULTADO_EJECUCION_H

#include "modelo/solucion.h"

#include <string>

struct resultado_ejecucion {
    std::string metodo;
    solucion matrizResultado;
    double tiempoTotalMilisegundos;
};

#endif
