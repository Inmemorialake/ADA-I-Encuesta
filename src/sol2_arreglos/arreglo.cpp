#include "sol2_arreglos/arreglo.h"

#include <cstring>

// Reserva el espacio sin ocuparlo. Espacio: O(cap).
Arreglo arreglo_crear(int cap) {
    Arreglo a = {new void*[cap], 0, cap};
    return a;
}

// Agrega al final.
// Tiempo: O(1) amortizado; O(n) en el peor caso, cuando hay que crecer. Como la
// capacidad se DUPLICA, las copias de n inserciones suman 1+2+4+... < 2n.
// Espacio: O(n) temporal mientras se copia.
void arreglo_agregar(Arreglo* a, void* dato) {
    if (a->tam == a->cap) {
        void** nuevos = new void*[a->cap * 2];
        memcpy(nuevos, a->datos, a->tam * sizeof(void*));
        delete[] a->datos;
        a->datos = nuevos;
        a->cap *= 2;
    }
    a->datos[a->tam] = dato;
    a->tam++;
}

static void intercambiar(void** datos, int i, int j) {
    void* tmp = datos[i];
    datos[i] = datos[j];
    datos[j] = tmp;
}

// Baja datos[i] hasta que ninguno de sus hijos sea mayor. "Mayor" significa que
// va DESPUÉS en la salida: cmp(a, b) > 0.
// Tiempo: O(log n), la altura del árbol (mejor caso O(1)). Espacio: O(1).
// Precondición: los subárboles de los dos hijos de i ya son heaps.
static void hundir(void** datos, int i, int n, Comparador cmp) {
    while (2 * i + 1 < n) {  // mientras tenga hijo izquierdo
        int h = 2 * i + 1;
        if (h + 1 < n && cmp(datos[h + 1], datos[h]) > 0) h++;  // h = el hijo mayor
        if (cmp(datos[h], datos[i]) <= 0) return;
        intercambiar(datos, i, h);
        i = h;
    }
}

// Heapsort con max-heap: deja el arreglo en el orden final de impresión.
// Tiempo: Θ(n log n) en todos los casos (los elementos son distintos porque el
//         orden es total). Construir el heap cuesta solo O(n).
// Espacio: O(1) adicional, ordena en el mismo arreglo.
// Invariante de la extracción: datos[0..fin] es un max-heap y datos(fin..n) ya
// tiene sus elementos definitivos, todos posteriores a los del heap.
void arreglo_heapsort(Arreglo* a, Comparador cmp) {
    int n = a->tam;
    // Las posiciones desde n/2 son hojas: ya son heaps de un elemento.
    for (int i = n / 2 - 1; i >= 0; i--) hundir(a->datos, i, n, cmp);
    for (int fin = n - 1; fin >= 1; fin--) {
        intercambiar(a->datos, 0, fin);  // el mayor restante queda en su lugar
        hundir(a->datos, 0, fin, cmp);
    }
}

// Busca un elemento equivalente a `clave`; devuelve nullptr si no está.
// Precondición: el arreglo está ordenado según el mismo cmp.
// Tiempo: mejor caso O(1) (está en la mitad); promedio y peor O(log n), porque
// cada paso descarta la mitad. Espacio: O(1).
// Invariante: si la clave existe, está en datos[izq..der].
void* arreglo_busqueda_binaria(const Arreglo* a, const void* clave, Comparador cmp) {
    int izq = 0, der = a->tam - 1;
    while (izq <= der) {
        int mitad = izq + (der - izq) / 2;  // evita el desborde de izq + der
        int c = cmp(a->datos[mitad], clave);
        if (c == 0) return a->datos[mitad];
        if (c < 0) izq = mitad + 1;
        else der = mitad - 1;
    }
    return nullptr;
}

// Libera el arreglo, no los datos. O(1).
void arreglo_liberar(Arreglo* a) {
    delete[] a->datos;
    a->datos = nullptr;
    a->tam = 0;
    a->cap = 0;
}
