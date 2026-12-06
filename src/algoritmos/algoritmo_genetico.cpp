#include "algoritmos/algoritmo_genetico.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

template <typename T>
T limitar(T valor, T minimo, T maximo) {
    return std::min(std::max(valor, minimo), maximo);
}

struct Cromosoma {
    std::vector<int> permutacion;
    solucion decodificada;
    double fitness = std::numeric_limits<double>::infinity();
};

double obtenerTransicion(const trabajador& tr, int tareaAnterior, int tareaActual,
                         int numTareas) {
    if (tareaAnterior < 0 || tareaActual < 0 ||
        tareaAnterior >= numTareas || tareaActual >= numTareas) {
        return 0.0;
    }
    const std::size_t anterior = static_cast<std::size_t>(tareaAnterior);
    const std::size_t actual = static_cast<std::size_t>(tareaActual);
    if (anterior < tr.tiempo_transicion.size()) {
        const std::vector<double>& fila = tr.tiempo_transicion[anterior];
        if (actual < fila.size()) {
            return fila[actual];
        }
    }
    return 0.0;
}

double calcularTiempoTrabajador(const trabajador& tr,
                                const std::vector<int>& tareasAsignadas,
                                int numTareas) {
    double tiempoTotal = 0.0;
    int tareaPrevia = -1;
    for (int tarea : tareasAsignadas) {
        if (tarea < 0 || tarea >= numTareas ||
            static_cast<std::size_t>(tarea) >= tr.tiempo_tarea.size()) {
            continue;
        }
        if (tareaPrevia != -1) {
            tiempoTotal +=
                obtenerTransicion(tr, tareaPrevia, tarea, numTareas);
        }
        tiempoTotal += static_cast<double>(tr.tiempo_tarea[tarea]);
        tareaPrevia = tarea;
    }
    return tiempoTotal;
}

// Decodifica una permutación de tareas asignando cada tarea al trabajador
// que menor makespan produce, priorizando trabajadores sin tareas si quedan
// suficientes tareas para cubrirlos.
void decodificarYEvaluar(Cromosoma& crom,
                         const std::vector<trabajador>& trabajadores,
                         int numTareas) {
    const int numTrabajadores = static_cast<int>(trabajadores.size());
    crom.decodificada.assign(static_cast<std::size_t>(numTrabajadores),
                             std::vector<int>());
    std::vector<double> cargas(static_cast<std::size_t>(numTrabajadores), 0.0);

    const int totalTareasPerm = static_cast<int>(crom.permutacion.size());
    for (int idx = 0; idx < totalTareasPerm; ++idx) {
        const int tarea = crom.permutacion[idx];
        const int tareasRestantesIncluyendoEsta = totalTareasPerm - idx;

        int mejorTrabajador = 0;
        double mejorMakespan = std::numeric_limits<double>::infinity();
        double mejorCargaTrabajador = std::numeric_limits<double>::infinity();

        for (int w = 0; w < numTrabajadores; ++w) {
            const bool estaVacio = crom.decodificada[w].empty();
            // Evita dejar trabajadores vacíos si aún hay tareas suficientes
            // para asignar al menos una a cada trabajador restante vacío.
            int vaciosTotales = 0;
            for (const auto& lista : crom.decodificada) {
                if (lista.empty()) {
                    ++vaciosTotales;
                }
            }
            if (!estaVacio && tareasRestantesIncluyendoEsta <= vaciosTotales) {
                continue;
            }

            const int prevTarea =
                crom.decodificada[w].empty() ? -1 : crom.decodificada[w].back();
            double nuevaCarga = cargas[w];
            if (prevTarea != -1) {
                nuevaCarga +=
                    obtenerTransicion(trabajadores[w], prevTarea, tarea, numTareas);
            }
            nuevaCarga += static_cast<double>(trabajadores[w].tiempo_tarea[tarea]);

            double makespanCandidato = nuevaCarga;
            for (int otros = 0; otros < numTrabajadores; ++otros) {
                if (otros != w && cargas[otros] > makespanCandidato) {
                    makespanCandidato = cargas[otros];
                }
            }

            if (makespanCandidato < mejorMakespan ||
                (makespanCandidato == mejorMakespan &&
                 nuevaCarga < mejorCargaTrabajador)) {
                mejorMakespan = makespanCandidato;
                mejorCargaTrabajador = nuevaCarga;
                mejorTrabajador = w;
            }
        }

        crom.decodificada[mejorTrabajador].push_back(tarea);
        cargas[mejorTrabajador] = mejorCargaTrabajador;
    }

    crom.fitness = *std::max_element(cargas.begin(), cargas.end());
}

// Operador Order Crossover (OX) entre dos permutaciones del mismo tamaño.
std::vector<int> cruceOX(const std::vector<int>& padre1,
                         const std::vector<int>& padre2,
                         std::mt19937& rng) {
    const std::size_t n = padre1.size();
    std::vector<int> hijo(n, -1);
    if (n <= 1) {
        return padre1;
    }

    std::uniform_int_distribution<std::size_t> dist(0, n - 1);
    std::size_t a = dist(rng);
    std::size_t b = dist(rng);
    if (a > b) {
        std::swap(a, b);
    }

    std::vector<bool> enSubsegmento(n, false);
    for (std::size_t i = a; i <= b; ++i) {
        hijo[i] = padre1[i];
        enSubsegmento[static_cast<std::size_t>(padre1[i])] = true;
    }

    std::size_t posHijo = (b + 1) % n;
    std::size_t posPadre2 = (b + 1) % n;
    std::size_t recorridos = 0;
    while (recorridos < n) {
        const int gen = padre2[posPadre2];
        if (!enSubsegmento[static_cast<std::size_t>(gen)]) {
            while (hijo[posHijo] != -1) {
                posHijo = (posHijo + 1) % n;
            }
            hijo[posHijo] = gen;
            posHijo = (posHijo + 1) % n;
        }
        posPadre2 = (posPadre2 + 1) % n;
        ++recorridos;
    }

    return hijo;
}

// Mutación por intercambio (swap) de dos posiciones en la permutación.
void mutarSwap(std::vector<int>& perm, std::mt19937& rng) {
    if (perm.size() < 2) {
        return;
    }
    std::uniform_int_distribution<std::size_t> dist(0, perm.size() - 1);
    const std::size_t i = dist(rng);
    const std::size_t j = dist(rng);
    if (i != j) {
        std::swap(perm[i], perm[j]);
    }
}

int seleccionTorneo(const std::vector<Cromosoma>& poblacion, int tamTorneo,
                    std::mt19937& rng) {
    std::uniform_int_distribution<int> dist(
        0, static_cast<int>(poblacion.size()) - 1);
    int mejorIdx = dist(rng);
    for (int k = 1; k < tamTorneo; ++k) {
        const int candidato = dist(rng);
        if (poblacion[candidato].fitness < poblacion[mejorIdx].fitness) {
            mejorIdx = candidato;
        }
    }
    return mejorIdx;
}

}  // namespace

algoritmo_genetico::algoritmo_genetico(
    const std::vector<trabajador>& trabajadores,
    const std::vector<double>& parametros)
    : trabajadores(trabajadores), parametros(parametros) {}

void algoritmo_genetico::run() {
    if (trabajadores.empty()) {
        mejorSolucion = solucion();
        return;
    }

    const int numTareas =
        static_cast<int>(trabajadores.front().tiempo_tarea.size());
    if (numTareas <= 0) {
        mejorSolucion = solucion(trabajadores.size());
        return;
    }

    const int tamPoblacion =
        (parametros.size() > 0 && parametros[0] >= 2.0)
            ? static_cast<int>(std::llround(parametros[0]))
            : 50;
    const int numGeneraciones =
        (parametros.size() > 1 && parametros[1] >= 1.0)
            ? static_cast<int>(std::llround(parametros[1]))
            : 100;
    const double probCruce =
        (parametros.size() > 2)
            ? limitar(parametros[2], 0.0, 1.0)
            : 0.85;

    double probMutacion = 0.15;
    if (parametros.size() > 3) {
        probMutacion =
            (parametros[3] > 1.0) ? (parametros[3] / 100.0) : parametros[3];
        probMutacion = limitar(probMutacion, 0.0, 1.0);
    }

    int numElite = 1;
    if (parametros.size() > 4) {
        if (parametros[4] >= 1.0) {
            numElite = static_cast<int>(std::llround(parametros[4]));
        } else if (parametros[4] > 0.0) {
            numElite = std::max(
                1, static_cast<int>(std::floor(parametros[4] * tamPoblacion)));
        } else {
            numElite = 0;
        }
    }
    numElite = limitar(numElite, 0, std::max(0, tamPoblacion - 1));

    const int tamTorneo =
        (parametros.size() > 5 && parametros[5] >= 2.0)
            ? limitar(static_cast<int>(std::llround(parametros[5])), 2,
                      tamPoblacion)
            : std::min(3, tamPoblacion);

    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<double> probDist(0.0, 1.0);

    std::vector<int> basePerm(static_cast<std::size_t>(numTareas));
    std::iota(basePerm.begin(), basePerm.end(), 0);

    std::vector<Cromosoma> poblacion(static_cast<std::size_t>(tamPoblacion));
    for (int i = 0; i < tamPoblacion; ++i) {
        poblacion[i].permutacion = basePerm;
        std::shuffle(poblacion[i].permutacion.begin(),
                     poblacion[i].permutacion.end(), rng);
        decodificarYEvaluar(poblacion[i], trabajadores, numTareas);
    }

    auto ordenarPorFitness = [](const Cromosoma& a, const Cromosoma& b) {
        return a.fitness < b.fitness;
    };
    std::sort(poblacion.begin(), poblacion.end(), ordenarPorFitness);

    Cromosoma mejorGlobal = poblacion.front();

    for (int gen = 0; gen < numGeneraciones; ++gen) {
        std::vector<Cromosoma> nuevaPoblacion;
        nuevaPoblacion.reserve(static_cast<std::size_t>(tamPoblacion));

        for (int e = 0; e < numElite; ++e) {
            nuevaPoblacion.push_back(poblacion[e]);
        }

        while (static_cast<int>(nuevaPoblacion.size()) < tamPoblacion) {
            const int idxPadre1 = seleccionTorneo(poblacion, tamTorneo, rng);
            const int idxPadre2 = seleccionTorneo(poblacion, tamTorneo, rng);

            Cromosoma hijo;
            if (probDist(rng) < probCruce) {
                hijo.permutacion = cruceOX(poblacion[idxPadre1].permutacion,
                                           poblacion[idxPadre2].permutacion,
                                           rng);
            } else {
                hijo.permutacion = poblacion[idxPadre1].permutacion;
            }

            if (probDist(rng) < probMutacion) {
                mutarSwap(hijo.permutacion, rng);
            }

            decodificarYEvaluar(hijo, trabajadores, numTareas);
            nuevaPoblacion.push_back(std::move(hijo));
        }

        poblacion = std::move(nuevaPoblacion);
        std::sort(poblacion.begin(), poblacion.end(), ordenarPorFitness);

        if (poblacion.front().fitness < mejorGlobal.fitness) {
            mejorGlobal = poblacion.front();
        }
    }

    mejorSolucion = std::move(mejorGlobal.decodificada);
}

solucion algoritmo_genetico::getResultado() const {
    return mejorSolucion;
}