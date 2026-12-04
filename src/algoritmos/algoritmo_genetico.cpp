#include "algoritmos/algoritmo_genetico.h"

algoritmo_genetico::algoritmo_genetico(
    const std::vector<trabajador>& individuos,
    const std::vector<double>& parametros)
    : individuos(individuos), parametros(parametros) {}

void algoritmo_genetico::run() {}

solucion algoritmo_genetico::getResultado() const {
    return solucion();
}
