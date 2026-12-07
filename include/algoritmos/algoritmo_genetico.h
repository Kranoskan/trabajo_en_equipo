#ifndef ALGORITMO_GENETICO_H
#define ALGORITMO_GENETICO_H

#include "algoritmos/evaluacion.h"
#include "modelo/trabajador.h"
#include "modelo/solucion.h"

#include <vector>

class algoritmo_genetico {
public:
    algoritmo_genetico(const std::vector<trabajador>& trabajadores,
                       const std::vector<double>& parametros);

    void run();
    solucion getResultado() const;

private:
    std::vector<trabajador> trabajadores;
    std::vector<double> parametros;
    solucion mejorSolucion;
};

#endif
