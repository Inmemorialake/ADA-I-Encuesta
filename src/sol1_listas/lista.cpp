#include "sol1_listas/lista.h"

// Lista vacía. O(1).
Lista lista_crear() {
    Lista l = {nullptr, nullptr, 0};
    return l;
}

// Agrega al final. O(1) en tiempo y espacio: el puntero `cola` evita recorrer la lista.
void lista_agregar_final(Lista* l, void* dato) {
    Nodo* nuevo = new Nodo;
    nuevo->dato = dato;
    nuevo->sig = nullptr;
    if (l->cabeza == nullptr) l->cabeza = nuevo;
    else l->cola->sig = nuevo;
    l->cola = nuevo;
    l->tam++;
}

// Búsqueda lineal: primer dato que cumple pred(dato, clave), o nullptr.
// Tiempo: mejor caso O(1) (está en la cabeza); promedio y peor caso O(n), porque
// una lista no permite saltar a la mitad. Espacio: O(1).
// Invariante: ningún nodo anterior a `n` cumple el predicado.
void* lista_buscar(const Lista* l, Predicado pred, const void* clave) {
    for (Nodo* n = l->cabeza; n != nullptr; n = n->sig) {
        if (pred(n->dato, clave)) return n->dato;
    }
    return nullptr;
}

// Insertion sort reenlazando los nodos existentes.
// Tiempo: mejor caso Θ(n), cuando la entrada viene en el orden INVERSO al final
//         (cada nodo se inserta en la cabeza con una sola comparación);
//         promedio y peor caso Θ(n²). El peor es una entrada ya ordenada: cada
//         nodo recorre toda la parte ordenada antes de quedar al final.
// Espacio: O(1) adicional, no se reserva ningún nodo.
// Invariante: `ordenada` siempre está ordenada según cmp y contiene exactamente
// los nodos ya extraídos de la lista original.
void lista_ordenar_insercion(Lista* l, Comparador cmp) {
    Nodo* ordenada = nullptr;
    Nodo* ultimo = nullptr;
    Nodo* pendiente = l->cabeza;

    while (pendiente != nullptr) {
        Nodo* x = pendiente;
        pendiente = pendiente->sig;  // se avanza antes de cambiar x->sig

        if (ordenada == nullptr || cmp(x->dato, ordenada->dato) < 0) {
            x->sig = ordenada;
            ordenada = x;
        } else {
            // En una lista simple no se puede retroceder: se busca el nodo p
            // ANTERIOR al lugar de x, avanzando desde la cabeza.
            Nodo* p = ordenada;
            while (p->sig != nullptr && cmp(p->sig->dato, x->dato) < 0) p = p->sig;
            x->sig = p->sig;
            p->sig = x;
        }
        if (x->sig == nullptr) ultimo = x;
    }
    l->cabeza = ordenada;
    l->cola = ultimo;
}

// Libera los nodos, no los datos. O(n).
void lista_liberar(Lista* l) {
    Nodo* n = l->cabeza;
    while (n != nullptr) {
        Nodo* sig = n->sig;
        delete n;
        n = sig;
    }
    *l = lista_crear();
}
