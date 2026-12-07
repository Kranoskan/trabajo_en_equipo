#include "infraestructura/ejecutor_algoritmos.h"
#include "datos/generador_datos_aleatorios.h"
#include "infraestructura/guardar.h"
#include "infraestructura/lector.h"
#include <exception>
#include <iostream>
#include <list>
#include <vector>

int main() {
    try {
        lector lectorParametros;
        const configuracion parametros =
            lectorParametros.leerParametros("config/parametros.txt");

        generador_datos_aleatorios generador(
            parametros.maxTiempo, parametros.numTrabajadores,
            parametros.numTareas, parametros.maxTransicion);
        const std::list<trabajador> poblacion = generador.getPoblacion();
        const std::vector<trabajador> trabajadores(poblacion.begin(),
                                                 poblacion.end());

        ejecutor_algoritmos ejecutor(trabajadores, parametros);
        const std::vector<resultado_ejecucion> resultados =
            ejecutor.ejecutar();
        guardar(trabajadores, resultados, parametros.rutaGuardar);
        // impresor_trabajadores::listar(poblacion);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
