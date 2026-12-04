#include "algoritmos/greedy.h"

greedy::greedy(const std::vector<trabajador>& individuos,
               const std::vector<double>& parametros)
    : individuos(individuos), parametros(parametros) {}

void greedy::run() {}

solucion greedy::getResultado() const {
    return solucion();
}
