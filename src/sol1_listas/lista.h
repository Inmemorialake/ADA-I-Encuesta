// Lista simplemente enlazada genérica: guarda punteros, no es dueña de los datos.
#ifndef LISTA_H
#define LISTA_H

#include "comun/comparadores.h"

struct Nodo {
    void* dato;
    Nodo* sig;
};

// Invariante: `cola` es el último nodo (nullptr si está vacía), cola->sig es
// nullptr y `tam` es el número de nodos.
struct Lista {
    Nodo* cabeza;
    Nodo* cola;
    int tam;
};

typedef bool (*Predicado)(const void* dato, const void* clave);

Lista lista_crear();
void lista_agregar_final(Lista* l, void* dato);
void* lista_buscar(const Lista* l, Predicado pred, const void* clave);
void lista_ordenar_insercion(Lista* l, Comparador cmp);
void lista_liberar(Lista* l);

#endif
