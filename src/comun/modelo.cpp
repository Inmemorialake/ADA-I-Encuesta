#include "comun/modelo.h"

#include <cstring>

char* copiar_texto(const char* texto) {
    size_t largo = strlen(texto) + 1;  // +1 por el '\0'
    char* copia = new char[largo];
    memcpy(copia, texto, largo);
    return copia;
}

Encuestado* encuestado_crear(int id, const char* nombre, int experticia, int opinion) {
    Encuestado* e = new Encuestado;
    e->id = id;
    // El lector reutiliza su búfer de línea, por eso hay que copiar el nombre.
    e->nombre = copiar_texto(nombre);
    e->experticia = experticia;
    e->opinion = opinion;
    e->asignado = false;
    return e;
}

void encuestado_liberar(Encuestado* e) {
    delete[] e->nombre;
    delete e;
}
