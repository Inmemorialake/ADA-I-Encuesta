// Prueba unitaria de las dos estructuras: ordenamientos en tamaños límite,
// búsquedas e invariantes. Compara contra un orden conocido de antemano.
#include <cstdio>

#include "sol1_listas/lista.h"
#include "sol2_arreglos/arreglo.h"

static const int MAX = 100;
static int pruebas = 0;
static int fallas = 0;

static void verificar(bool condicion, const char* que, int n) {
    pruebas++;
    if (!condicion) {
        printf("FALLA  estructuras: %s (n = %d)\n", que, n);
        fallas++;
    }
}

static bool tiene_id(const void* dato, const void* clave) {
    return ((const Encuestado*)dato)->id == *(const int*)clave;
}

// Llena v con los ids 1..n desordenados: 37 es coprimo con 101, así que
// i*37 mod 101 no se repite; los que pasan de n se descartan.
static void llenar(Encuestado* v, int n) {
    int k = 0;
    for (int i = 1; i <= MAX; i++) {
        int id = i * 37 % 101;
        if (id <= n) v[k++] = {id, nullptr, 0, 0, false};
    }
}

static void probar_lista(Encuestado* v, int n) {
    Lista l = lista_crear();
    for (int i = 0; i < n; i++) lista_agregar_final(&l, &v[i]);
    lista_ordenar_insercion(&l, cmp_id_asc);
    // Tras ordenar, `cola` debe seguir siendo el último nodo: se agrega otro.
    Encuestado extra = {n + 1, nullptr, 0, 0, false};
    lista_agregar_final(&l, &extra);

    int esperado = 1;
    bool ordenada = true;
    for (Nodo* x = l.cabeza; x != nullptr; x = x->sig) {
        if (((Encuestado*)x->dato)->id != esperado++) ordenada = false;
    }
    verificar(ordenada && esperado == n + 2 && l.tam == n + 1, "lista ordenada y cola correcta", n);

    int ausente = n + 2;
    verificar(lista_buscar(&l, tiene_id, &extra.id) == &extra, "lista: buscar el último", n);
    verificar(lista_buscar(&l, tiene_id, &ausente) == nullptr, "lista: buscar un ausente", n);
    lista_liberar(&l);
    verificar(l.cabeza == nullptr && l.cola == nullptr && l.tam == 0, "lista liberada", n);
}

static void probar_arreglo(Encuestado* v, int n) {
    Arreglo a = arreglo_crear(1);  // capacidad mínima: obliga a crecer
    for (int i = 0; i < n; i++) arreglo_agregar(&a, &v[i]);
    arreglo_heapsort(&a, cmp_id_asc);

    bool ordenado = a.tam == n && a.tam <= a.cap;
    bool encontrados = true;
    for (int i = 0; i < n; i++) {
        if (((Encuestado*)a.datos[i])->id != i + 1) ordenado = false;
        Encuestado clave = {i + 1, nullptr, 0, 0, false};
        if (arreglo_busqueda_binaria(&a, &clave, cmp_id_asc) != a.datos[i]) encontrados = false;
    }
    verificar(ordenado, "arreglo ordenado", n);
    verificar(encontrados, "búsqueda binaria de todos los ids", n);
    Encuestado menor = {0, nullptr, 0, 0, false}, mayor = {n + 1, nullptr, 0, 0, false};
    verificar(arreglo_busqueda_binaria(&a, &menor, cmp_id_asc) == nullptr &&
                  arreglo_busqueda_binaria(&a, &mayor, cmp_id_asc) == nullptr,
              "búsqueda binaria de ausentes", n);
    arreglo_liberar(&a);
}

int main() {
    Encuestado v[MAX];
    for (int n = 0; n <= MAX; n++) {
        llenar(v, n);
        probar_lista(v, n);
        probar_arreglo(v, n);
    }
    printf("estructuras: %d correctos, %d fallidos\n", pruebas - fallas, fallas);
    return fallas == 0 ? 0 : 1;
}
