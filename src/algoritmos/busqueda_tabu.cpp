#include "algoritmos/busqueda_tabu.h"

busqueda_tabu::busqueda_tabu(const std::vector<trabajador>& individuos,
                             const std::vector<double>& parametros)
    : individuos(individuos), parametros(parametros) {}

void busqueda_tabu::run() {}

solucion busqueda_tabu::getResultado() const {
    return solucion();
}
