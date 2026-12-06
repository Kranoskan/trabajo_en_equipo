#include "algoritmos/colonia_hormigas.h"

colonia_hormigas::colonia_hormigas(
    const std::vector<trabajador>& trabajadores,
    const std::vector<double>& parametros)
    : trabajadores(trabajadores), parametros(parametros), evaluador(this->trabajadores) {}

void colonia_hormigas::run() {}

solucion colonia_hormigas::getResultado() const {
    return solucion();
}
