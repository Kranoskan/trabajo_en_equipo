#include "algoritmos/colonia_hormigas.h"

colonia_hormigas::colonia_hormigas(
    const std::vector<trabajador>& individuos,
    const std::vector<double>& parametros)
    : individuos(individuos), parametros(parametros) {}

void colonia_hormigas::run() {}

solucion colonia_hormigas::getResultado() const {
    return solucion();
}
