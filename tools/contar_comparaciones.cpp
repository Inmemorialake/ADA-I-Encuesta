// Herramienta de análisis (no hace parte de las soluciones): cuenta cuántas
// comparaciones hace cada ordenamiento de la lista global y cuánto tarda cada una.
// Explica por qué el peor caso teórico (asc) puede tardar menos que el aleatorio.
// Uso: make contar && ./bin/contar <archivo_entrada>
#include <cstdio>

#include "comun/tiempo.h"
#include "sol1_listas/lista.h"
#include "sol2_arreglos/arreglo.h"
#include "comun/lector.h"

static const int MAX_INSERCION = 50000;  // con más, el insertion sort tardaría minutos

struct Carga { Lista lista; Arreglo arreglo; };

static long long comparaciones = 0;
static int cmp_contador(const void* a, const void* b) {
    comparaciones++;
    return cmp_encuestado_global(a, b);
}

static void cabecera(void* ctx, int, int, int, int, int n) {
    ((Carga*)ctx)->lista = lista_crear();
    ((Carga*)ctx)->arreglo = arreglo_crear(n);
}
static void encuestado(void* ctx, int id, const char* nombre, int experticia, int opinion) {
    Encuestado* e = encuestado_crear(id, nombre, experticia, opinion);
    lista_agregar_final(&((Carga*)ctx)->lista, e);
    arreglo_agregar(&((Carga*)ctx)->arreglo, e);
}
static void tema(void*, const char*) {}
static void nada(void*) {}
static void id_ignorado(void*, int) {}

static void reportar(const char* nombre, double ms) {
    printf("%-15s comparaciones=%lld  ms=%.3f  ns_por_comparacion=%.2f\n", nombre, comparaciones, ms,
           ms * 1e6 / (double)comparaciones);
    comparaciones = 0;
}

int main(int argc, char** argv) {
    if (argc != 2) return 1;
    static const ManejadoresLector M = {cabecera, encuestado, tema, nada, id_ignorado, nada};
    Carga c;
    leer_encuesta(argv[1], &M, &c);
    double t0 = ahora_ms();
    if (c.lista.tam <= MAX_INSERCION) {
        lista_ordenar_insercion(&c.lista, cmp_contador);
        reportar("insertion sort", ahora_ms() - t0);
    }
    t0 = ahora_ms();
    arreglo_heapsort(&c.arreglo, cmp_contador);
    reportar("heapsort", ahora_ms() - t0);
    return 0;  // el sistema recupera la memoria al salir
}
