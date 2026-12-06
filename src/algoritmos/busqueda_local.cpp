#include "algoritmos/busqueda_local.h"


busqueda_local::busqueda_local(const std::vector<trabajador>& trabajadores,
                               const std::vector<double>& parametros)
    : trabajadores(trabajadores),
      parametros(parametros),
      evaluador(trabajadores) {}
      
void busqueda_local::run() {}

solucion busqueda_local::getResultado() const {
    return solucion();
}


