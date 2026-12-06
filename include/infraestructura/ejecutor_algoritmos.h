#ifndef EJECUTOR_ALGORITMOS_H
#define EJECUTOR_ALGORITMOS_H

#include "configuracion/configuracion.h"
#include "modelo/resultado_ejecucion.h"
#include "modelo/trabajador.h"

#include <vector>

class ejecutor_algoritmos {
public:
    ejecutor_algoritmos(const std::vector<trabajador>& trabajadores,
                        const configuracion& parametros);

    std::vector<resultado_ejecucion> ejecutar() const;

private:
    std::vector<trabajador> trabajadores;
    configuracion config;
};

#endif