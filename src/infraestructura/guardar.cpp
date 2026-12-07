#include "infraestructura/guardar.h"

#include <fstream>
#include <iomanip>
#include <stdexcept>

namespace {
void escribirMatriz(std::ostream& archivo, const solucion& matriz) {
    archivo << '"';
    for (std::size_t fila = 0; fila < matriz.size(); ++fila) {
        if (fila != 0) {
            archivo << ';';
        }
        archivo << '[';
        for (std::size_t columna = 0; columna < matriz[fila].size();
             ++columna) {
            if (columna != 0) {
                archivo << ',';
            }
            archivo << matriz[fila][columna];
        }
        archivo << ']';
    }
    archivo << '"';
}

void escribirTiemposTrabajadores(
    std::ostream& archivo, const std::vector<trabajador>& trabajadores) {
    std::size_t numTareas = 0;
    for (std::vector<trabajador>::const_iterator trabajador =
             trabajadores.begin();
         trabajador != trabajadores.end(); ++trabajador) {
        if (trabajador->tiempo_tarea.size() > numTareas) {
            numTareas = trabajador->tiempo_tarea.size();
        }
    }

    archivo << "matriz_tiempos_tarea\ntrabajador";
    for (std::size_t tarea = 0; tarea < numTareas; ++tarea) {
        archivo << ",tarea_" << tarea + 1;
    }
    archivo << '\n';

    for (std::vector<trabajador>::const_iterator trabajador =
             trabajadores.begin();
         trabajador != trabajadores.end(); ++trabajador) {
        archivo << trabajador->ID;
        for (std::vector<int>::const_iterator tiempo =
                 trabajador->tiempo_tarea.begin();
             tiempo != trabajador->tiempo_tarea.end(); ++tiempo) {
            archivo << ',' << *tiempo;
        }
        archivo << '\n';
    }
    archivo << '\n';
}

void escribirTiemposTransicion(
    std::ostream& archivo, const std::vector<trabajador>& trabajadores) {
    for (std::vector<trabajador>::const_iterator trabajador =
             trabajadores.begin();
         trabajador != trabajadores.end(); ++trabajador) {
        
        archivo << "matriz_transicion_trabajador_" << trabajador->ID << "\n";
        const std::vector<std::vector<double> >& matriz = trabajador->tiempo_transicion;
        for (std::size_t tarea = 0; tarea < matriz.size(); ++tarea) {
            archivo << ",tarea_" << tarea + 1;
        }
        archivo << '\n';

        for (std::size_t fila = 0; fila < matriz.size(); ++fila) {
            archivo << "tarea_" << fila + 1;
            for (std::size_t columna = 0; columna < matriz[fila].size();
                 ++columna) {
                archivo << ',' << matriz[fila][columna];
            }
            archivo << '\n';
        }
        archivo << '\n';
    }
}
} // namespace

void guardar(const std::vector<trabajador>& trabajadores,
             const std::vector<resultado_ejecucion>& resultados,
             const std::string& ruta) {
    std::ofstream archivo(ruta.c_str());
    if (!archivo) {
        throw std::runtime_error("No se pudo crear el fichero: " + ruta);
    }

    archivo << std::setprecision(9);
    //escribirTiemposTrabajadores(archivo, trabajadores);
    //escribirTiemposTransicion(archivo, trabajadores);

    archivo << "metodo,tiempo,matriz_resultado\n";
    for (std::vector<resultado_ejecucion>::const_iterator resultado = resultados.begin();
        resultado != resultados.end(); ++resultado) {
        archivo << resultado->metodo << ','
                << resultado->tiempoTotal << ',';
        escribirMatriz(archivo, resultado->matrizResultado);
        archivo << '\n';
    }
    if (!archivo) {
        throw std::runtime_error("No se pudo escribir el fichero: " + ruta);
    }
}
