// Solución 1: listas simplemente enlazadas, búsqueda lineal e insertion sort. O(N²).
#include "comun/opciones.h"
#include "comun/tiempo.h"
#include "sol1_listas/encuesta.h"

int main(int argc, char** argv) {
    Opciones op = opciones_leer(argc, argv);
    EncuestaL encuesta;

    double t0 = ahora_ms();
    encuesta_cargar(&encuesta, op.archivo);
    double t1 = ahora_ms();
    encuesta_ordenar(&encuesta);
    double t2 = ahora_ms();
    Consultas consultas = encuesta_consultar(&encuesta);
    double t3 = ahora_ms();

    if (!op.quiet) encuesta_imprimir(&encuesta, &consultas);
    if (op.bench) {
        Tiempos t = {t1 - t0, t2 - t1, t3 - t2};
        bench_imprimir(1, encuesta.N, encuesta.K, encuesta.M, &t);
    }
    encuesta_liberar(&encuesta);
    return 0;
}
