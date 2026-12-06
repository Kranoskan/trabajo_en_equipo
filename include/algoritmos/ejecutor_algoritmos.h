#ifndef EJECUTOR_ALGORITMOS_H
#define EJECUTOR_ALGORITMOS_H

#include "algoritmos/algoritmo_genetico.h"
#include "algoritmos/busqueda_local.h"
#include "algoritmos/busqueda_tabu.h"
#include "algoritmos/colonia_hormigas.h"
#include "algoritmos/greedy.h"
#include "algoritmos/recocido_simulado.h"
#include "configuracion/configuracion.h"
#include "modelo/resultado_ejecucion.h"

#include <chrono>
#include <string>
#include <vector>

class ejecutor_algoritmos {
public:
    ejecutor_algoritmos(const std::vector<trabajador>& trabajadores,
                        const configuracion& parametros)
        : trabajadores(trabajadores), parametros(parametros) {}

    std::vector<resultado_ejecucion> ejecutar() const {
        std::vector<resultado_ejecucion> resultados;
        for (std::vector<tipo_algoritmo>::const_iterator algoritmo =
                 parametros.listaAlgoritmos.begin();
             algoritmo != parametros.listaAlgoritmos.end(); ++algoritmo) {
            switch (*algoritmo) {
            case tipo_algoritmo::greedy:
                ejecutarMetodo<greedy>(
                    "Greedy", parametros.parametrosHeuristicos.at("Greedy"),
                    resultados);
                break;
            case tipo_algoritmo::busqueda_local:
                ejecutarMetodo<busqueda_local>(
                    "Bus_local",
                    parametros.parametrosHeuristicos.at("Bus_local"),
                    resultados);
                break;
            case tipo_algoritmo::recocido_simulado:
                ejecutarMetodo<recocido_simulado>(
                    "SA", parametros.parametrosHeuristicos.at("SA"),
                    resultados);
                break;
            case tipo_algoritmo::busqueda_tabu:
                ejecutarMetodo<busqueda_tabu>(
                    "Tabu", parametros.parametrosHeuristicos.at("Tabu"),
                    resultados);
                break;
            case tipo_algoritmo::algoritmo_genetico:
                ejecutarMetodo<algoritmo_genetico>(
                    "GA", parametros.parametrosHeuristicos.at("GA"),
                    resultados);
                break;
            case tipo_algoritmo::colonia_hormigas:
                ejecutarMetodo<colonia_hormigas>(
                    "ACO", parametros.parametrosHeuristicos.at("ACO"),
                    resultados);
                break;
            }
        }
        return resultados;
    }

private:
    template <typename T>
    void ejecutarMetodo(const std::string& nombre,
                       const std::vector<double>& parametrosMetodo,
                       std::vector<resultado_ejecucion>& resultados) const {
        const std::chrono::steady_clock::time_point inicio =
            std::chrono::steady_clock::now();
        T metodo(trabajadores, parametrosMetodo);
        metodo.run();
        solucion matrizResultado = metodo.getResultado();
        const std::chrono::steady_clock::time_point fin =
            std::chrono::steady_clock::now();
        const double tiempoTotal =
            std::chrono::duration<double, std::milli>(fin - inicio).count();
        resultado_ejecucion resultado = {nombre, matrizResultado, tiempoTotal};
        resultados.push_back(resultado);
    }

    const std::vector<trabajador>& trabajadores;
    const configuracion& parametros;
};

#endif
