#ifndef TRABAJADOR_H
#define TRABAJADOR_H

#include <vector>

struct trabajador {
    int ID;
    std::vector<int> tiempo_tarea;
    std::vector<std::vector<double> > tiempo_transicion;
};

#endif
