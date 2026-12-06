#include "infraestructura/lector.h"

#include <cctype>
#include <cmath>
#include <fstream>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>

namespace {
tipo_algoritmo convertirAlgoritmo(const std::string& nombre) {
    if (nombre == "Greedy") {
        return tipo_algoritmo::greedy;
    }
    if (nombre == "Bus_local") {
        return tipo_algoritmo::busqueda_local;
    }
    if (nombre == "SA") {
        return tipo_algoritmo::recocido_simulado;
    }
    if (nombre == "Tabu") {
        return tipo_algoritmo::busqueda_tabu;
    }
    if (nombre == "GA") {
        return tipo_algoritmo::algoritmo_genetico;
    }
    if (nombre == "ACO") {
        return tipo_algoritmo::colonia_hormigas;
    }
    if (nombre == "MC") {
        return tipo_algoritmo::minecraft;
    }
    if (nombre == "Aleatorio") {
        return tipo_algoritmo::aleatorio;
    }
    throw std::invalid_argument("Algoritmo desconocido: " + nombre);
}
}

configuracion lector::leerParametros(const std::string& ruta) const {
    std::ifstream archivo(ruta.c_str());
    if (!archivo) {
        throw std::runtime_error("No se pudo abrir el fichero: " + ruta);
    }

    std::map<std::string, double> parametros;
    std::string rutaGuardar;
    bool rutaGuardarLeida = false;
    const std::set<std::string> nombresHeuristicos = {
        "Greedy", "Bus_local", "SA", "Tabu", "GA", "ACO", "MC"};
    const std::map<std::string, tipo_algoritmo> algoritmos = {
        {"Greedy", tipo_algoritmo::greedy},
        {"Bus_local", tipo_algoritmo::busqueda_local},
        {"SA", tipo_algoritmo::recocido_simulado},
        {"Tabu", tipo_algoritmo::busqueda_tabu},
        {"GA", tipo_algoritmo::algoritmo_genetico},
        {"ACO", tipo_algoritmo::colonia_hormigas},
        {"MC", tipo_algoritmo::minecraft},
        {"Aleatorio", tipo_algoritmo::aleatorio}};
    std::map<std::string, std::vector<double> > nuevosParametrosHeuristicos;
    std::vector<tipo_algoritmo> nuevosAlgoritmos;
    bool listaAlgoritmosLeida = false;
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
        if (clave == "Ruta_guardar") {
            if (rutaGuardarLeida) {
                throw std::runtime_error(
                    "Parametro duplicado en la linea " +
                    std::to_string(numeroLinea) + ": " + clave);
            }
            if (valor.empty()) {
                throw std::runtime_error(
                    "Ruta_guardar no puede estar vacia en la linea " +
                    std::to_string(numeroLinea));
            }
            rutaGuardar = valor;
            rutaGuardarLeida = true;
            continue;
        }
        if (clave == "Lista_algoritmos") {
            if (listaAlgoritmosLeida) {
                throw std::runtime_error(
                    "Parametro duplicado en la linea " +
                    std::to_string(numeroLinea) + ": " + clave);
            }
            if (valor.empty()) {
                throw std::runtime_error(
                    "La lista de algoritmos no puede estar vacia en la linea " +
                    std::to_string(numeroLinea));
            }
            std::string::size_type inicio = 0;
            while (inicio <= valor.size()) {
                const std::string::size_type separadorLista =
                    valor.find(',', inicio);
                const std::string algoritmo = recortar(valor.substr(
                    inicio, separadorLista == std::string::npos
                                ? std::string::npos
                                : separadorLista - inicio));
                if (algoritmo.empty()) {
                    throw std::runtime_error(
                        "Lista de algoritmos no valida en la linea " +
                        std::to_string(numeroLinea));
                }
                try {
                    nuevosAlgoritmos.push_back(
                        convertirAlgoritmo(algoritmo));
                } catch (const std::invalid_argument&) {
                    throw std::runtime_error(
                        "Algoritmo no valido en la linea " +
                        std::to_string(numeroLinea) + ": " + algoritmo);
                }
                if (separadorLista == std::string::npos) {
                    break;
                }
                inicio = separadorLista + 1;
            }
            listaAlgoritmosLeida = true;
            continue;
        }
        if (clave != "Max_tiempo" && clave != "Num_trabajadores" &&
            clave != "Num_tareas" && clave != "Max_transicion" &&
            clave != "Lista_algoritmos" &&
            nombresHeuristicos.find(clave) == nombresHeuristicos.end()) {
            throw std::runtime_error("Parametro desconocido en la linea " +
                                     std::to_string(numeroLinea) + ": " +
                                     clave);
        }
        if (nombresHeuristicos.find(clave) != nombresHeuristicos.end()) {
            if (nuevosParametrosHeuristicos.find(clave) !=
                nuevosParametrosHeuristicos.end()) {
                throw std::runtime_error(
                    "Parametro duplicado en la linea " +
                    std::to_string(numeroLinea) + ": " + clave);
            }

            std::vector<double> valores;
            std::string::size_type inicio = 0;
            while (inicio <= valor.size()) {
                const std::string::size_type separadorLista =
                    valor.find(',', inicio);
                const std::string elemento = recortar(valor.substr(
                    inicio, separadorLista == std::string::npos
                                ? std::string::npos
                                : separadorLista - inicio));
                if (elemento.empty()) {
                    throw std::runtime_error(
                        "Lista de parametros no valida en la linea " +
                        std::to_string(numeroLinea));
                }

                std::size_t caracteresLeidos = 0;
                double numero;
                try {
                    numero = std::stod(elemento, &caracteresLeidos);
                } catch (const std::exception&) {
                    throw std::runtime_error(
                        "Valor numerico no valido en la linea " +
                        std::to_string(numeroLinea));
                }
                if (caracteresLeidos != elemento.size() ||
                    !std::isfinite(numero)) {
                    throw std::runtime_error(
                        "Valor numerico no valido en la linea " +
                        std::to_string(numeroLinea));
                }
                valores.push_back(numero);

                if (separadorLista == std::string::npos) {
                    break;
                }
                inicio = separadorLista + 1;
            }
            nuevosParametrosHeuristicos[clave] = valores;
            continue;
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
    const std::map<std::string, double>::const_iterator numTrabajadores =
        parametros.find("Num_trabajadores");
    const std::map<std::string, double>::const_iterator numTareas =
        parametros.find("Num_tareas");
    const std::map<std::string, double>::const_iterator maxTransicion =
        parametros.find("Max_transicion");
    if (maxTiempo == parametros.end() ||
        numTrabajadores == parametros.end() || numTareas == parametros.end() ||
        maxTransicion == parametros.end()) {
        throw std::runtime_error(
            "Faltan Max_tiempo, Num_trabajadores, Num_tareas o Max_transicion en " +
            ruta);
    }
    if (nuevosParametrosHeuristicos.size() != nombresHeuristicos.size()) {
        throw std::runtime_error(
            "Faltan parametros de los metodos heuristicos en " + ruta);
    }
    if (!listaAlgoritmosLeida) {
        throw std::runtime_error("Falta Lista_algoritmos en " + ruta);
    }
    if (!rutaGuardarLeida) {
        throw std::runtime_error("Falta Ruta_guardar en " + ruta);
    }
    const double maximoEntero = std::numeric_limits<int>::max();
    if (maxTiempo->second <= 0 || numTrabajadores->second <= 0 ||
        numTareas->second <= 0 || maxTransicion->second < 0 ||
        maxTiempo->second > maximoEntero ||
        numTrabajadores->second > maximoEntero ||
        numTareas->second > maximoEntero ||
        std::floor(maxTiempo->second) != maxTiempo->second ||
        std::floor(numTrabajadores->second) != numTrabajadores->second ||
        std::floor(numTareas->second) != numTareas->second) {
        throw std::runtime_error(
            "Los parametros enteros deben ser positivos y Max_transicion "
            "no puede ser negativo");
    }

    configuracion resultado;
    resultado.maxTiempo = static_cast<int>(maxTiempo->second);
    resultado.numTrabajadores = static_cast<int>(numTrabajadores->second);
    resultado.numTareas = static_cast<int>(numTareas->second);
    resultado.maxTransicion = maxTransicion->second;
    resultado.rutaGuardar = rutaGuardar;
    resultado.parametrosHeuristicos.swap(nuevosParametrosHeuristicos);
    resultado.listaAlgoritmos.swap(nuevosAlgoritmos);
    return resultado;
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
