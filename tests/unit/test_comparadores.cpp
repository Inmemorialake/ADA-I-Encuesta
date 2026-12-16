// Prueba unitaria de los comparadores: cada nivel de desempate de §4 y §5.1.
#include <cstdio>

#include "comun/comparadores.h"

static int pruebas = 0;
static int fallas = 0;

static int signo(int x) { return (x > 0) - (x < 0); }

// Verifica que a va antes que b y, por antisimetría, que b va después que a.
static void antes(const char* que, Comparador cmp, const void* a, const void* b) {
    pruebas++;
    if (signo(cmp(a, b)) != -1 || signo(cmp(b, a)) != 1 || cmp(a, a) != 0 || cmp(b, b) != 0) {
        printf("FALLA  comparadores: %s\n", que);
        fallas++;
    }
}

static Encuestado enc(int id, int experticia, int opinion) {
    Encuestado e = {id, nullptr, experticia, opinion, false};
    return e;
}

static StatsPregunta preg(int tema, int idx, int n, long long suma_op, long long suma_exp) {
    StatsPregunta p = {tema, idx, n, suma_op, suma_exp, 0.0, 0.0};
    return p;
}

static StatsTema tema(int idx, int n, double prom_op, double prom_exp) {
    StatsTema t = {idx, nullptr, n, prom_op, prom_exp};
    return t;
}

static void probar_encuestados() {
    Encuestado a = enc(5, 1, 9), b = enc(1, 10, 8);
    antes("pregunta: mayor opinión primero", cmp_encuestado_pregunta, &a, &b);
    antes("global: mayor experticia primero", cmp_encuestado_global, &b, &a);
    antes("id ascendente", cmp_id_asc, &b, &a);

    Encuestado c = enc(9, 7, 5), d = enc(2, 6, 5);
    antes("pregunta: empate en opinión, mayor experticia", cmp_encuestado_pregunta, &c, &d);

    Encuestado e = enc(3, 4, 4), f = enc(8, 4, 4);
    antes("pregunta: empate total, menor id", cmp_encuestado_pregunta, &e, &f);
    antes("global: empate en experticia, MAYOR id", cmp_encuestado_global, &f, &e);
}

static void probar_preguntas() {
    StatsPregunta a = preg(1, 2, 3, 10, 0), b = preg(1, 1, 10, 33, 100);  // 3.333 > 3.3
    antes("preguntas: prom_op como fracción", cmp_pregunta, &a, &b);
    antes("preguntas por experticia: prom_exp primero", cmp_pregunta_exp, &b, &a);

    StatsPregunta c = preg(1, 2, 2, 10, 9), d = preg(1, 1, 4, 20, 17);  // op 5 = 5; exp 4.5 > 4.25
    antes("preguntas: empate en op, mayor prom_exp", cmp_pregunta, &c, &d);

    StatsPregunta e = preg(1, 1, 2, 14, 8), f = preg(1, 2, 2, 12, 8);  // exp igual, op 7 > 6
    antes("preguntas por experticia: empate, mayor prom_op", cmp_pregunta_exp, &e, &f);

    StatsPregunta g = preg(2, 2, 6, 2, 4), h = preg(1, 1, 3, 1, 2);  // 2/6 = 1/3 y 4/6 = 2/3
    antes("preguntas: empate en promedios, mayor n", cmp_pregunta, &g, &h);
    antes("preguntas por experticia: ídem", cmp_pregunta_exp, &g, &h);

    StatsPregunta i = preg(1, 9, 3, 6, 6), j = preg(2, 1, 3, 6, 6), k = preg(2, 10, 3, 6, 6);
    antes("preguntas: etiqueta, primero el tema", cmp_pregunta, &i, &j);
    antes("preguntas: etiqueta numérica (2.1 < 2.10)", cmp_pregunta, &j, &k);

    // 10 - 1/1000000 > 10 - 1/999999. Los productos no caben en 32 bits: exige long long.
    StatsPregunta l = preg(1, 1, 1000000, 9999999, 0), m = preg(1, 2, 999999, 9999989, 0);
    antes("preguntas: productos grandes", cmp_pregunta, &l, &m);
}

static void probar_temas() {
    StatsTema a = tema(2, 1, 5.5, 0.0), b = tema(1, 9, 5.4, 9.0);
    antes("temas: mayor prom_op", cmp_tema, &a, &b);

    // 0.1+0.2+0.3 y 0.3+0.2+0.1 difieren en el último bit: EPS los iguala.
    StatsTema c = tema(1, 5, (0.3 + 0.2) + 0.1, 3.0), d = tema(2, 5, (0.1 + 0.2) + 0.3, 3.0);
    antes("temas: EPS e índice", cmp_tema, &c, &d);

    StatsTema e = tema(3, 1, 5.0, 4.0), f = tema(1, 9, 5.0, 3.0);
    antes("temas: empate en op, mayor prom_exp", cmp_tema, &e, &f);

    StatsTema g = tema(4, 8, 5.0, 4.0), h = tema(1, 7, 5.0, 4.0);
    antes("temas: empate en promedios, mayor n", cmp_tema, &g, &h);
}

static void probar_extremos() {
    Encuestado v[4] = {enc(1, 5, 5), enc(2, 9, 2), enc(3, 1, 8), enc(4, 9, 3)};
    Extremos ext = {nullptr, nullptr};
    for (int i = 0; i < 4; i++) extremos_actualizar(&ext, &v[i], cmp_encuestado_global);
    pruebas++;
    if (ext.primero != &v[3] || ext.ultimo != &v[2]) {
        printf("FALLA  extremos_actualizar\n");
        fallas++;
    }
}

int main() {
    probar_encuestados();
    probar_preguntas();
    probar_temas();
    probar_extremos();
    printf("comparadores: %d correctos, %d fallidos\n", pruebas - fallas, fallas);
    return fallas == 0 ? 0 : 1;
}
