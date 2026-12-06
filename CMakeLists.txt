cmake_minimum_required(VERSION 3.16)
project(trabajo_en_equipo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(trabajo_en_equipo
    src/main.cpp
    src/infraestructura/lector.cpp
    src/infraestructura/ejecutor_algoritmos.cpp
    src/infraestructura/guardar.cpp
    src/datos/generador_datos_aleatorios.cpp
    src/algoritmos/evaluacion.cpp
    src/algoritmos/greedy.cpp
    src/algoritmos/busqueda_local.cpp
    src/algoritmos/recocido_simulado.cpp
    src/algoritmos/busqueda_tabu.cpp
    src/algoritmos/algoritmo_genetico.cpp
    src/algoritmos/colonia_hormigas.cpp
    src/algoritmos/minecraft.cpp
    src/algoritmos/aleatorio.cpp
)

target_include_directories(trabajo_en_equipo PRIVATE include)
