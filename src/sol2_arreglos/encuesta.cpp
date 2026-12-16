#include "sol2_arreglos/encuesta.h"

#include "comun/lector.h"
#include "comun/salida.h"

// Las preguntas no anuncian su tamaño en el archivo: empiezan pequeñas y crecen.
static const int CAP_INICIAL_PREGUNTA = 8;

// ---------- Carga ----------

// Aquí ya se conocen N, K y M, así que esos arreglos nunca tienen que crecer.
static void al_leer_cabecera(void* ctx, int k, int m, int, int, int n) {
    EncuestaA* e = (EncuestaA*)ctx;
    e->K = k;
    e->M = m;
    e->N = n;
    e->registro = arreglo_crear(n);
    e->temas = arreglo_crear(k);
}

static void al_leer_encuestado(void* ctx, int id, const char* nombre, int experticia, int opinion) {
    EncuestaA* e = (EncuestaA*)ctx;
    arreglo_agregar(&e->registro, encuestado_crear(id, nombre, experticia, opinion));
}

// Ordena el registro por id y verifica que no haya repetidos: si los hay, al
// ordenar quedan vecinos. O(N log N).
static void preparar_registro(EncuestaA* e) {
    arreglo_heapsort(&e->registro, cmp_id_asc);
    for (int i = 1; i < e->registro.tam; i++) {
        const Encuestado* anterior = (const Encuestado*)e->registro.datos[i - 1];
        const Encuestado* actual = (const Encuestado*)e->registro.datos[i];
        if (anterior->id == actual->id) error_id("id de encuestado repetido", actual->id);
    }
}

static void al_leer_tema(void* ctx, const char* nombre) {
    EncuestaA* e = (EncuestaA*)ctx;
    // El primer tema indica que el registro está completo: ya se puede ordenar.
    if (e->temas.tam == 0) preparar_registro(e);
    TemaA* t = new TemaA;
    t->st = {e->temas.tam + 1, copiar_texto(nombre), 0, 0.0, 0.0};
    t->preguntas = arreglo_crear(e->M);
    arreglo_agregar(&e->temas, t);
    e->tema_actual = t;
}

static void al_iniciar_pregunta(void* ctx) {
    EncuestaA* e = (EncuestaA*)ctx;
    TemaA* t = e->tema_actual;
    PreguntaA* p = new PreguntaA;
    p->st = {t->st.idx, t->preguntas.tam + 1, 0, 0, 0, 0.0, 0.0};
    p->encuestados = arreglo_crear(CAP_INICIAL_PREGUNTA);
    arreglo_agregar(&t->preguntas, p);
    e->pregunta_actual = p;
}

// O(log N): búsqueda binaria por id en el registro.
static void al_leer_id(void* ctx, int id) {
    EncuestaA* e = (EncuestaA*)ctx;
    Encuestado clave = {id, nullptr, 0, 0, false};  // cmp_id_asc solo mira el id
    Encuestado* enc = (Encuestado*)arreglo_busqueda_binaria(&e->registro, &clave, cmp_id_asc);
    if (enc == nullptr) error_id("la pregunta usa un id que no existe", id);
    if (enc->asignado) error_id("el encuestado ya respondió una pregunta", id);
    enc->asignado = true;
    arreglo_agregar(&e->pregunta_actual->encuestados, enc);
}

static void al_terminar_pregunta(void* ctx) {
    ((EncuestaA*)ctx)->pregunta_actual = nullptr;
}

// Carga el archivo en los arreglos y valida los ids.
// Tiempo: O(N log N), por ordenar el registro y hacer N búsquedas binarias.
// Espacio: O(N).
void encuesta_cargar(EncuestaA* e, const char* ruta) {
    static const ManejadoresLector MANEJADORES = {al_leer_cabecera,    al_leer_encuestado, al_leer_tema,
                                                  al_iniciar_pregunta, al_leer_id,         al_terminar_pregunta};
    e->tema_actual = nullptr;
    e->pregunta_actual = nullptr;
    leer_encuesta(ruta, &MANEJADORES, e);

    for (int i = 0; i < e->registro.tam; i++) {
        const Encuestado* enc = (const Encuestado*)e->registro.datos[i];
        if (!enc->asignado) error_id("el encuestado no respondió ninguna pregunta", enc->id);
    }
}

// ---------- Promedios y ordenamientos ----------

// O(n_q): un recorrido de los encuestados de la pregunta.
static void calcular_pregunta(PreguntaA* p) {
    for (int i = 0; i < p->encuestados.tam; i++) {
        const Encuestado* enc = (const Encuestado*)p->encuestados.datos[i];
        p->st.suma_op += enc->opinion;
        p->st.suma_exp += enc->experticia;
    }
    p->st.n = p->encuestados.tam;
    p->st.prom_op = (double)p->st.suma_op / p->st.n;
    p->st.prom_exp = (double)p->st.suma_exp / p->st.n;
}

// O(M): promedio de los promedios de sus preguntas. Se llama ANTES de ordenar las
// preguntas para que ambas soluciones sumen los doubles en el mismo orden.
static void calcular_tema(TemaA* t) {
    double suma_op = 0.0, suma_exp = 0.0;
    for (int i = 0; i < t->preguntas.tam; i++) {
        const PreguntaA* p = (const PreguntaA*)t->preguntas.datos[i];
        suma_op += p->st.prom_op;
        suma_exp += p->st.prom_exp;
        t->st.n += p->st.n;
    }
    t->st.prom_op = suma_op / t->preguntas.tam;
    t->st.prom_exp = suma_exp / t->preguntas.tam;
}

// Calcula los promedios y hace los cuatro ordenamientos de la especificación.
// Tiempo: O(N log Nmax) + O(K·M log M) + O(K log K) + O(N log N) = O(N log N).
// Espacio: O(N), por el arreglo de la lista global.
void encuesta_ordenar(EncuestaA* e) {
    for (int i = 0; i < e->temas.tam; i++) {
        TemaA* t = (TemaA*)e->temas.datos[i];
        for (int j = 0; j < t->preguntas.tam; j++) {
            PreguntaA* p = (PreguntaA*)t->preguntas.datos[j];
            calcular_pregunta(p);
            arreglo_heapsort(&p->encuestados, cmp_encuestado_pregunta);
        }
        calcular_tema(t);
        arreglo_heapsort(&t->preguntas, cmp_pregunta);
    }
    arreglo_heapsort(&e->temas, cmp_tema);

    // Arreglo aparte para no perder el orden por id del registro.
    e->global = arreglo_crear(e->registro.tam);
    for (int i = 0; i < e->registro.tam; i++) arreglo_agregar(&e->global, e->registro.datos[i]);
    arreglo_heapsort(&e->global, cmp_encuestado_global);
}

// ---------- Consultas ----------

// Un recorrido de la lista global y otro de todas las preguntas, conservando el
// primero y el último según cada criterio. Tiempo: O(N + P). Espacio: O(1).
Consultas encuesta_consultar(const EncuestaA* e) {
    Consultas c = {};  // todos los punteros en nullptr y los promedios en 0
    long long suma_op = 0, suma_exp = 0;
    for (int i = 0; i < e->global.tam; i++) {
        const Encuestado* enc = (const Encuestado*)e->global.datos[i];
        extremos_actualizar(&c.encuestados_exp, enc, cmp_encuestado_global);
        extremos_actualizar(&c.encuestados_op, enc, cmp_encuestado_pregunta);
        suma_op += enc->opinion;
        suma_exp += enc->experticia;
    }
    c.prom_op = (double)suma_op / e->global.tam;
    c.prom_exp = (double)suma_exp / e->global.tam;

    for (int i = 0; i < e->temas.tam; i++) {
        const TemaA* t = (const TemaA*)e->temas.datos[i];
        for (int j = 0; j < t->preguntas.tam; j++) {
            const PreguntaA* p = (const PreguntaA*)t->preguntas.datos[j];
            extremos_actualizar(&c.preguntas_op, &p->st, cmp_pregunta);
            extremos_actualizar(&c.preguntas_exp, &p->st, cmp_pregunta_exp);
        }
    }
    return c;
}

// ---------- Salida y liberación ----------

static void imprimir_ids(const Arreglo* a) {
    for (int i = 0; i < a->tam; i++) salida_id(((const Encuestado*)a->datos[i])->id, i == 0);
}

// Recorre los arreglos ya ordenados. O(N + P).
void encuesta_imprimir(const EncuestaA* e, const Consultas* c) {
    for (int i = 0; i < e->temas.tam; i++) {
        const TemaA* t = (const TemaA*)e->temas.datos[i];
        salida_tema(&t->st);
        for (int j = 0; j < t->preguntas.tam; j++) {
            const PreguntaA* p = (const PreguntaA*)t->preguntas.datos[j];
            salida_pregunta_inicio(&p->st);
            imprimir_ids(&p->encuestados);
            salida_pregunta_fin();
        }
    }
    salida_global_inicio();
    imprimir_ids(&e->global);
    salida_global_fin();
    salida_resultados(c);
}

// O(N + P). Cada Encuestado se libera una sola vez, desde el registro.
void encuesta_liberar(EncuestaA* e) {
    for (int i = 0; i < e->temas.tam; i++) {
        TemaA* t = (TemaA*)e->temas.datos[i];
        for (int j = 0; j < t->preguntas.tam; j++) {
            PreguntaA* p = (PreguntaA*)t->preguntas.datos[j];
            arreglo_liberar(&p->encuestados);
            delete p;
        }
        arreglo_liberar(&t->preguntas);
        delete[] t->st.nombre;
        delete t;
    }
    arreglo_liberar(&e->temas);
    for (int i = 0; i < e->registro.tam; i++) encuestado_liberar((Encuestado*)e->registro.datos[i]);
    arreglo_liberar(&e->registro);
    arreglo_liberar(&e->global);
}
