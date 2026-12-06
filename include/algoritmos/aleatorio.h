#ifndef ALEATORIO_H
#define ALEATORIO_H

#include "modelo/solucion.h"
#include "modelo/trabajador.h"

#include <vector>

class aleatorio {
public:
    aleatorio(const std::vector<trabajador>& trabajadores,
              const std::vector<double>& parametros);
    void run();
    solucion getResultado() const;

private:
    std::vector<trabajador> trabajadores;
    solucion resultado;
};

#endif
