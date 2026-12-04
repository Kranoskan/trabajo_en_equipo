#include "algoritmos/recocido_simulado.h"

recocido_simulado::recocido_simulado(
    const std::vector<trabajador>& individuos,
    const std::vector<double>& parametros)
    : individuos(individuos), parametros(parametros) {}

void recocido_simulado::run() {}

solucion recocido_simulado::getResultado() const {
    return solucion();
}
