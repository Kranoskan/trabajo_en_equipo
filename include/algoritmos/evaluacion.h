#ifndef EVALUACION_H
#define EVALUACION_H

#include "modelo/solucion.h"
#include "modelo/trabajador.h"

#include <vector>

class evaluacion {
public:
    evaluacion() = default;
    explicit evaluacion(const std::vector<trabajador>& trabajadores);

    void setTrabajadores(const std::vector<trabajador>& trabajadores);
    bool factible(const solucion& resultado) const;
    float getTiempo(const solucion& resultado) const;
    float getTiempoTrabajador(int idTrabajador,
                              const std::vector<int>& tareas) const;

private:
    std::vector<trabajador> trabajadores;
    int numTareas = 0;

    double obtenerTransicion(const trabajador& tr, int tareaAnterior,
                             int tareaActual) const;
};

#endif