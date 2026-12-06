#include "algoritmos/greedy.h"

greedy::greedy(const std::vector<trabajador>& trabajadores,
               const std::vector<double>& parametros)
    : trabajadores(trabajadores), parametros(parametros), evaluador(this->trabajadores) {}

void greedy::run() {}

solucion greedy::getResultado() const {
    return solucion();
}
