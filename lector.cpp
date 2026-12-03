#include "lector.h"

#include <cctype>
#include <fstream>
#include <map>
#include <stdexcept>

void lector::leerParametros(const std::string& ruta, int& Max_tiempo,
                            int& Num_individuos) const {
    std::ifstream archivo(ruta.c_str());
    if (!archivo) {
        throw std::runtime_error("No se pudo abrir el fichero: " + ruta);
    }

    std::map<std::string, int> parametros;
    std::string linea;
    int numeroLinea = 0;

    while (std::getline(archivo, linea)) {
        ++numeroLinea;
        const std::string::size_type comentario = linea.find('#');
        if (comentario != std::string::npos) {
            linea.erase(comentario);
        }
        linea = recortar(linea);
        if (linea.empty()) {
            continue;
        }

        const std::string::size_type separador = linea.find('=');
        if (separador == std::string::npos ||
            linea.find('=', separador + 1) != std::string::npos) {
            throw std::runtime_error("Formato no valido en la linea " +
                                     std::to_string(numeroLinea) + " de " +
                                     ruta);
        }

        const std::string clave = recortar(linea.substr(0, separador));
        const std::string valor = recortar(linea.substr(separador + 1));
        if (clave != "Max_tiempo" && clave != "Num_individuos") {
            throw std::runtime_error("Parametro desconocido en la linea " +
                                     std::to_string(numeroLinea) + ": " +
                                     clave);
        }
        if (parametros.find(clave) != parametros.end()) {
            throw std::runtime_error("Parametro duplicado en la linea " +
                                     std::to_string(numeroLinea) + ": " +
                                     clave);
        }

        std::size_t caracteresLeidos = 0;
        int numero;
        try {
            numero = std::stoi(valor, &caracteresLeidos);
        } catch (const std::exception&) {
            throw std::runtime_error("Valor entero no valido en la linea " +
                                     std::to_string(numeroLinea));
        }
        if (caracteresLeidos != valor.size()) {
            throw std::runtime_error("Valor entero no valido en la linea " +
                                     std::to_string(numeroLinea));
        }
        parametros[clave] = numero;
    }

    const std::map<std::string, int>::const_iterator maxTiempo =
        parametros.find("Max_tiempo");
    const std::map<std::string, int>::const_iterator numIndividuos =
        parametros.find("Num_individuos");
    if (maxTiempo == parametros.end() ||
        numIndividuos == parametros.end()) {
        throw std::runtime_error(
            "Faltan Max_tiempo o Num_individuos en " + ruta);
    }
    if (maxTiempo->second <= 0 || numIndividuos->second <= 0) {
        throw std::runtime_error(
            "Max_tiempo y Num_individuos deben ser mayores que cero");
    }

    Max_tiempo = maxTiempo->second;
    Num_individuos = numIndividuos->second;
}

std::string lector::recortar(const std::string& texto) {
    std::string::size_type inicio = 0;
    while (inicio < texto.size() &&
           std::isspace(static_cast<unsigned char>(texto[inicio]))) {
        ++inicio;
    }

    std::string::size_type fin = texto.size();
    while (fin > inicio &&
           std::isspace(static_cast<unsigned char>(texto[fin - 1]))) {
        --fin;
    }
    return texto.substr(inicio, fin - inicio);
}
