#ifndef GUARDAR_H
#define GUARDAR_H

#include "modelo/resultado_ejecucion.h"

#include <string>
#include <vector>

void guardar(const std::vector<resultado_ejecucion>& resultados,
             const std::string& ruta);

#endif
