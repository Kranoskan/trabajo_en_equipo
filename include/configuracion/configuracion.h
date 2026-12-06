#ifndef CONFIGURACION_H
#define CONFIGURACION_H

#include <map>
#include <string>
#include <vector>

enum class tipo_algoritmo {
    greedy,
    busqueda_local,
    recocido_simulado,
    busqueda_tabu,
    algoritmo_genetico,
    colonia_hormigas,
    minecraft,
    aleatorio
};

struct configuracion {
    int maxTiempo;
    int numTrabajadores;
    int numTareas;
    double maxTransicion;
    std::string rutaGuardar;
    std::map<std::string, std::vector<double> > parametrosHeuristicos;
    std::vector<tipo_algoritmo> listaAlgoritmos;
};

#endif
