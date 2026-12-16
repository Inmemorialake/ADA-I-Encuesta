// Criterios de orden de la especificación (§4 y §5.1). Todos son O(1).
//
// Convención:  < 0 si a va ANTES que b en la salida final
//              > 0 si a va DESPUÉS que b
//             == 0 solo si son el mismo elemento
// Cada criterio termina desempatando por un identificador único: el orden es
// total y la salida no depende del algoritmo de ordenamiento usado.
#ifndef COMPARADORES_H
#define COMPARADORES_H

#include "comun/modelo.h"

typedef int (*Comparador)(const void* a, const void* b);

// Reciben Encuestado*.
int cmp_encuestado_pregunta(const void* a, const void* b);  // §4.1 opinión, experticia, id asc
int cmp_encuestado_global(const void* a, const void* b);    // §4.4 experticia, id desc
int cmp_id_asc(const void* a, const void* b);               // auxiliar para buscar por id

// Reciben StatsPregunta* (o un struct cuyo primer campo sea StatsPregunta).
int cmp_pregunta(const void* a, const void* b);      // §4.2 prom_op, prom_exp, n, etiqueta
int cmp_pregunta_exp(const void* a, const void* b);  // §5.1 prom_exp, prom_op, n, etiqueta

// Recibe StatsTema* (o un struct cuyo primer campo sea StatsTema).
int cmp_tema(const void* a, const void* b);  // §4.3 prom_op, prom_exp, n, índice

// Actualiza el mejor y el peor vistos hasta ahora con el elemento x. O(1).
// Invariante: tras cada llamada, e->primero y e->ultimo son los extremos de lo
// ya recorrido. Antes de empezar ambos deben ser nullptr.
void extremos_actualizar(Extremos* e, const void* x, Comparador cmp);

#endif
