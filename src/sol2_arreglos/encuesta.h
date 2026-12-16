// Solución 2: la encuesta completa vive en arreglos dinámicos de punteros.
#ifndef ENCUESTA_ARREGLOS_H
#define ENCUESTA_ARREGLOS_H

#include "comun/modelo.h"
#include "sol2_arreglos/arreglo.h"

// `st` debe ser el primer campo: así un PreguntaA* sirve como StatsPregunta* en
// los comparadores. Lo mismo vale para TemaA.
struct PreguntaA {
    StatsPregunta st;
    Arreglo encuestados;  // de Encuestado*
};

struct TemaA {
    StatsTema st;
    Arreglo preguntas;  // de PreguntaA*
};

struct EncuestaA {
    int K, M, N;
    Arreglo registro;  // de Encuestado*, ordenado por id para la búsqueda binaria
    Arreglo global;    // los mismos punteros, en el orden de la lista global
    Arreglo temas;     // de TemaA*
    // Dónde van los datos que está entregando el lector.
    TemaA* tema_actual;
    PreguntaA* pregunta_actual;
};

void encuesta_cargar(EncuestaA* e, const char* ruta);
void encuesta_ordenar(EncuestaA* e);
Consultas encuesta_consultar(const EncuestaA* e);
void encuesta_imprimir(const EncuestaA* e, const Consultas* c);
void encuesta_liberar(EncuestaA* e);

#endif
