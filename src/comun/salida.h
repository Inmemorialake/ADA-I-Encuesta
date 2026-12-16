// Formato exacto de la salida (§2). Aquí solo se formatea cada línea; el
// recorrido lo hace cada solución con su propia estructura.
#ifndef SALIDA_H
#define SALIDA_H

#include "comun/modelo.h"

void salida_tema(const StatsTema* t);

// Una línea de pregunta es: inicio, un salida_id por encuestado y fin.
void salida_pregunta_inicio(const StatsPregunta* p);
void salida_pregunta_fin();

// La lista global usa los mismos salida_id entre estos dos.
void salida_global_inicio();
void salida_global_fin();

// Imprime un id; `primero` evita la coma inicial.
void salida_id(int id, bool primero);

void salida_resultados(const Consultas* c);

#endif
