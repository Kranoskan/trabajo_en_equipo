#ifndef EJECUTOR_ALGORITMOS_H
#define EJECUTOR_ALGORITMOS_H

#include "../configuracion/configuracion.h"
#include "../modelo/trabajador.h"

#include <vector>

class ejecutor_algoritmos {
public:
    explicit ejecutor_algoritmos(
        const std::vector<trabajador>& individuos);

    void ejecutar(const configuracion& parametros) const;

private:
    std::vector<trabajador> individuos;
};

#endif
