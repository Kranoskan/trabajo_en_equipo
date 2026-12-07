#ifndef RESULTADO_EJECUCION_H
#define RESULTADO_EJECUCION_H

#include <string>
#include <vector>

using solucion = std::vector<std::vector<int>>;  

struct resultado_ejecucion {
    std::string metodo;
    double tiempoTotal = 0.0;  
    solucion matrizResultado;
};

#endif