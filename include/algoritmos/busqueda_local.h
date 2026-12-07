#ifndef BUSQUEDA_LOCAL_H
#define BUSQUEDA_LOCAL_H

#include "algoritmos/evaluacion.h"
#include "modelo/solucion.h"
#include "modelo/trabajador.h"

#include <vector>

class busqueda_local {
public:
    busqueda_local(const std::vector<trabajador>& trabajadores,
                   const std::vector<double>& parametros);
    void run();
    solucion getResultado() const;

private:
    std::vector<trabajador> trabajadores;
    std::vector<double> parametros;
    evaluacion evaluador;
    solucion mejorSolucion;
};

#endif
