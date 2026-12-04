#include "lector.h"

#include <cctype>
#include <cmath>
#include <fstream>
#include <limits>
#include <map>
#include <stdexcept>

void lector::leerParametros(const std::string& ruta, int& Max_tiempo,
                            int& Num_individuos, int& Num_tareas,
                            double& Max_transicion) const {
    std::ifstream archivo(ruta.c_str());
    if (!archivo) {
        throw std::runtime_error("No se pudo abrir el fichero: " + ruta);
    }

    std::map<std::string, double> parametros;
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
        if (clave != "Max_tiempo" && clave != "Num_individuos" &&
            clave != "Num_tareas" && clave != "Max_transicion") {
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
        double numero;
        try {
            numero = std::stod(valor, &caracteresLeidos);
        } catch (const std::exception&) {
            throw std::runtime_error("Valor numerico no valido en la linea " +
                                     std::to_string(numeroLinea));
        }
        if (caracteresLeidos != valor.size() || !std::isfinite(numero)) {
            throw std::runtime_error("Valor numerico no valido en la linea " +
                                     std::to_string(numeroLinea));
        }
        parametros[clave] = numero;
    }

    const std::map<std::string, double>::const_iterator maxTiempo =
        parametros.find("Max_tiempo");
    const std::map<std::string, double>::const_iterator numIndividuos =
        parametros.find("Num_individuos");
    const std::map<std::string, double>::const_iterator numTareas =
        parametros.find("Num_tareas");
    const std::map<std::string, double>::const_iterator maxTransicion =
        parametros.find("Max_transicion");
    if (maxTiempo == parametros.end() ||
        numIndividuos == parametros.end() || numTareas == parametros.end() ||
        maxTransicion == parametros.end()) {
        throw std::runtime_error(
            "Faltan Max_tiempo, Num_individuos, Num_tareas o Max_transicion en " +
            ruta);
    }
    const double maximoEntero = std::numeric_limits<int>::max();
    if (maxTiempo->second <= 0 || numIndividuos->second <= 0 ||
        numTareas->second <= 0 || maxTransicion->second < 0 ||
        maxTiempo->second > maximoEntero ||
        numIndividuos->second > maximoEntero ||
        numTareas->second > maximoEntero ||
        std::floor(maxTiempo->second) != maxTiempo->second ||
        std::floor(numIndividuos->second) != numIndividuos->second ||
        std::floor(numTareas->second) != numTareas->second) {
        throw std::runtime_error(
            "Los parametros enteros deben ser positivos y Max_transicion "
            "no puede ser negativo");
    }

    Max_tiempo = static_cast<int>(maxTiempo->second);
    Num_individuos = static_cast<int>(numIndividuos->second);
    Num_tareas = static_cast<int>(numTareas->second);
    Max_transicion = maxTransicion->second;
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
