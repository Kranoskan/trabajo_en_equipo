#ifndef LECTOR_H
#define LECTOR_H

#include <string>

class lector {
public:
    void leerParametros(const std::string& ruta, int& Max_tiempo,
                        int& Num_individuos, int& Num_tareas,
                        double& Max_transicion) const;

private:
    static std::string recortar(const std::string& texto);
};

#endif
