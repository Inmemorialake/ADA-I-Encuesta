#include "sol1_listas/encuesta.h"

#include "comun/lector.h"
#include "comun/salida.h"

// ---------- Carga ----------

static bool tiene_id(const void* dato, const void* clave) {
    return ((const Encuestado*)dato)->id == *(const int*)clave;
}

static void al_leer_cabecera(void* ctx, int k, int m, int, int, int n) {
    EncuestaL* e = (EncuestaL*)ctx;
    e->K = k;
    e->M = m;
    e->N = n;
}

// O(N) por la verificación de id único; agregar al final es O(1).
static void al_leer_encuestado(void* ctx, int id, const char* nombre, int experticia, int opinion) {
    EncuestaL* e = (EncuestaL*)ctx;
    if (lista_buscar(&e->registro, tiene_id, &id) != nullptr) {
        error_id("id de encuestado repetido", id);
    }
    lista_agregar_final(&e->registro, encuestado_crear(id, nombre, experticia, opinion));
}

static void al_leer_tema(void* ctx, const char* nombre) {
    EncuestaL* e = (EncuestaL*)ctx;
    TemaL* t = new TemaL;
    t->st = {e->temas.tam + 1, copiar_texto(nombre), 0, 0.0, 0.0};
    t->preguntas = lista_crear();
    lista_agregar_final(&e->temas, t);
    e->tema_actual = t;
}

static void al_iniciar_pregunta(void* ctx) {
    EncuestaL* e = (EncuestaL*)ctx;
    TemaL* t = e->tema_actual;
    PreguntaL* p = new PreguntaL;
    p->st = {t->st.idx, t->preguntas.tam + 1, 0, 0, 0, 0.0, 0.0};
    p->encuestados = lista_crear();
    lista_agregar_final(&t->preguntas, p);
    e->pregunta_actual = p;
}

// O(N): hay que buscar el encuestado recorriendo el registro.
static void al_leer_id(void* ctx, int id) {
    EncuestaL* e = (EncuestaL*)ctx;
    Encuestado* enc = (Encuestado*)lista_buscar(&e->registro, tiene_id, &id);
    if (enc == nullptr) error_id("la pregunta usa un id que no existe", id);
    if (enc->asignado) error_id("el encuestado ya respondió una pregunta", id);
    enc->asignado = true;
    lista_agregar_final(&e->pregunta_actual->encuestados, enc);
}

static void al_terminar_pregunta(void* ctx) {
    ((EncuestaL*)ctx)->pregunta_actual = nullptr;
}

// Carga el archivo en las listas y valida los ids.
// Tiempo: O(N²), por las N búsquedas lineales de unicidad y las N de asignación.
// Espacio: O(N).
void encuesta_cargar(EncuestaL* e, const char* ruta) {
    static const ManejadoresLector MANEJADORES = {al_leer_cabecera,    al_leer_encuestado, al_leer_tema,
                                                  al_iniciar_pregunta, al_leer_id,         al_terminar_pregunta};
    e->registro = lista_crear();
    e->temas = lista_crear();
    e->tema_actual = nullptr;
    e->pregunta_actual = nullptr;
    leer_encuesta(ruta, &MANEJADORES, e);

    for (Nodo* n = e->registro.cabeza; n != nullptr; n = n->sig) {
        const Encuestado* enc = (const Encuestado*)n->dato;
        if (!enc->asignado) error_id("el encuestado no respondió ninguna pregunta", enc->id);
    }
}

// ---------- Promedios y ordenamientos ----------

// O(n_q): un recorrido de los encuestados de la pregunta.
static void calcular_pregunta(PreguntaL* p) {
    for (Nodo* n = p->encuestados.cabeza; n != nullptr; n = n->sig) {
        const Encuestado* enc = (const Encuestado*)n->dato;
        p->st.suma_op += enc->opinion;
        p->st.suma_exp += enc->experticia;
    }
    p->st.n = p->encuestados.tam;
    p->st.prom_op = (double)p->st.suma_op / p->st.n;
    p->st.prom_exp = (double)p->st.suma_exp / p->st.n;
}

// O(M): promedio de los promedios de sus preguntas. Se llama ANTES de ordenar las
// preguntas para que ambas soluciones sumen los doubles en el mismo orden.
static void calcular_tema(TemaL* t) {
    double suma_op = 0.0, suma_exp = 0.0;
    for (Nodo* n = t->preguntas.cabeza; n != nullptr; n = n->sig) {
        const PreguntaL* p = (const PreguntaL*)n->dato;
        suma_op += p->st.prom_op;
        suma_exp += p->st.prom_exp;
        t->st.n += p->st.n;
    }
    t->st.prom_op = suma_op / t->preguntas.tam;
    t->st.prom_exp = suma_exp / t->preguntas.tam;
}

// Calcula los promedios y hace los cuatro ordenamientos de la especificación.
// Tiempo: Σ O(n_q²) + O(K·M²) + O(K²) + O(N²) = O(N²); domina la lista global.
// Espacio: O(1) adicional, el insertion sort solo reenlaza nodos.
void encuesta_ordenar(EncuestaL* e) {
    for (Nodo* nt = e->temas.cabeza; nt != nullptr; nt = nt->sig) {
        TemaL* t = (TemaL*)nt->dato;
        for (Nodo* np = t->preguntas.cabeza; np != nullptr; np = np->sig) {
            PreguntaL* p = (PreguntaL*)np->dato;
            calcular_pregunta(p);
            lista_ordenar_insercion(&p->encuestados, cmp_encuestado_pregunta);
        }
        calcular_tema(t);
        lista_ordenar_insercion(&t->preguntas, cmp_pregunta);
    }
    lista_ordenar_insercion(&e->temas, cmp_tema);
    lista_ordenar_insercion(&e->registro, cmp_encuestado_global);
}

// ---------- Consultas ----------

// Un recorrido del registro y otro de todas las preguntas, conservando el primero
// y el último según cada criterio. Tiempo: O(N + P). Espacio: O(1).
Consultas encuesta_consultar(const EncuestaL* e) {
    Consultas c = {};  // todos los punteros en nullptr y los promedios en 0
    long long suma_op = 0, suma_exp = 0;
    for (Nodo* n = e->registro.cabeza; n != nullptr; n = n->sig) {
        const Encuestado* enc = (const Encuestado*)n->dato;
        extremos_actualizar(&c.encuestados_exp, enc, cmp_encuestado_global);
        extremos_actualizar(&c.encuestados_op, enc, cmp_encuestado_pregunta);
        suma_op += enc->opinion;
        suma_exp += enc->experticia;
    }
    c.prom_op = (double)suma_op / e->registro.tam;
    c.prom_exp = (double)suma_exp / e->registro.tam;

    for (Nodo* nt = e->temas.cabeza; nt != nullptr; nt = nt->sig) {
        const TemaL* t = (const TemaL*)nt->dato;
        for (Nodo* np = t->preguntas.cabeza; np != nullptr; np = np->sig) {
            const PreguntaL* p = (const PreguntaL*)np->dato;
            extremos_actualizar(&c.preguntas_op, &p->st, cmp_pregunta);
            extremos_actualizar(&c.preguntas_exp, &p->st, cmp_pregunta_exp);
        }
    }
    return c;
}

// ---------- Salida y liberación ----------

static void imprimir_ids(const Lista* l) {
    for (Nodo* n = l->cabeza; n != nullptr; n = n->sig) {
        salida_id(((const Encuestado*)n->dato)->id, n == l->cabeza);
    }
}

// Recorre las listas ya ordenadas. O(N + P).
void encuesta_imprimir(const EncuestaL* e, const Consultas* c) {
    for (Nodo* nt = e->temas.cabeza; nt != nullptr; nt = nt->sig) {
        const TemaL* t = (const TemaL*)nt->dato;
        salida_tema(&t->st);
        for (Nodo* np = t->preguntas.cabeza; np != nullptr; np = np->sig) {
            const PreguntaL* p = (const PreguntaL*)np->dato;
            salida_pregunta_inicio(&p->st);
            imprimir_ids(&p->encuestados);
            salida_pregunta_fin();
        }
    }
    salida_global_inicio();
    imprimir_ids(&e->registro);
    salida_global_fin();
    salida_resultados(c);
}

// O(N + P). Cada Encuestado se libera una sola vez, desde el registro.
void encuesta_liberar(EncuestaL* e) {
    for (Nodo* nt = e->temas.cabeza; nt != nullptr; nt = nt->sig) {
        TemaL* t = (TemaL*)nt->dato;
        for (Nodo* np = t->preguntas.cabeza; np != nullptr; np = np->sig) {
            PreguntaL* p = (PreguntaL*)np->dato;
            lista_liberar(&p->encuestados);
            delete p;
        }
        lista_liberar(&t->preguntas);
        delete[] t->st.nombre;
        delete t;
    }
    lista_liberar(&e->temas);
    for (Nodo* n = e->registro.cabeza; n != nullptr; n = n->sig) {
        encuestado_liberar((Encuestado*)n->dato);
    }
    lista_liberar(&e->registro);
}
