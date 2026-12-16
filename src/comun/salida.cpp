#include "comun/salida.h"

#include <cstdio>

void salida_tema(const StatsTema* t) {
    printf("[%.2f] %s:\n", t->prom_op, t->nombre);
}

void salida_pregunta_inicio(const StatsPregunta* p) {
    printf("    [%.2f] Pregunta %d.%d: (", p->prom_op, p->tema, p->idx);
}

void salida_pregunta_fin() { printf(")\n"); }

void salida_global_inicio() { printf("Lista de encuestados:\n{"); }

void salida_global_fin() { printf("}\n"); }

void salida_id(int id, bool primero) {
    printf(primero ? "%d" : ", %d", id);
}

static void linea_pregunta(const char* titulo, double promedio, const StatsPregunta* p) {
    printf("%s: [%.2f] Pregunta %d.%d\n", titulo, promedio, p->tema, p->idx);
}

static void linea_encuestado(const char* titulo, const void* dato) {
    const Encuestado* e = (const Encuestado*)dato;
    printf("%s: {id: %d, Nombre: %s, Experticia: %d, Opinión: %d}\n", titulo, e->id, e->nombre,
           e->experticia, e->opinion);
}

void salida_resultados(const Consultas* c) {
    const StatsPregunta* mayor_op = (const StatsPregunta*)c->preguntas_op.primero;
    const StatsPregunta* menor_op = (const StatsPregunta*)c->preguntas_op.ultimo;
    const StatsPregunta* mayor_exp = (const StatsPregunta*)c->preguntas_exp.primero;
    const StatsPregunta* menor_exp = (const StatsPregunta*)c->preguntas_exp.ultimo;

    printf("\nResultados:\n");
    linea_pregunta("Pregunta con mayor promedio de opiniones", mayor_op->prom_op, mayor_op);
    linea_pregunta("Pregunta con menor promedio de opiniones", menor_op->prom_op, menor_op);
    linea_pregunta("Pregunta con mayor promedio de experticia", mayor_exp->prom_exp, mayor_exp);
    linea_pregunta("Pregunta con menor promedio de experticia", menor_exp->prom_exp, menor_exp);
    linea_encuestado("Encuestado con mayor experticia", c->encuestados_exp.primero);
    linea_encuestado("Encuestado con menor experticia", c->encuestados_exp.ultimo);
    linea_encuestado("Encuestado con menor opinión", c->encuestados_op.ultimo);
    linea_encuestado("Encuestado con mayor opinión", c->encuestados_op.primero);
    printf("Promedio de experticia: %.2f\n", c->prom_exp);
    printf("Promedio de opinión: %.2f\n", c->prom_op);
}
