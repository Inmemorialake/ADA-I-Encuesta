#include "comun/comparadores.h"

#include <cmath>

// Tolerancia para comparar promedios de temas: los mismos sumandos en otro
// orden pueden dar doubles que difieren en el último bit.
static const double EPS = 1e-9;

// El valor mayor va antes.
static int descendente(long long a, long long b) {
    if (a > b) return -1;
    if (a < b) return 1;
    return 0;
}

// El valor menor va antes.
static int ascendente(long long a, long long b) {
    return descendente(b, a);
}

// Compara suma_a/n_a con suma_b/n_b sin dividir: con n_a, n_b > 0,
// suma_a/n_a > suma_b/n_b  <=>  suma_a*n_b > suma_b*n_a. Es exacto.
static int fraccion_desc(long long suma_a, int n_a, long long suma_b, int n_b) {
    return descendente(suma_a * n_b, suma_b * n_a);
}

static int real_desc(double a, double b) {
    if (fabs(a - b) < EPS) return 0;
    return a > b ? -1 : 1;
}

int cmp_encuestado_pregunta(const void* a, const void* b) {
    const Encuestado* x = (const Encuestado*)a;
    const Encuestado* y = (const Encuestado*)b;
    int c = descendente(x->opinion, y->opinion);
    if (c == 0) c = descendente(x->experticia, y->experticia);
    if (c == 0) c = ascendente(x->id, y->id);
    return c;
}

int cmp_encuestado_global(const void* a, const void* b) {
    const Encuestado* x = (const Encuestado*)a;
    const Encuestado* y = (const Encuestado*)b;
    int c = descendente(x->experticia, y->experticia);
    if (c == 0) c = descendente(x->id, y->id);
    return c;
}

int cmp_id_asc(const void* a, const void* b) {
    return ascendente(((const Encuestado*)a)->id, ((const Encuestado*)b)->id);
}

// Desempate final común a los dos órdenes de preguntas: n desc y etiqueta asc.
static int desempate_pregunta(const StatsPregunta* x, const StatsPregunta* y) {
    int c = descendente(x->n, y->n);
    if (c == 0) c = ascendente(x->tema, y->tema);
    if (c == 0) c = ascendente(x->idx, y->idx);
    return c;
}

int cmp_pregunta(const void* a, const void* b) {
    const StatsPregunta* x = (const StatsPregunta*)a;
    const StatsPregunta* y = (const StatsPregunta*)b;
    int c = fraccion_desc(x->suma_op, x->n, y->suma_op, y->n);
    if (c == 0) c = fraccion_desc(x->suma_exp, x->n, y->suma_exp, y->n);
    if (c == 0) c = desempate_pregunta(x, y);
    return c;
}

int cmp_pregunta_exp(const void* a, const void* b) {
    const StatsPregunta* x = (const StatsPregunta*)a;
    const StatsPregunta* y = (const StatsPregunta*)b;
    int c = fraccion_desc(x->suma_exp, x->n, y->suma_exp, y->n);
    if (c == 0) c = fraccion_desc(x->suma_op, x->n, y->suma_op, y->n);
    if (c == 0) c = desempate_pregunta(x, y);
    return c;
}

int cmp_tema(const void* a, const void* b) {
    const StatsTema* x = (const StatsTema*)a;
    const StatsTema* y = (const StatsTema*)b;
    int c = real_desc(x->prom_op, y->prom_op);
    if (c == 0) c = real_desc(x->prom_exp, y->prom_exp);
    if (c == 0) c = descendente(x->n, y->n);
    if (c == 0) c = ascendente(x->idx, y->idx);
    return c;
}

void extremos_actualizar(Extremos* e, const void* x, Comparador cmp) {
    if (e->primero == nullptr || cmp(x, e->primero) < 0) e->primero = x;
    if (e->ultimo == nullptr || cmp(x, e->ultimo) > 0) e->ultimo = x;
}
