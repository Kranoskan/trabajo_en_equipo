#ifndef BUSQUEDA_TABU_H
#define BUSQUEDA_TABU_H

#include "algoritmos/evaluacion.h"
#include "modelo/solucion.h"
#include "modelo/trabajador.h"

#include <vector>

class busqueda_tabu {
public:
    busqueda_tabu(const std::vector<trabajador>& trabajadores,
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