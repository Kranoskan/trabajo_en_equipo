#include "algoritmos/colonia_hormigas.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <random>
#include <vector>

namespace {

struct Hormiga {
    solucion sol;
    double makespan = std::numeric_limits<double>::infinity();
};

// Indice en la matriz de feromona plana: [trabajador][anterior+1][tarea]
inline std::size_t idx(int w, int anterior, int tarea, int numTareas) {
    return (static_cast<std::size_t>(w) * (numTareas + 1) +
            static_cast<std::size_t>(anterior + 1)) *
               numTareas +
           static_cast<std::size_t>(tarea);
}

Hormiga construirSolucion(const evaluacion& eval, int numTrabajadores,
                          int numTareas, const std::vector<double>& tau,
                          double alpha, double beta, double q0,
                          std::mt19937& rng) {
    Hormiga h;
    h.sol.assign(static_cast<std::size_t>(numTrabajadores), std::vector<int>());
    std::vector<double> cargas(static_cast<std::size_t>(numTrabajadores), 0.0);
    std::vector<bool> asignada(static_cast<std::size_t>(numTareas), false);
    std::uniform_real_distribution<double> uni(0.0, 1.0);

    struct Candidato {
        int w;
        int tarea;
        double carga;
        double peso;
    };
    std::vector<Candidato> cands;

    for (int paso = 0; paso < numTareas; ++paso) {
        const int restantes = numTareas - paso;
        int vacios = 0;
        for (int w = 0; w < numTrabajadores; ++w) {
            if (h.sol[w].empty()) ++vacios;
        }

        cands.clear();
        for (int w = 0; w < numTrabajadores; ++w) {
            // Si las tareas que quedan solo alcanzan para los vacios, solo ellos
            if (!h.sol[w].empty() && restantes <= vacios) continue;
            const int previa = h.sol[w].empty() ? -1 : h.sol[w].back();
            for (int t = 0; t < numTareas; ++t) {
                if (asignada[t]) continue;
                h.sol[w].push_back(t);
                const double carga = eval.getTiempoTrabajador(w, h.sol[w]);
                h.sol[w].pop_back();

                const double eta = 1.0 / std::max(carga, 1e-9);
                const double peso =
                    std::pow(tau[idx(w, previa, t, numTareas)], alpha) *
                    std::pow(eta, beta);
                cands.push_back({w, t, carga, peso});
            }
        }

        std::size_t elegido = 0;
        if (uni(rng) < q0) {
            // Explotacion: el mejor candidato
            for (std::size_t i = 1; i < cands.size(); ++i) {
                if (cands[i].peso > cands[elegido].peso) elegido = i;
            }
        } else {
            // Ruleta
            double suma = 0.0;
            for (const Candidato& c : cands) suma += c.peso;
            if (suma <= 0.0) {
                std::uniform_int_distribution<std::size_t> d(0, cands.size() - 1);
                elegido = d(rng);
            } else {
                double r = uni(rng) * suma;
                elegido = cands.size() - 1;
                for (std::size_t i = 0; i < cands.size(); ++i) {
                    r -= cands[i].peso;
                    if (r <= 0.0) {
                        elegido = i;
                        break;
                    }
                }
            }
        }

        const Candidato& c = cands[elegido];
        h.sol[c.w].push_back(c.tarea);
        cargas[c.w] = c.carga;
        asignada[c.tarea] = true;
    }

    h.makespan = *std::max_element(cargas.begin(), cargas.end());
    return h;
}

void depositar(std::vector<double>& tau, const solucion& sol, double delta,
               int numTareas) {
    for (std::size_t w = 0; w < sol.size(); ++w) {
        int previa = -1;
        for (int t : sol[w]) {
            tau[idx(static_cast<int>(w), previa, t, numTareas)] += delta;
            previa = t;
        }
    }
}

}  // namespace

colonia_hormigas::colonia_hormigas(
    const std::vector<trabajador>& trabajadores,
    const std::vector<double>& parametros)
    : trabajadores(trabajadores),
      parametros(parametros),
      evaluador(this->trabajadores) {}

void colonia_hormigas::run() {
    mejorSolucion = solucion();
    if (trabajadores.empty()) return;

    const int numTrabajadores = static_cast<int>(trabajadores.size());
    const int numTareas =
        static_cast<int>(trabajadores.front().tiempo_tarea.size());
    if (numTareas <= 0) {
        mejorSolucion = solucion(static_cast<std::size_t>(numTrabajadores));
        return;
    }

    // Parametros: hormigas, iteraciones, alpha, beta, rho, q0
    const int numHormigas = (parametros.size() > 0 && parametros[0] >= 1.0)
                                ? static_cast<int>(std::llround(parametros[0]))
                                : 20;
    const int numIteraciones =
        (parametros.size() > 1 && parametros[1] >= 1.0)
            ? static_cast<int>(std::llround(parametros[1]))
            : 100;
    const double alpha =
        (parametros.size() > 2 && parametros[2] >= 0.0) ? parametros[2] : 1.0;
    const double beta =
        (parametros.size() > 3 && parametros[3] >= 0.0) ? parametros[3] : 3.0;
    double rho = (parametros.size() > 4) ? parametros[4] : 0.1;
    rho = std::min(std::max(rho, 0.001), 1.0);
    double q0 = (parametros.size() > 5) ? parametros[5] : 0.1;
    q0 = std::min(std::max(q0, 0.0), 1.0);

    std::mt19937 rng(std::random_device{}());

    std::vector<double> tau(static_cast<std::size_t>(numTrabajadores) *
                                (numTareas + 1) * numTareas,
                            1.0);

    Hormiga mejorGlobal;

    for (int it = 0; it < numIteraciones; ++it) {
        Hormiga mejorIter;
        for (int a = 0; a < numHormigas; ++a) {
            Hormiga h = construirSolucion(evaluador, numTrabajadores, numTareas,
                                          tau, alpha, beta, q0, rng);
            if (h.makespan < mejorIter.makespan) mejorIter = h;
        }
        if (mejorIter.makespan < mejorGlobal.makespan) mejorGlobal = mejorIter;

        // Limites MAX-MIN
        const double tauMax = 1.0 / (rho * mejorGlobal.makespan);
        const double tauMin = tauMax / (2.0 * numTareas);

        // Evaporacion
        for (double& v : tau) v *= (1.0 - rho);

        // Deposito: mejor de la iteracion; cada 5 iteraciones, la mejor global
        const Hormiga& reforzada = (it % 5 == 4) ? mejorGlobal : mejorIter;
        depositar(tau, reforzada.sol, 1.0 / reforzada.makespan, numTareas);

        for (double& v : tau) v = std::min(std::max(v, tauMin), tauMax);
    }

    mejorSolucion = mejorGlobal.sol;
}

solucion colonia_hormigas::getResultado() const {
    return mejorSolucion;
}