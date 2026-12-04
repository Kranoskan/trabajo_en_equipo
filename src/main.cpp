#include "algoritmos/algoritmo_genetico.h"
#include "algoritmos/busqueda_local.h"
#include "algoritmos/busqueda_tabu.h"
#include "algoritmos/colonia_hormigas.h"
#include "algoritmos/greedy.h"
#include "algoritmos/recocido_simulado.h"
#include "datos/generador_datos_aleatorios.h"
#include "infraestructura/lector.h"
#include "presentacion/impresor_individuos.h"

#include <exception>
#include <iostream>
#include <list>
#include <vector>

int main() {
    try {
        lector lectorParametros;
        const configuracion parametros =
            lectorParametros.leerParametros("config/parametros.txt");

        generador_datos_aleatorios generador(
            parametros.maxTiempo, parametros.numIndividuos,
            parametros.numTareas, parametros.maxTransicion);
        const std::list<trabajador> poblacion = generador.getPoblacion();
        const std::vector<trabajador> individuos(poblacion.begin(),
                                                 poblacion.end());

        greedy metodoGreedy(individuos,
                            parametros.parametrosHeuristicos.at("Greedy"));
        busqueda_local metodoBusquedaLocal(
            individuos, parametros.parametrosHeuristicos.at("Bus_local"));
        recocido_simulado metodoRecocidoSimulado(
            individuos, parametros.parametrosHeuristicos.at("SA"));
        busqueda_tabu metodoBusquedaTabu(
            individuos, parametros.parametrosHeuristicos.at("Tabu"));
        algoritmo_genetico metodoAlgoritmoGenetico(
            individuos, parametros.parametrosHeuristicos.at("GA"));
        colonia_hormigas metodoColoniaHormigas(
            individuos, parametros.parametrosHeuristicos.at("ACO"));

        metodoGreedy.run();
        const solucion resultadoGreedy = metodoGreedy.getResultado();
        metodoBusquedaLocal.run();
        const solucion resultadoBusquedaLocal =
            metodoBusquedaLocal.getResultado();
        metodoRecocidoSimulado.run();
        const solucion resultadoRecocidoSimulado =
            metodoRecocidoSimulado.getResultado();
        metodoBusquedaTabu.run();
        const solucion resultadoBusquedaTabu =
            metodoBusquedaTabu.getResultado();
        metodoAlgoritmoGenetico.run();
        const solucion resultadoAlgoritmoGenetico =
            metodoAlgoritmoGenetico.getResultado();
        metodoColoniaHormigas.run();
        const solucion resultadoColoniaHormigas =
            metodoColoniaHormigas.getResultado();

        (void)resultadoGreedy;
        (void)resultadoBusquedaLocal;
        (void)resultadoRecocidoSimulado;
        (void)resultadoBusquedaTabu;
        (void)resultadoAlgoritmoGenetico;
        (void)resultadoColoniaHormigas;
        // impresor_individuos::listar(poblacion);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
