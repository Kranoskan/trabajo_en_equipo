#ifndef EJECUTOR_ALGORITMOS_H
#define EJECUTOR_ALGORITMOS_H

#include "algoritmos/algoritmo_genetico.h"
#include "algoritmos/busqueda_local.h"
#include "algoritmos/busqueda_tabu.h"
#include "algoritmos/colonia_hormigas.h"
#include "algoritmos/greedy.h"
#include "algoritmos/recocido_simulado.h"
#include "configuracion/configuracion.h"

#include <vector>

class ejecutor_algoritmos {
public:
    ejecutor_algoritmos(const std::vector<trabajador>& individuos,
                        const configuracion& parametros)
        : individuos(individuos), parametros(parametros) {}

    void ejecutar() const {
        for (std::vector<tipo_algoritmo>::const_iterator algoritmo =
                 parametros.listaAlgoritmos.begin();
             algoritmo != parametros.listaAlgoritmos.end(); ++algoritmo) {
            switch (*algoritmo) {
            case tipo_algoritmo::greedy: {
                greedy metodo(individuos,
                              parametros.parametrosHeuristicos.at("Greedy"));
                metodo.run();
                (void)metodo.getResultado();
                break;
            }
            case tipo_algoritmo::busqueda_local: {
                busqueda_local metodo(
                    individuos,
                    parametros.parametrosHeuristicos.at("Bus_local"));
                metodo.run();
                (void)metodo.getResultado();
                break;
            }
            case tipo_algoritmo::recocido_simulado: {
                recocido_simulado metodo(
                    individuos, parametros.parametrosHeuristicos.at("SA"));
                metodo.run();
                (void)metodo.getResultado();
                break;
            }
            case tipo_algoritmo::busqueda_tabu: {
                busqueda_tabu metodo(
                    individuos, parametros.parametrosHeuristicos.at("Tabu"));
                metodo.run();
                (void)metodo.getResultado();
                break;
            }
            case tipo_algoritmo::algoritmo_genetico: {
                algoritmo_genetico metodo(
                    individuos, parametros.parametrosHeuristicos.at("GA"));
                metodo.run();
                (void)metodo.getResultado();
                break;
            }
            case tipo_algoritmo::colonia_hormigas: {
                colonia_hormigas metodo(
                    individuos, parametros.parametrosHeuristicos.at("ACO"));
                metodo.run();
                (void)metodo.getResultado();
                break;
            }
            }
        }
    }

private:
    const std::vector<trabajador>& individuos;
    const configuracion& parametros;
};

#endif
