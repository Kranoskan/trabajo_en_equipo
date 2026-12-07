#include "infraestructura/ejecutor_algoritmos.h"

#include "algoritmos/algoritmo_genetico.h"
#include "algoritmos/busqueda_local.h"
#include "algoritmos/busqueda_tabu.h"
#include "algoritmos/colonia_hormigas.h"
#include "algoritmos/greedy.h"
#include "algoritmos/recocido_simulado.h"
#include "algoritmos/evaluacion.h"
#include "algoritmos/minecraft.h"
#include "algoritmos/aleatorio.h"

namespace {
template <typename Algoritmo>
resultado_ejecucion lanzar(const std::string& nombre,
                           const std::vector<trabajador>& trabajadores,
                           const std::vector<double>& params) {
    Algoritmo metodo(trabajadores, params);
    metodo.run();

    resultado_ejecucion r;
    r.metodo = nombre;
    r.matrizResultado = metodo.getResultado();

    const evaluacion evaluador(trabajadores);
    r.tiempoTotal = evaluador.getTiempo(r.matrizResultado);
    return r;
}
}  // namespace

ejecutor_algoritmos::ejecutor_algoritmos(
    const std::vector<trabajador>& trabajadores,
    const configuracion& parametros)
    : trabajadores(trabajadores), config(parametros) {}

std::vector<resultado_ejecucion> ejecutor_algoritmos::ejecutar() const {
    std::vector<resultado_ejecucion> resultados;
    for (std::size_t i = 0; i < config.listaAlgoritmos.size(); ++i) {
        switch (config.listaAlgoritmos[i]) {
        case tipo_algoritmo::greedy:
            resultados.push_back(lanzar<greedy>(
                "Greedy", trabajadores, config.parametrosHeuristicos.at("Greedy")));
            break;
        case tipo_algoritmo::busqueda_local:
            resultados.push_back(lanzar<busqueda_local>(
                "Bus_local", trabajadores, config.parametrosHeuristicos.at("Bus_local")));
            break;
        case tipo_algoritmo::recocido_simulado:
            resultados.push_back(lanzar<recocido_simulado>(
                "SA", trabajadores, config.parametrosHeuristicos.at("SA")));
            break;
        case tipo_algoritmo::busqueda_tabu:
            resultados.push_back(lanzar<busqueda_tabu>(
                "Tabu", trabajadores, config.parametrosHeuristicos.at("Tabu")));
            break;
        case tipo_algoritmo::algoritmo_genetico:
            resultados.push_back(lanzar<algoritmo_genetico>(
                "GA", trabajadores, config.parametrosHeuristicos.at("GA")));
            break;
        case tipo_algoritmo::colonia_hormigas:
            resultados.push_back(lanzar<colonia_hormigas>(
                "ACO", trabajadores, config.parametrosHeuristicos.at("ACO")));
            break;
        case tipo_algoritmo::minecraft:
            resultados.push_back(lanzar<minecraft>(
                "MC", trabajadores, config.parametrosHeuristicos.at("MC")));
            break;
        case tipo_algoritmo::aleatorio:
            resultados.push_back(lanzar<aleatorio>(
                "Aleatorio", trabajadores, std::vector<double>()));
            break;
        }
    }
    return resultados;
}