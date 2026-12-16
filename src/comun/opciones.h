// Interfaz de línea de comandos (§7), igual para las dos soluciones.
#ifndef OPCIONES_H
#define OPCIONES_H

struct Opciones {
    const char* archivo;
    bool bench;  // imprimir los tiempos en stderr
    bool quiet;  // no imprimir la salida del problema
};

struct Tiempos {
    double carga_ms, orden_ms, consultas_ms;
};

// Interpreta argv. Si el uso es incorrecto, lo explica en stderr y sale con 1.
Opciones opciones_leer(int argc, char** argv);

// Imprime en stderr la línea BENCH.
void bench_imprimir(int sol, int n, int k, int m, const Tiempos* t);

#endif
