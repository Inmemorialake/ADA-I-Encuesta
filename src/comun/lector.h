// Lector del archivo de entrada por callbacks. No guarda los datos: avisa de
// cada elemento y la solución lo almacena directamente en SU estructura. Si
// devolviera un arreglo, la solución 1 estaría cargando en un arreglo.
#ifndef LECTOR_H
#define LECTOR_H

struct ManejadoresLector {
    void (*on_cabecera)(void* ctx, int k, int m, int nmin, int nmax, int n);
    void (*on_encuestado)(void* ctx, int id, const char* nombre, int experticia, int opinion);
    void (*on_tema)(void* ctx, const char* nombre);
    void (*on_inicio_pregunta)(void* ctx);
    void (*on_id)(void* ctx, int id);
    void (*on_fin_pregunta)(void* ctx);
};

// Recorre el archivo una vez: O(tamaño del archivo) sin contar los callbacks.
// `ctx` se pasa sin tocar a cada callback. Valida formato, rangos y cantidades
// (§6); lo que exige buscar ids lo valida cada solución con su estructura.
// Termina el programa con 1 si no puede abrir el archivo y con 2 si es inválido.
void leer_encuesta(const char* ruta, const ManejadoresLector* manejadores, void* ctx);

// Reporta en stderr un error de validación sobre un id y termina con código 2.
[[noreturn]] void error_id(const char* mensaje, int id);

#endif
