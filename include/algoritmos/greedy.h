#ifndef GREEDY_H
#define GREEDY_H

#include "algoritmos/evaluacion.h"
#include "modelo/trabajador.h"
#include "modelo/solucion.h"

#include <vector>

class greedy {
public:
    greedy(const std::vector<trabajador>& individuos,
           const std::vector<double>& parametros);
    void run();
    solucion getResultado() const;

private:
    std::vector<trabajador> individuos;
    std::vector<double> parametros;
    evaluacion evaluador;
};

#endif
