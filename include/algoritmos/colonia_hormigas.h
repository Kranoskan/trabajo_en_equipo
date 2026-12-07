#ifndef COLONIA_HORMIGAS_H
#define COLONIA_HORMIGAS_H

#include "algoritmos/evaluacion.h"
#include "modelo/trabajador.h"
#include "modelo/solucion.h"

#include <vector>

class colonia_hormigas {
public:
    colonia_hormigas(const std::vector<trabajador>& trabajadores,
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
