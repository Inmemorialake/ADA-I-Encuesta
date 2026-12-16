#include "comun/opciones.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

Opciones opciones_leer(int argc, char** argv) {
    Opciones op = {nullptr, false, false};
    bool valido = true;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--bench") == 0) op.bench = true;
        else if (strcmp(argv[i], "--quiet") == 0) op.quiet = true;
        else if (argv[i][0] != '-' && op.archivo == nullptr) op.archivo = argv[i];
        else valido = false;
    }
    if (!valido || op.archivo == nullptr) {
        fprintf(stderr, "Uso: %s <archivo_entrada> [--bench] [--quiet]\n", argv[0]);
        exit(1);
    }
    return op;
}

void bench_imprimir(int sol, int n, int k, int m, const Tiempos* t) {
    fprintf(stderr,
            "BENCH sol=%d N=%d K=%d M=%d carga_ms=%.3f orden_ms=%.3f consultas_ms=%.3f total_ms=%.3f\n",
            sol, n, k, m, t->carga_ms, t->orden_ms, t->consultas_ms,
            t->carga_ms + t->orden_ms + t->consultas_ms);
}
