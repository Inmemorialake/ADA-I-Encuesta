// Modelo de datos compartido. Aquí NO hay contenedores: cada solución decide
// en qué estructura guarda estos registros.
#ifndef MODELO_H
#define MODELO_H

struct Encuestado {
    int id;
    char* nombre;
    int experticia;
    int opinion;
    bool asignado;  // true cuando ya pertenece a una pregunta (cada persona responde una sola)
};

struct StatsPregunta {
    int tema, idx;  // etiqueta t.p, ambas desde 1
    int n;          // número de encuestados
    long long suma_op, suma_exp;  // se guardan las sumas para comparar sin punto flotante
    double prom_op, prom_exp;     // solo para imprimir y para promediar el tema
};

struct StatsTema {
    int idx;
    char* nombre;
    int n;
    double prom_op, prom_exp;  // promedio de los promedios de sus preguntas
};

// El primero y el último de un recorrido según algún comparador.
struct Extremos {
    const void* primero;
    const void* ultimo;
};

// Respuestas de la sección "Resultados".
struct Consultas {
    Extremos preguntas_op;     // StatsPregunta, según cmp_pregunta
    Extremos preguntas_exp;    // StatsPregunta, según cmp_pregunta_exp
    Extremos encuestados_exp;  // Encuestado, según cmp_encuestado_global
    Extremos encuestados_op;   // Encuestado, según cmp_encuestado_pregunta
    double prom_exp, prom_op;  // promedios sobre los N encuestados
};

// Reserva un Encuestado con una copia propia del nombre. O(largo del nombre).
Encuestado* encuestado_crear(int id, const char* nombre, int experticia, int opinion);
void encuestado_liberar(Encuestado* e);

// Copia un texto en memoria nueva; se libera con delete[]. O(largo del texto).
char* copiar_texto(const char* texto);

#endif
