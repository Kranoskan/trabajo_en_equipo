#ifndef BUSQUEDA_LOCAL_H
#define BUSQUEDA_LOCAL_H

#include "algoritmos/evaluacion.h"
#include "modelo/individuo.h"
#include "modelo/solucion.h"

#include <vector>

class busqueda_local {
public:
    busqueda_local(const std::vector<trabajador>& individuos,
                   const std::vector<double>& parametros);
    void run();
    solucion getResultado() const;

private:
    std::vector<trabajador> individuos;
    std::vector<double> parametros;
    evaluacion evaluador;
};

#endif
