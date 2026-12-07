#include "algoritmos/minecraft.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

namespace {

const double EPS = 1e-9;
const double INF = std::numeric_limits<double>::infinity();
const double EXP_ETA = 2.0;   // a en score = eta^a * tau^b
const double EXP_TAU = 1.0;   // b
const double TAU_0 = 1.0;
const double TAU_MIN = 0.05;
const double TAU_MAX = 50.0;
const int T_ATRAS = 5;        // aceptaciones peores seguidas antes de volver al mejor

struct Param {
    int jugadores, presupuesto, mExp, mUso, cInv, lMax, lReinicio, kAldea,
        sEstancamiento, evalsLS;
    double phi, rMin, dR, rMax, alpha, kappa, rho, beta, t0;
};

Param leerParametros(const std::vector<double>& v, int numTareas) {
    auto val = [&](std::size_t i, double def, double minimo) {
        return (v.size() > i && v[i] >= minimo) ? v[i] : def;
    };
    Param p;
    p.jugadores = static_cast<int>(std::llround(val(0, 5, 1)));
    p.presupuesto = static_cast<int>(std::llround(val(1, 30000, 1)));
    p.mExp = static_cast<int>(
        std::llround(val(2, std::max(2.0, std::round(0.4 * numTareas)), 1)));
    p.phi = std::min(1.0, val(3, 0.3, 0.0));
    p.mUso = static_cast<int>(
        std::llround(val(4, std::max(2.0, std::round(0.75 * numTareas)), 1)));
    p.cInv = static_cast<int>(
        std::llround(val(5, 2.0 * std::max(p.mExp, p.mUso), 1)));
    p.cInv = std::max(p.cInv, std::max(p.mExp, p.mUso));
    p.lMax = static_cast<int>(std::llround(val(6, 3, 1)));
    p.lReinicio = std::max(1, (p.lMax + 1) / 2);
    p.rMin = val(7, 0.2, 1e-6);
    p.dR = val(8, 0.2, 1e-6);
    p.rMax = std::max(p.rMin, val(9, 1.0, 1e-6));
    p.alpha = val(10, 1.5, 0.0);
    p.kappa = std::min(1.0, val(11, 0.7, 0.0));
    p.rho = std::min(1.0, val(12, 0.05, 0.0));
    p.beta = val(13, 10.0, 0.0);
    p.kAldea = static_cast<int>(std::llround(val(14, 5, 1)));
    p.sEstancamiento = static_cast<int>(std::llround(val(15, 10, 1)));
    p.t0 = val(16, 2.0, 1e-6);
    p.evalsLS = static_cast<int>(std::llround(val(17, 30, 0)));
    return p;
}

// ---------------------------------------------------------------- estado
struct Estado {
    solucion s;
    std::vector<double> cargas;
    std::vector<int> asig;  // tarea -> trabajador (-1 si no esta colocada)
};

Estado estadoVacio(int W, int T) {
    Estado e;
    e.s.assign(static_cast<std::size_t>(W), std::vector<int>());
    e.cargas.assign(static_cast<std::size_t>(W), 0.0);
    e.asig.assign(static_cast<std::size_t>(T), -1);
    return e;
}

double makespanDe(const Estado& e) {
    double m = 0.0;
    for (double c : e.cargas) m = std::max(m, c);
    return m;
}

int contarVacios(const Estado& e) {
    int n = 0;
    for (const auto& l : e.s) {
        if (l.empty()) ++n;
    }
    return n;
}

// Mejor posicion de insercion de t en la lista de w. Devuelve la carga resultante.
double mejorPosicion(const Estado& e, const evaluacion& ev, int w, int t,
                     std::size_t& pos) {
    std::vector<int> v = e.s[w];
    double mejor = INF;
    pos = 0;
    for (std::size_t p = 0; p <= e.s[w].size(); ++p) {
        v.insert(v.begin() + static_cast<std::ptrdiff_t>(p), t);
        const double c = ev.getTiempoTrabajador(w, v);
        v.erase(v.begin() + static_cast<std::ptrdiff_t>(p));
        if (c < mejor - EPS) {
            mejor = c;
            pos = p;
        }
    }
    return mejor;
}

void colocar(Estado& e, const evaluacion& ev, int w, int t, std::size_t pos) {
    e.s[w].insert(e.s[w].begin() + static_cast<std::ptrdiff_t>(pos), t);
    e.cargas[w] = ev.getTiempoTrabajador(w, e.s[w]);
    e.asig[t] = w;
}

void quitar(Estado& e, const evaluacion& ev, int t) {
    const int w = e.asig[t];
    if (w < 0) return;
    std::vector<int>& l = e.s[w];
    l.erase(std::find(l.begin(), l.end(), t));
    e.cargas[w] = ev.getTiempoTrabajador(w, l);
    e.asig[t] = -1;
}

int ruleta(const std::vector<double>& pesos, std::mt19937& rng) {
    double suma = 0.0;
    for (double x : pesos) suma += x;
    if (suma <= 0.0) {
        std::uniform_int_distribution<int> d(
            0, static_cast<int>(pesos.size()) - 1);
        return d(rng);
    }
    std::uniform_real_distribution<double> u(0.0, suma);
    double r = u(rng);
    int ultimo = 0;
    for (std::size_t i = 0; i < pesos.size(); ++i) {
        if (pesos[i] <= 0.0) continue;
        ultimo = static_cast<int>(i);
        r -= pesos[i];
        if (r <= 0.0) return ultimo;
    }
    return ultimo;
}

// Coloca las tareas libres de forma voraz aleatorizada (lista de rcl mejores
// trabajadores). Nadie se queda sin tareas si hay suficientes.
void colocarLibres(Estado& e, const evaluacion& ev, std::vector<int> libres,
                   int rcl, std::mt19937& rng) {
    std::shuffle(libres.begin(), libres.end(), rng);
    const int W = static_cast<int>(e.s.size());
    struct Op {
        int w;
        std::size_t pos;
        double carga;
        double ms;
    };
    for (std::size_t i = 0; i < libres.size(); ++i) {
        const int t = libres[i];
        const int restantes = static_cast<int>(libres.size() - i);
        const int vacios = contarVacios(e);
        std::vector<Op> ops;
        for (int w = 0; w < W; ++w) {
            if (!e.s[w].empty() && restantes <= vacios) continue;
            std::size_t pos = 0;
            const double c = mejorPosicion(e, ev, w, t, pos);
            double ms = c;
            for (int o = 0; o < W; ++o) {
                if (o != w) ms = std::max(ms, e.cargas[o]);
            }
            ops.push_back(Op{w, pos, c, ms});
        }
        std::sort(ops.begin(), ops.end(), [](const Op& a, const Op& b) {
            return a.ms < b.ms || (a.ms == b.ms && a.carga < b.carga);
        });
        const std::size_t lim =
            std::min(ops.size(), static_cast<std::size_t>(std::max(1, rcl)));
        std::uniform_int_distribution<std::size_t> d(0, lim - 1);
        const Op o = ops[d(rng)];
        colocar(e, ev, o.w, t, o.pos);
    }
}

// Si queda algun trabajador vacio, le mueve la tarea que menos empeora el makespan.
void repararVacios(Estado& e, const evaluacion& ev) {
    const int W = static_cast<int>(e.s.size());
    for (int w = 0; w < W; ++w) {
        if (!e.s[w].empty()) continue;
        int mejorT = -1;
        double mejorMs = INF;
        for (int w2 = 0; w2 < W; ++w2) {
            if (e.s[w2].size() <= 1) continue;
            for (std::size_t k = 0; k < e.s[w2].size(); ++k) {
                const int t = e.s[w2][k];
                std::vector<int> sin = e.s[w2];
                sin.erase(sin.begin() + static_cast<std::ptrdiff_t>(k));
                const std::vector<int> solo(1, t);
                double ms = std::max(ev.getTiempoTrabajador(w2, sin),
                                     ev.getTiempoTrabajador(w, solo));
                for (int o = 0; o < W; ++o) {
                    if (o != w && o != w2) ms = std::max(ms, e.cargas[o]);
                }
                if (ms < mejorMs) {
                    mejorMs = ms;
                    mejorT = t;
                }
            }
        }
        if (mejorT < 0) return;  // no hay tareas suficientes
        quitar(e, ev, mejorT);
        colocar(e, ev, w, mejorT, 0);
    }
}

// Derriba n tareas, con mas probabilidad las de peor eficiencia.
std::vector<int> derribar(Estado& e, const evaluacion& ev, int n, int T,
                          const std::vector<double>& eta, std::mt19937& rng) {
    std::vector<int> colocadas;
    std::vector<double> pesos;
    for (int t = 0; t < T; ++t) {
        if (e.asig[t] >= 0) {
            colocadas.push_back(t);
            pesos.push_back(1.0 / std::max(eta[e.asig[t] * T + t], 1e-6));
        }
    }
    std::vector<int> quitadas;
    n = std::min(n, static_cast<int>(colocadas.size()));
    for (int k = 0; k < n; ++k) {
        const int idx = ruleta(pesos, rng);
        quitadas.push_back(colocadas[idx]);
        quitar(e, ev, colocadas[idx]);
        pesos[idx] = 0.0;
    }
    return quitadas;
}

// ---------------------------------------------------------------- contexto
struct Contexto {
    Contexto(const evaluacion& ev_, int W_, int T_, const Param& p_,
             std::mt19937& rng_)
        : ev(ev_), W(W_), T(T_), p(p_), rng(rng_), evals(0) {}
    const evaluacion& ev;
    int W;
    int T;
    Param p;
    std::mt19937& rng;
    long long evals;
    std::vector<double> eta;
    std::vector<double> dist;
};

struct Jugador {
    Estado casa;
    double casaMs = INF;
    Estado mejor;
    double mejorMs = INF;
    int vidas = 0;
    double radio = 0.0;
    std::vector<int> inventario;
    std::vector<double> tau;
    int sinMejora = 0;
    int peoresSeguidas = 0;
};

struct Entrada {
    Estado sol;
    double ms;
};

// ---------------------------------------------------------------- Fase A
// Devuelve false si el jugador muere (pierde solo la carga de la expedicion).
bool explorar(Contexto& c, Jugador& j, std::vector<int>& carga) {
    const int W = c.W;
    const int T = c.T;
    const int N = W * T;
    std::vector<bool> excluido(static_cast<std::size_t>(N), false);
    for (int e = 0; e < N; ++e) {
        if (j.casa.asig[e % T] == e / T) excluido[e] = true;  // ya esta en la casa
    }
    for (int e : j.inventario) excluido[e] = true;            // ya esta en el inventario

    // Materiales gratis: muestreo proporcional a tau
    const int gratis = static_cast<int>(std::lround(c.p.phi * c.p.mExp));
    for (int g = 0; g < gratis; ++g) {
        std::vector<double> pesos(static_cast<std::size_t>(N), 0.0);
        bool alguno = false;
        for (int e = 0; e < N; ++e) {
            if (!excluido[e]) {
                pesos[e] = j.tau[e];
                alguno = true;
            }
        }
        if (!alguno) break;
        const int e = ruleta(pesos, c.rng);
        carga.push_back(e);
        excluido[e] = true;
    }

    // Recogida con riesgo
    std::uniform_real_distribution<double> uni(0.0, 1.0);
    const int pasosMax = 4 * c.p.mExp;
    int pasos = 0;
    while (static_cast<int>(carga.size()) < c.p.mExp && pasos < pasosMax) {
        ++pasos;
        const double dTirada = uni(c.rng) * j.radio;
        std::vector<double> pesos(static_cast<std::size_t>(N), 0.0);
        bool alguno = false;
        for (int e = 0; e < N; ++e) {  // anillo alrededor de la tirada
            if (excluido[e] || c.dist[e] > j.radio + EPS) continue;
            if (std::fabs(c.dist[e] - dTirada) <= 0.1) {
                pesos[e] = c.eta[e];
                alguno = true;
            }
        }
        if (!alguno) {  // si el anillo esta vacio, cualquiera dentro del radio
            for (int e = 0; e < N; ++e) {
                if (excluido[e] || c.dist[e] > j.radio + EPS) continue;
                pesos[e] = c.eta[e];
                alguno = true;
            }
        }
        if (!alguno) break;

        const int e = ruleta(pesos, c.rng);
        const double media = c.p.alpha * c.dist[e];
        if (media > 0.0) {
            std::poisson_distribution<int> pois(media);
            j.vidas -= pois(c.rng);
        }
        if (j.vidas <= 0) {
            carga.clear();
            j.vidas = c.p.lReinicio;
            return false;
        }
        carga.push_back(e);
        excluido[e] = true;
    }
    return true;
}

// ---------------------------------------------------------------- Fase B
void busquedaLocalCorta(Contexto& c, Estado& e, double& ms) {
    for (int k = 0; k < c.p.evalsLS && c.W > 1; ++k) {
        ++c.evals;
        int wc = 0;
        for (int w = 1; w < c.W; ++w) {
            if (e.cargas[w] > e.cargas[wc]) wc = w;
        }
        if (e.s[wc].size() <= 1) break;
        std::uniform_int_distribution<std::size_t> dp(0, e.s[wc].size() - 1);
        const std::size_t k1 = dp(c.rng);
        const int t = e.s[wc][k1];
        std::uniform_int_distribution<int> dw(0, c.W - 2);
        int w2 = dw(c.rng);
        if (w2 >= wc) ++w2;

        std::vector<int> sin = e.s[wc];
        sin.erase(sin.begin() + static_cast<std::ptrdiff_t>(k1));
        const double c1 = c.ev.getTiempoTrabajador(wc, sin);
        std::size_t pos2 = 0;
        const double c2 = mejorPosicion(e, c.ev, w2, t, pos2);
        double nms = std::max(c1, c2);
        for (int o = 0; o < c.W; ++o) {
            if (o != wc && o != w2) nms = std::max(nms, e.cargas[o]);
        }
        if (nms < ms - EPS) {
            quitar(e, c.ev, t);
            colocar(e, c.ev, w2, t, pos2);
            ms = makespanDe(e);
        }
    }
}

struct Construccion {
    Estado sol;
    double ms = INF;
    bool factible = false;
    std::vector<int> usados;       // todos los materiales gastados
    std::vector<int> enSolucion;   // los usados que quedan en la casa nueva
};

Construccion construir(Contexto& c, const Jugador& j) {
    const int T = c.T;
    Construccion r;
    Estado e = j.casa;

    // 1. Derribar una parte de la casa (mas cuanto mayor el radio)
    const double frac =
        (1.0 - c.p.kappa) * (0.5 + 0.5 * j.radio / c.p.rMax);
    const int nDerribo = std::max(
        1, std::min(T, static_cast<int>(std::lround(frac * T))));
    derribar(e, c.ev, nDerribo, T, c.eta, c.rng);

    // 2. Almacen: los M_uso mejores materiales del inventario
    std::vector<int> almacen = j.inventario;
    if (static_cast<int>(almacen.size()) > c.p.mUso) {
        std::vector<std::pair<double, int> > pts;
        for (int m : almacen) {
            pts.push_back(std::make_pair(
                std::pow(c.eta[m], EXP_ETA) * std::pow(j.tau[m], EXP_TAU), m));
        }
        std::sort(pts.begin(), pts.end(),
                  [](const std::pair<double, int>& a,
                     const std::pair<double, int>& b) { return a.first > b.first; });
        almacen.clear();
        for (int i = 0; i < c.p.mUso; ++i) almacen.push_back(pts[i].second);
    }
    std::vector<bool> usado(almacen.size(), false);

    // 3. Construccion GRASP con los materiales del almacen
    for (;;) {
        int libres = 0;
        for (int t = 0; t < T; ++t) {
            if (e.asig[t] < 0) ++libres;
        }
        if (libres == 0) break;
        const int vacios = contarVacios(e);

        std::vector<std::pair<double, std::size_t> > cand;
        for (std::size_t i = 0; i < almacen.size(); ++i) {
            if (usado[i]) continue;
            const int w = almacen[i] / T;
            const int t = almacen[i] % T;
            if (e.asig[t] == w) continue;
            if (e.asig[t] < 0) {
                if (!e.s[w].empty() && libres <= vacios) continue;
            } else if (e.s[e.asig[t]].size() <= 1) {
                continue;  // el movimiento vaciaria a su trabajador actual
            }
            cand.push_back(std::make_pair(
                std::pow(c.eta[almacen[i]], EXP_ETA) *
                    std::pow(j.tau[almacen[i]], EXP_TAU),
                i));
        }
        if (cand.empty()) break;
        std::sort(cand.begin(), cand.end(),
                  [](const std::pair<double, std::size_t>& a,
                     const std::pair<double, std::size_t>& b) {
                      return a.first > b.first;
                  });
        const std::size_t lrc = std::max<std::size_t>(
            1, static_cast<std::size_t>(std::ceil(0.2 * cand.size())));
        std::uniform_int_distribution<std::size_t> d(0, lrc - 1);
        const std::size_t i = cand[d(c.rng)].second;

        const int w = almacen[i] / T;
        const int t = almacen[i] % T;
        usado[i] = true;
        if (e.asig[t] >= 0) quitar(e, c.ev, t);
        std::size_t pos = 0;
        mejorPosicion(e, c.ev, w, t, pos);
        colocar(e, c.ev, w, t, pos);
    }

    // 4. Reparar: lo que falte se coloca con el mejor trabajador disponible
    std::vector<int> libres;
    for (int t = 0; t < T; ++t) {
        if (e.asig[t] < 0) libres.push_back(t);
    }
    colocarLibres(e, c.ev, libres, 1, c.rng);
    repararVacios(e, c.ev);

    // 6. Evaluar y comprobar factibilidad
    ++c.evals;
    r.factible = c.ev.factible(e.s);
    r.ms = makespanDe(e);

    // 5. Renovacion: busqueda local corta
    if (r.factible && c.p.evalsLS > 0) busquedaLocalCorta(c, e, r.ms);

    for (std::size_t i = 0; i < almacen.size(); ++i) {
        if (!usado[i]) continue;
        r.usados.push_back(almacen[i]);
        if (e.asig[almacen[i] % T] == almacen[i] / T) {
            r.enSolucion.push_back(almacen[i]);
        }
    }
    r.sol = e;
    return r;
}

void consumir(Jugador& j, const std::vector<int>& usados) {
    std::vector<int> nuevo;
    for (int m : j.inventario) {
        if (std::find(usados.begin(), usados.end(), m) == usados.end()) {
            nuevo.push_back(m);
        }
    }
    j.inventario = nuevo;
}

// ---------------------------------------------------------------- ronda
void jugarRonda(Contexto& c, Jugador& j) {
    std::uniform_real_distribution<double> uni(0.0, 1.0);
    bool mejoro = false;

    std::vector<int> carga;
    const bool vivo = explorar(c, j, carga);

    if (!vivo) {
        // Caso 3: sin construccion; casa e inventario intactos
        j.radio = std::min(j.radio + c.p.dR, c.p.rMax);
    } else {
        for (int e : carga) j.inventario.push_back(e);
        while (static_cast<int>(j.inventario.size()) > c.p.cInv) {
            j.inventario.erase(j.inventario.begin());  // se pierden los mas antiguos
        }

        const Construccion r = construir(c, j);
        if (!r.factible) {
            j.radio = std::min(j.radio + c.p.dR, c.p.rMax);  // Caso 3
        } else {
            const double delta = r.ms - j.casaMs;
            if (delta < -EPS) {
                // Caso 1: mejora
                const double dn = -delta / std::max(j.casaMs, EPS);
                j.casa = r.sol;
                j.casaMs = r.ms;
                for (int e : r.enSolucion) j.tau[e] += c.p.beta * dn;
                consumir(j, r.usados);
                j.radio = c.p.rMin;
                j.peoresSeguidas = 0;
                if (r.ms < j.mejorMs - EPS) {
                    j.mejor = r.sol;
                    j.mejorMs = r.ms;
                    j.sinMejora = 0;
                    mejoro = true;
                }
            } else {
                // Caso 2: factible pero no mejor
                const double temp =
                    std::max(1e-9, c.p.t0 * j.vidas / c.p.lMax);
                const bool acepta =
                    (delta <= EPS) || (uni(c.rng) < std::exp(-delta / temp));
                if (acepta) {
                    j.casa = r.sol;
                    j.casaMs = r.ms;
                    consumir(j, r.usados);
                    ++j.peoresSeguidas;
                }
                j.radio = std::min(j.radio + c.p.dR, c.p.rMax);
                if (j.peoresSeguidas >= T_ATRAS) {
                    j.casa = j.mejor;
                    j.casaMs = j.mejorMs;
                    j.peoresSeguidas = 0;
                }
            }
        }
    }

    // En todos los casos
    j.vidas = std::min(j.vidas + 1, c.p.lMax);
    for (double& v : j.tau) {
        v = std::min(TAU_MAX, std::max(TAU_MIN, (1.0 - c.p.rho) * v));
    }
    if (!mejoro) ++j.sinMejora;
}

// ---------------------------------------------------------------- aldea
void actualizarAldea(std::vector<Entrada>& aldea, const Estado& e, double ms,
                     int K) {
    for (const Entrada& a : aldea) {
        if (a.sol.asig == e.asig) return;  // casi identica a una ya presente
    }
    Entrada nueva;
    nueva.sol = e;
    nueva.ms = ms;
    if (static_cast<int>(aldea.size()) < K) {
        aldea.push_back(nueva);
    } else if (ms < aldea.back().ms - EPS) {
        aldea.back() = nueva;
    } else {
        return;
    }
    std::sort(aldea.begin(), aldea.end(),
              [](const Entrada& a, const Entrada& b) { return a.ms < b.ms; });
}

void migrar(Contexto& c, Jugador& j, const std::vector<Entrada>& aldea) {
    std::vector<double> pesos;
    for (std::size_t i = 0; i < aldea.size(); ++i) {
        pesos.push_back(static_cast<double>(aldea.size() - i));  // por rango
    }
    Estado e = aldea[ruleta(pesos, c.rng)].sol;

    const int n = std::max(
        1, static_cast<int>(std::lround((1.0 - c.p.kappa) * c.T)));
    std::vector<int> quitadas = derribar(e, c.ev, n, c.T, c.eta, c.rng);
    colocarLibres(e, c.ev, quitadas, 3, c.rng);
    repararVacios(e, c.ev);
    ++c.evals;

    j.casa = e;
    j.casaMs = makespanDe(e);
    j.radio = c.p.rMin;
    j.vidas = c.p.lMax;
    j.sinMejora = 0;
    j.peoresSeguidas = 0;
    if (j.casaMs < j.mejorMs - EPS) {
        j.mejor = e;
        j.mejorMs = j.casaMs;
    }
}

}  // namespace

minecraft::minecraft(const std::vector<trabajador>& trabajadores,
                     const std::vector<double>& parametros)
    : trabajadores(trabajadores),
      parametros(parametros),
      evaluador(this->trabajadores) {}

void minecraft::run() {
    mejorSolucion = solucion();
    if (trabajadores.empty()) return;

    const int W = static_cast<int>(trabajadores.size());
    const int T = static_cast<int>(trabajadores.front().tiempo_tarea.size());
    if (T <= 0) {
        mejorSolucion = solucion(static_cast<std::size_t>(W));
        return;
    }

    const Param p = leerParametros(parametros, T);
    std::mt19937 rng(std::random_device{}());
    Contexto c(evaluador, W, T, p, rng);

    // eta y distancia (ranking del trabajador para cada tarea)
    c.eta.assign(static_cast<std::size_t>(W) * T, 0.0);
    c.dist.assign(static_cast<std::size_t>(W) * T, 0.0);
    for (int t = 0; t < T; ++t) {
        std::vector<int> orden(static_cast<std::size_t>(W));
        std::iota(orden.begin(), orden.end(), 0);
        std::stable_sort(orden.begin(), orden.end(), [&](int a, int b) {
            return trabajadores[a].tiempo_tarea[t] <
                   trabajadores[b].tiempo_tarea[t];
        });
        const double minimo = trabajadores[orden[0]].tiempo_tarea[t];
        for (int r = 0; r < W; ++r) {
            const int w = orden[r];
            c.dist[w * T + t] = (W > 1) ? static_cast<double>(r) / (W - 1) : 0.0;
            c.eta[w * T + t] =
                (minimo + 1.0) / (trabajadores[w].tiempo_tarea[t] + 1.0);
        }
    }

    // Inicializacion de jugadores
    std::vector<Jugador> jugadores(static_cast<std::size_t>(p.jugadores));
    std::vector<int> todas(static_cast<std::size_t>(T));
    std::iota(todas.begin(), todas.end(), 0);

    Estado mejorGlobal;
    double mejorGlobalMs = INF;
    std::vector<Entrada> aldea;

    for (Jugador& j : jugadores) {
        Estado e = estadoVacio(W, T);
        colocarLibres(e, evaluador, todas, 3, rng);
        repararVacios(e, evaluador);
        ++c.evals;
        j.casa = e;
        j.casaMs = makespanDe(e);
        j.mejor = e;
        j.mejorMs = j.casaMs;
        j.vidas = p.lMax;
        j.radio = p.rMin;
        j.tau.assign(static_cast<std::size_t>(W) * T, TAU_0);
        if (j.mejorMs < mejorGlobalMs) {
            mejorGlobalMs = j.mejorMs;
            mejorGlobal = j.mejor;
        }
        actualizarAldea(aldea, j.casa, j.casaMs, p.kAldea);
    }

    // Bucle principal
    for (long long ronda = 0; c.evals < p.presupuesto && ronda < p.presupuesto;
         ++ronda) {
        for (Jugador& j : jugadores) {
            if (c.evals >= p.presupuesto) break;
            jugarRonda(c, j);
        }
        for (Jugador& j : jugadores) {
            actualizarAldea(aldea, j.casa, j.casaMs, p.kAldea);
            if (j.mejorMs < mejorGlobalMs - EPS) {
                mejorGlobalMs = j.mejorMs;
                mejorGlobal = j.mejor;
            }
        }
        for (Jugador& j : jugadores) {
            if (j.sinMejora >= p.sEstancamiento && !aldea.empty()) {
                migrar(c, j, aldea);
                if (j.mejorMs < mejorGlobalMs - EPS) {
                    mejorGlobalMs = j.mejorMs;
                    mejorGlobal = j.mejor;
                }
            }
        }
    }

    mejorSolucion = mejorGlobal.s;
}

solucion minecraft::getResultado() const {
    return mejorSolucion;
}