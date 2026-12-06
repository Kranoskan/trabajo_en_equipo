#ifndef GREEDY_H
#define GREEDY_H

#include "algoritmos/evaluacion.h"
#include "modelo/trabajador.h"
#include "modelo/solucion.h"

#include <vector>

class greedy {
public:
    greedy(const std::vector<trabajador>& trabajadores,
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
