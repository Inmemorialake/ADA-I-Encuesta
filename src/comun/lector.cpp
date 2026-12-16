#include "comun/lector.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

static const char PREFIJO_TEMA[] = "TEMA|";
static const int LARGO_PREFIJO = 5;

struct Lector {
    FILE* archivo;
    char* linea;  // búfer reutilizado entre líneas; crece si una no cabe
    int cap;
    int numero;   // número de la línea actual, para los mensajes de error
};

void error_id(const char* mensaje, int id) {
    fprintf(stderr, "Error en la entrada: %s: %d\n", mensaje, id);
    exit(2);
}

[[noreturn]] static void error_linea(const Lector* l, const char* mensaje) {
    fprintf(stderr, "Error en la entrada (línea %d): %s\n", l->numero, mensaje);
    exit(2);
}

// Duplica el búfer de línea conservando su contenido.
static void agrandar_bufer(Lector* l) {
    char* nuevo = new char[l->cap * 2];
    memcpy(nuevo, l->linea, l->cap);
    delete[] l->linea;
    l->linea = nuevo;
    l->cap *= 2;
}

// Lee una línea física de cualquier longitud. Devuelve false al final del archivo.
static bool leer_linea_fisica(Lector* l) {
    int largo = 0;
    while (fgets(l->linea + largo, l->cap - largo, l->archivo) != nullptr) {
        largo += (int)strlen(l->linea + largo);
        if (largo > 0 && l->linea[largo - 1] == '\n') break;
        // Sin '\n' la línea no cupo completa (o es la última del archivo).
        if (largo == l->cap - 1) agrandar_bufer(l);
    }
    if (largo == 0) return false;
    l->numero++;
    // Quita el fin de línea (también el '\r' de Windows) y los espacios finales.
    while (largo > 0 && strchr("\r\n \t", l->linea[largo - 1]) != nullptr) largo--;
    l->linea[largo] = '\0';
    return true;
}

// Avanza a la siguiente línea con contenido, saltando vacías y comentarios.
static bool siguiente_linea(Lector* l) {
    while (leer_linea_fisica(l)) {
        if (l->linea[0] != '\0' && l->linea[0] != '#') return true;
    }
    return false;
}

static void exigir_linea(Lector* l, const char* mensaje_si_falta) {
    if (!siguiente_linea(l)) error_linea(l, mensaje_si_falta);
}

// Lee un entero en *cursor y lo deja justo después del número. Devuelve false
// si no hay un entero o si no cabe en un int.
static bool leer_entero(const char** cursor, int* valor) {
    const char* p = *cursor;
    while (*p == ' ' || *p == '\t') p++;
    bool negativo = (*p == '-');
    if (negativo) p++;
    if (*p < '0' || *p > '9') return false;
    long long acumulado = 0;
    while (*p >= '0' && *p <= '9') {
        acumulado = acumulado * 10 + (*p - '0');
        if (acumulado > INT32_MAX) return false;
        p++;
    }
    *valor = (int)(negativo ? -acumulado : acumulado);
    *cursor = p;
    return true;
}

static bool es_linea_tema(const char* linea) {
    return strncmp(linea, PREFIJO_TEMA, LARGO_PREFIJO) == 0;
}

// Líneas "K M NMIN NMAX" y "N".
static void leer_cabecera(Lector* l, int* k, int* m, int* nmin, int* nmax, int* n) {
    exigir_linea(l, "falta la línea K M NMIN NMAX");
    const char* p = l->linea;
    if (!leer_entero(&p, k) || !leer_entero(&p, m) || !leer_entero(&p, nmin) ||
        !leer_entero(&p, nmax) || *p != '\0') {
        error_linea(l, "se esperaban 4 enteros: K M NMIN NMAX");
    }
    if (*k < 1 || *m < 1 || *nmin < 1 || *nmax < 1) {
        error_linea(l, "K, M, NMIN y NMAX deben ser positivos");
    }
    if (*nmin >= *nmax) error_linea(l, "NMIN debe ser menor que NMAX");

    exigir_linea(l, "falta la línea con N");
    p = l->linea;
    if (!leer_entero(&p, n) || *p != '\0' || *n < 1) {
        error_linea(l, "se esperaba N, un entero positivo");
    }
}

// Línea "<id>|<nombre>|<experticia>|<opinion>".
static void leer_encuestado(Lector* l, const ManejadoresLector* man, void* ctx) {
    static const char FORMATO[] = "se esperaba <id>|<nombre>|<experticia>|<opinion>";
    exigir_linea(l, "hay menos encuestados que N");
    if (es_linea_tema(l->linea)) error_linea(l, "hay menos encuestados que N");

    int id, experticia, opinion;
    const char* p = l->linea;
    if (!leer_entero(&p, &id) || *p != '|') error_linea(l, FORMATO);
    char* nombre = strchr(l->linea, '|') + 1;  // p ya está en ese primer '|'
    char* fin_nombre = strchr(nombre, '|');
    if (fin_nombre == nullptr || fin_nombre == nombre) error_linea(l, FORMATO);
    p = fin_nombre + 1;
    if (!leer_entero(&p, &experticia) || *p != '|') error_linea(l, FORMATO);
    p++;
    if (!leer_entero(&p, &opinion) || *p != '\0') error_linea(l, FORMATO);

    if (id < 1) error_linea(l, "el id debe ser positivo");
    if (experticia < 0 || experticia > 10) error_linea(l, "la experticia debe estar en [0, 10]");
    if (opinion < 0 || opinion > 10) error_linea(l, "la opinión debe estar en [0, 10]");

    *fin_nombre = '\0';  // separa el nombre dentro del búfer sin copiarlo
    man->on_encuestado(ctx, id, nombre, experticia, opinion);
}

// Línea de ids separados por espacios.
static void leer_pregunta(Lector* l, int nmin, int nmax, const ManejadoresLector* man, void* ctx) {
    exigir_linea(l, "un tema tiene menos de M preguntas");
    if (es_linea_tema(l->linea)) error_linea(l, "un tema tiene menos de M preguntas");

    man->on_inicio_pregunta(ctx);
    int cantidad = 0;
    const char* p = l->linea;
    while (*p != '\0') {
        int id;
        if (!leer_entero(&p, &id)) error_linea(l, "se esperaban ids separados por espacios");
        man->on_id(ctx, id);
        cantidad++;
    }
    if (cantidad < nmin) error_linea(l, "la pregunta tiene menos de NMIN encuestados");
    if (cantidad > nmax) error_linea(l, "la pregunta tiene más de NMAX encuestados");
    man->on_fin_pregunta(ctx);
}

void leer_encuesta(const char* ruta, const ManejadoresLector* man, void* ctx) {
    Lector l;
    l.archivo = fopen(ruta, "r");
    if (l.archivo == nullptr) {
        fprintf(stderr, "Error: no se pudo abrir el archivo '%s'\n", ruta);
        exit(1);
    }
    l.cap = 256;
    l.linea = new char[l.cap];
    l.numero = 0;

    int k, m, nmin, nmax, n;
    leer_cabecera(&l, &k, &m, &nmin, &nmax, &n);
    man->on_cabecera(ctx, k, m, nmin, nmax, n);

    for (int i = 0; i < n; i++) leer_encuestado(&l, man, ctx);

    for (int t = 0; t < k; t++) {
        exigir_linea(&l, "hay menos de K temas");
        if (!es_linea_tema(l.linea)) {
            error_linea(&l, "se esperaba TEMA|<nombre> (¿sobran encuestados o preguntas?)");
        }
        if (l.linea[LARGO_PREFIJO] == '\0') error_linea(&l, "el tema no tiene nombre");
        man->on_tema(ctx, l.linea + LARGO_PREFIJO);
        for (int p = 0; p < m; p++) leer_pregunta(&l, nmin, nmax, man, ctx);
    }
    if (siguiente_linea(&l)) error_linea(&l, "sobran líneas después del último tema");

    delete[] l.linea;
    fclose(l.archivo);
}
