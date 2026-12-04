#ifndef EVALUACION_H
#define EVALUACION_H

#include "modelo/solucion.h"

class evaluacion {
public:
    bool factible(const solucion& resultado) const;
    float getTiempo(const solucion& resultado) const;
};

#endif
