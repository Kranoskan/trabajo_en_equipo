#include "algoritmos/recocido_simulado.h"

recocido_simulado::recocido_simulado(
    const std::vector<trabajador>& trabajadores,
    const std::vector<double>& parametros)
    : trabajadores(trabajadores), parametros(parametros), evaluador(this->trabajadores) {}

void recocido_simulado::run() {}

solucion recocido_simulado::getResultado() const {
    return solucion();
}
