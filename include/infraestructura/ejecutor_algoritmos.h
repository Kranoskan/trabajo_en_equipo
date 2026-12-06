#ifndef EJECUTOR_ALGORITMOS_H
#define EJECUTOR_ALGORITMOS_H

#include "../configuracion/configuracion.h"
#include "../modelo/trabajador.h"

#include <vector>

class ejecutor_algoritmos {
public:
    explicit ejecutor_algoritmos(
        const std::vector<trabajador>& trabajadores);

    void ejecutar(const configuracion& parametros) const;

private:
    std::vector<trabajador> trabajadores;
};

#endif
