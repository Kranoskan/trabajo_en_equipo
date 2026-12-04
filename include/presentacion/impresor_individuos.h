#ifndef IMPRESOR_INDIVIDUOS_H
#define IMPRESOR_INDIVIDUOS_H

#include "modelo/individuo.h"

#include <list>

class impresor_individuos {
public:
    static void listar(const std::list<trabajador>& poblacion);
};

#endif
