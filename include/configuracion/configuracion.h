#ifndef CONFIGURACION_H
#define CONFIGURACION_H

#include <map>
#include <string>
#include <vector>

struct configuracion {
    int maxTiempo;
    int numIndividuos;
    int numTareas;
    double maxTransicion;
    std::map<std::string, std::vector<double> > parametrosHeuristicos;
};

#endif
