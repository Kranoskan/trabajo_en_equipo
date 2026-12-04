#ifndef LECTOR_H
#define LECTOR_H

#include "configuracion/configuracion.h"

#include <string>

class lector {
public:
    configuracion leerParametros(const std::string& ruta) const;

private:
    static std::string recortar(const std::string& texto);
};

#endif
