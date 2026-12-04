#ifndef BUSQUEDA_TABU_H
#define BUSQUEDA_TABU_H

#include "algoritmos/evaluacion.h"
#include "modelo/trabajador.h"
#include "modelo/solucion.h"

#include <vector>

class busqueda_tabu {
public:
    busqueda_tabu(const std::vector<trabajador>& individuos,
                  const std::vector<double>& parametros);
    void run();
    solucion getResultado() const;

private:
    std::vector<trabajador> individuos;
    std::vector<double> parametros;
    evaluacion evaluador;
};

#endif
