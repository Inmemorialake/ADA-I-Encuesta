// Solución 1: la encuesta completa vive en listas enlazadas.
#ifndef ENCUESTA_LISTAS_H
#define ENCUESTA_LISTAS_H

#include "comun/modelo.h"
#include "sol1_listas/lista.h"

// `st` debe ser el primer campo: así un PreguntaL* sirve como StatsPregunta* en
// los comparadores. Lo mismo vale para TemaL.
struct PreguntaL {
    StatsPregunta st;
    Lista encuestados;  // de Encuestado*
};

struct TemaL {
    StatsTema st;
    Lista preguntas;  // de PreguntaL*
};

struct EncuestaL {
    int K, M, N;
    Lista registro;  // de Encuestado*; ya ordenada, ES la lista global
    Lista temas;     // de TemaL*
    // Dónde van los datos que está entregando el lector.
    TemaL* tema_actual;
    PreguntaL* pregunta_actual;
};

void encuesta_cargar(EncuestaL* e, const char* ruta);
void encuesta_ordenar(EncuestaL* e);
Consultas encuesta_consultar(const EncuestaL* e);
void encuesta_imprimir(const EncuestaL* e, const Consultas* c);
void encuesta_liberar(EncuestaL* e);

#endif
