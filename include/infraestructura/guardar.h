#ifndef GUARDAR_H
#define GUARDAR_H

#include "modelo/resultado_ejecucion.h"
#include "modelo/trabajador.h"

#include <string>
#include <vector>

void guardar(const std::vector<trabajador>& trabajadores,
             const std::vector<resultado_ejecucion>& resultados,
             const std::string& ruta);

#endif