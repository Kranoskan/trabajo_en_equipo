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
}

void guardar(const std::vector<resultado_ejecucion>& resultados,
             const std::string& ruta) {
    std::ofstream archivo(ruta.c_str());
    if (!archivo) {
        throw std::runtime_error("No se pudo crear el fichero: " + ruta);
    }

    archivo << std::setprecision(9)
            << "metodo,tiempo_total_ms,matriz_resultado\n";
    for (std::vector<resultado_ejecucion>::const_iterator resultado =
             resultados.begin();
         resultado != resultados.end(); ++resultado) {
        archivo << resultado->metodo << ','
                << resultado->tiempoTotalMilisegundos << ',';
        escribirMatriz(archivo, resultado->matrizResultado);
        archivo << '\n';
    }
    if (!archivo) {
        throw std::runtime_error("No se pudo escribir el fichero: " + ruta);
    }
}
