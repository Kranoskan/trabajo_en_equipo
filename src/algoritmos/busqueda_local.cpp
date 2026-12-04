#include "algoritmos/busqueda_local.h"

busqueda_local::busqueda_local(const std::vector<trabajador>& individuos,
                               const std::vector<double>& parametros)
    : individuos(individuos), parametros(parametros) {}

void busqueda_local::run() {}

solucion busqueda_local::getResultado() const {
    return solucion();
}
