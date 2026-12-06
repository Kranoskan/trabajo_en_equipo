#include "infraestructura/ejecutor_algoritmos.h"

#include "algoritmos/algoritmo_genetico.h"
#include "algoritmos/busqueda_local.h"
#include "algoritmos/busqueda_tabu.h"
#include "algoritmos/colonia_hormigas.h"
#include "algoritmos/greedy.h"
#include "algoritmos/recocido_simulado.h"

ejecutor_algoritmos::ejecutor_algoritmos(
    const std::vector<trabajador>& trabajadores)
    : trabajadores(trabajadores) {}

void ejecutor_algoritmos::ejecutar(
    const configuracion& parametros) const {
    for (std::size_t indice = 0;
         indice < parametros.listaAlgoritmos.size(); ++indice) {
        switch (parametros.listaAlgoritmos[indice]) {
        case tipo_algoritmo::greedy: {
            greedy metodo(trabajadores,
                          parametros.parametrosHeuristicos.at("Greedy"));
            metodo.run();
            (void)metodo.getResultado();
            break;
        }
        case tipo_algoritmo::busqueda_local: {
            busqueda_local metodo(
                trabajadores, parametros.parametrosHeuristicos.at("Bus_local"));
            metodo.run();
            (void)metodo.getResultado();
            break;
        }
        case tipo_algoritmo::recocido_simulado: {
            recocido_simulado metodo(
                trabajadores, parametros.parametrosHeuristicos.at("SA"));
            metodo.run();
            (void)metodo.getResultado();
            break;
        }
        case tipo_algoritmo::busqueda_tabu: {
            busqueda_tabu metodo(trabajadores,
                                 parametros.parametrosHeuristicos.at("Tabu"));
            metodo.run();
            (void)metodo.getResultado();
            break;
        }
        case tipo_algoritmo::algoritmo_genetico: {
            algoritmo_genetico metodo(trabajadores,
                                      parametros.parametrosHeuristicos.at("GA"));
            metodo.run();
            (void)metodo.getResultado();
            break;
        }
        case tipo_algoritmo::colonia_hormigas: {
            colonia_hormigas metodo(trabajadores,
                                    parametros.parametrosHeuristicos.at("ACO"));
            metodo.run();
            (void)metodo.getResultado();
            break;
        }
        }
    }
}
