// Arreglo dinámico genérico: guarda punteros, no es dueño de los datos.
#ifndef ARREGLO_H
#define ARREGLO_H

#include "comun/comparadores.h"

// Invariante: 0 <= tam <= cap y datos[0..tam) son las posiciones ocupadas.
struct Arreglo {
    void** datos;
    int tam;
    int cap;
};

Arreglo arreglo_crear(int cap);  // cap >= 1
void arreglo_agregar(Arreglo* a, void* dato);
void arreglo_heapsort(Arreglo* a, Comparador cmp);
void* arreglo_busqueda_binaria(const Arreglo* a, const void* clave, Comparador cmp);
void arreglo_liberar(Arreglo* a);

#endif
