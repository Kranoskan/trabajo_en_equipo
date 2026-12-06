# Trabajo en equipo / Team Scheduling

[Español](#español) | [English](#english)

<a id="español"></a>
## Español

### Qué hace el proyecto

Este programa genera aleatoriamente un conjunto de trabajadores y tareas, asigna las tareas a los trabajadores y compara varias heurísticas de planificación. El objetivo de los algoritmos es minimizar el **makespan**: el tiempo total hasta que el último trabajador termina su trabajo.

El programa incluye:

- Greedy
- Búsqueda local
- Recocido simulado (SA)
- Búsqueda tabú (Tabu)
- Algoritmo genético (GA)
- Colonia de hormigas (ACO)
- Minecraft (MC)
- Asignación aleatoria (Aleatorio)

### Requisitos

- Un compilador compatible con C++11:
  - Windows: MSYS2/MinGW-w64 con `g++`, o Visual Studio con herramientas de C++
  - Linux: `g++`
  - macOS: Xcode Command Line Tools
- CMake 3.16 o posterior (recomendado)
- Git, opcional, para clonar el repositorio

El proyecto no necesita librerías externas ni gestores de paquetes: solo utiliza la biblioteca estándar de C++.

### Descargar e instalar

```bash
git clone https://github.com/Kranoskan/trabajo_en_equipo.git
cd trabajo_en_equipo
```

Si has descargado un ZIP, descomprímelo y abre una terminal dentro de la carpeta raíz del proyecto.

#### Instalar las herramientas

- **Windows con MSYS2/MinGW-w64:** instala MinGW-w64 y CMake, y añade sus carpetas `bin` al `PATH`.
- **Linux (Debian/Ubuntu):**

  ```bash
  sudo apt update
  sudo apt install build-essential cmake
  ```

- **macOS:**

  ```bash
  xcode-select --install
  brew install cmake
  ```

### Compilar y ejecutar

Desde la carpeta raíz:

```bash
cmake -S . -B build
cmake --build build
```

Ejecuta el programa desde la raíz, porque busca `config/parametros.txt` y crea el archivo de salida relativo a ese directorio:

```bash
# Windows (PowerShell)
.\build\trabajo_en_equipo.exe

# Linux o macOS
./build/trabajo_en_equipo
```

También puede compilarse directamente con `g++`:

```bash
g++ -std=c++11 -Iinclude \
src/main.cpp src/infraestructura/lector.cpp src/infraestructura/ejecutor_algoritmos.cpp \
src/infraestructura/guardar.cpp src/datos/generador_datos_aleatorios.cpp \
src/algoritmos/evaluacion.cpp src/algoritmos/greedy.cpp src/algoritmos/busqueda_local.cpp \
src/algoritmos/recocido_simulado.cpp src/algoritmos/busqueda_tabu.cpp \
src/algoritmos/algoritmo_genetico.cpp src/algoritmos/colonia_hormigas.cpp \
src/algoritmos/minecraft.cpp src/algoritmos/aleatorio.cpp -o programa
```

En Windows, ejecuta `.\programa.exe`; en Linux/macOS, `./programa`.

### Fichero de parámetros

El fichero [`config/parametros.txt`](config/parametros.txt) controla los datos generados y los métodos ejecutados. Las líneas que empiezan por `#` son comentarios y pueden eliminarse o modificarse.

| Parámetro | Significado |
|---|---|
| `Max_tiempo` | Tiempo máximo aleatorio que puede tener una tarea en cada trabajador. Debe ser un entero positivo. |
| `Num_trabajadores` | Número de trabajadores que se generan. Debe ser un entero positivo. |
| `Num_tareas` | Número de tareas que se generan. Debe ser un entero positivo. |
| `Max_transicion` | Tiempo máximo aleatorio de transición entre tareas. Puede ser cero o un número positivo. |
| `Ruta_guardar` | Ruta relativa o absoluta del CSV de resultados. Por defecto usa `resultados.csv`. |
| `Lista_algoritmos` | Lista separada por comas de algoritmos a ejecutar: `Greedy`, `Bus_local`, `SA`, `Tabu`, `GA`, `ACO`, `MC` y/o `Aleatorio`. |

Los siguientes parámetros son listas separadas por comas:

| Parámetro | Valores |
|---|---|
| `Greedy` | `orden de tareas, criterio de trabajador`. Orden: `1` natural o `2` por mayor tiempo medio. Criterio: `1` menor makespan o `2` menor incremento de tiempo. |
| `Bus_local` | `iteraciones máximas, reinicios, estrategia`. Estrategia: `0` mejor vecino; `1` primer vecino que mejora. |
| `SA` | `temperatura inicial, temperatura final, factor de enfriamiento, iteraciones por temperatura`. |
| `Tabu` | `iteraciones, tenencia tabú, vecinos por iteración, iteraciones sin mejora antes de diversificar`. |
| `GA` | `tamaño de población, generaciones, probabilidad de cruce, probabilidad de mutación, elitismo, tamaño del torneo`. |
| `ACO` | `hormigas, iteraciones, peso feromona alfa, peso heurístico beta, evaporación rho, probabilidad de elegir el mejor candidato q0`. |
| `MC` | `jugadores, presupuesto de evaluaciones, M_exp, fracción gratis, M_uso, C_inv, vidas máximas, r_min, incremento de radio, r_max, peligrosidad, fracción conservada de casa, evaporación, refuerzo, tamaño de aldea, rondas sin mejora para migrar, T0, evaluaciones de búsqueda local`. |
| `Aleatorio` | No requiere parámetros; asigna una tarea aleatoria a cada trabajador por ronda hasta asignarlas todas. |

Todos los parámetros numéricos deben ser finitos. Los valores enteros deben ser positivos cuando así se indica. Si falta un parámetro obligatorio, hay una clave desconocida o los datos tienen formato incorrecto, el programa termina mostrando un error.

### Resultados

El programa escribe en `Ruta_guardar` una tabla CSV con una fila por algoritmo. Sus columnas son:

- `metodo`: nombre del algoritmo
- `tiempo`: makespan obtenido
- `matriz_resultado`: asignación de las tareas a cada trabajador

La ejecución es aleatoria en algunos algoritmos, por lo que los resultados pueden variar entre ejecuciones aunque se mantengan los mismos parámetros.

### Solución de problemas

- `No se pudo abrir el fichero: config/parametros.txt`: ejecuta el programa desde la raíz del proyecto.
- `g++: command not found`: instala un compilador C++11 y reinicia la terminal.
- `No se pudo crear el fichero`: comprueba que exista el directorio indicado por `Ruta_guardar` y que tengas permisos de escritura.

---

<a id="english"></a>
## English

### What this project does

This program randomly generates a set of workers and tasks, assigns tasks to workers, and compares several scheduling heuristics. The algorithms aim to minimize the **makespan**: the time until the last worker finishes.

Included algorithms:

- Greedy
- Local search
- Simulated annealing (SA)
- Tabu search (Tabu)
- Genetic algorithm (GA)
- Ant colony optimization (ACO)
- Minecraft (MC)
- Random assignment (Aleatorio)

### Requirements

- A C++11-compatible compiler:
  - Windows: MSYS2/MinGW-w64 with `g++`, or Visual Studio C++ tools
  - Linux: `g++`
  - macOS: Xcode Command Line Tools
- CMake 3.16 or newer (recommended)
- Git, optional, for cloning the repository

The project has no external library dependencies: it only uses the C++ standard library.

### Download and install

```bash
git clone https://github.com/Kranoskan/trabajo_en_equipo.git
cd trabajo_en_equipo
```

If you downloaded a ZIP file, extract it and open a terminal in the project root.

#### Install the tools

- **Windows with MSYS2/MinGW-w64:** install MinGW-w64 and CMake, then add their `bin` directories to `PATH`.
- **Debian/Ubuntu Linux:**

  ```bash
  sudo apt update
  sudo apt install build-essential cmake
  ```

- **macOS:**

  ```bash
  xcode-select --install
  brew install cmake
  ```

### Build and run

Run from the project root:

```bash
cmake -S . -B build
cmake --build build
```

Run the program from the root directory because it reads `config/parametros.txt` and resolves the output path relative to that directory:

```bash
# Windows (PowerShell)
.\build\trabajo_en_equipo.exe

# Linux or macOS
./build/trabajo_en_equipo
```

It can also be compiled directly with `g++`:

```bash
g++ -std=c++11 -Iinclude \
src/main.cpp src/infraestructura/lector.cpp src/infraestructura/ejecutor_algoritmos.cpp \
src/infraestructura/guardar.cpp src/datos/generador_datos_aleatorios.cpp \
src/algoritmos/evaluacion.cpp src/algoritmos/greedy.cpp src/algoritmos/busqueda_local.cpp \
src/algoritmos/recocido_simulado.cpp src/algoritmos/busqueda_tabu.cpp \
src/algoritmos/algoritmo_genetico.cpp src/algoritmos/colonia_hormigas.cpp \
src/algoritmos/minecraft.cpp src/algoritmos/aleatorio.cpp -o programa
```

On Windows run `.\programa.exe`; on Linux/macOS run `./programa`.

### Parameter file

The [`config/parametros.txt`](config/parametros.txt) file controls generated data and executed methods. Lines beginning with `#` are comments and may be changed or removed.

| Parameter | Meaning |
|---|---|
| `Max_tiempo` | Maximum random task time for each worker. Must be a positive integer. |
| `Num_trabajadores` | Number of generated workers. Must be a positive integer. |
| `Num_tareas` | Number of generated tasks. Must be a positive integer. |
| `Max_transicion` | Maximum random transition time between tasks. It may be zero or positive. |
| `Ruta_guardar` | Relative or absolute CSV output path. It defaults to `resultados.csv`. |
| `Lista_algoritmos` | Comma-separated list of algorithms: `Greedy`, `Bus_local`, `SA`, `Tabu`, `GA`, `ACO`, `MC`, and/or `Aleatorio`. |

The remaining parameters are comma-separated lists:

| Parameter | Values |
|---|---|
| `Greedy` | `task order, worker criterion`. Task order: `1` natural or `2` by descending mean time. Worker criterion: `1` lowest makespan or `2` lowest added time. |
| `Bus_local` | `maximum iterations, restarts, strategy`. Strategy: `0` best neighbor; `1` first improving neighbor. |
| `SA` | `initial temperature, final temperature, cooling factor, iterations per temperature`. |
| `Tabu` | `iterations, tabu tenure, neighbors per iteration, iterations without improvement before diversification`. |
| `GA` | `population size, generations, crossover probability, mutation probability, elitism, tournament size`. |
| `ACO` | `ants, iterations, pheromone weight alpha, heuristic weight beta, evaporation rho, probability of choosing the best candidate q0`. |
| `MC` | `players, evaluation budget, M_exp, free fraction, M_usage, C_inv, maximum lives, r_min, radius increment, r_max, hazard, conserved home fraction, evaporation, reinforcement, village size, rounds without improvement before migration, T0, local-search evaluations`. |
| `Aleatorio` | No parameters required; assigns a random task to each worker per round until all tasks are assigned. |

All numeric values must be finite. Integer values must be positive where required. Missing mandatory parameters, unknown keys, or invalid formats cause the program to report an error and exit.

### Results

The program writes a CSV table to `Ruta_guardar`, with one row per algorithm. Columns:

- `metodo`: algorithm name
- `tiempo`: resulting makespan
- `matriz_resultado`: task assignment for each worker

Some algorithms are stochastic, so results may vary between runs with identical parameters.

### Troubleshooting

- `No se pudo abrir el fichero: config/parametros.txt`: run the program from the project root.
- `g++: command not found`: install a C++11 compiler and restart the terminal.
- `No se pudo crear el fichero`: check that the directory from `Ruta_guardar` exists and is writable.
