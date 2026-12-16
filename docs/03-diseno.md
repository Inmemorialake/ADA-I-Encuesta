# 03 — Diseño de las soluciones

Los cambios hechos durante la implementación están en `decisiones-adicionales.md`.

**Notación:**
- N: total de encuestados.
- K: número de temas.
- M: preguntas por tema.
- P = K·M: total de preguntas.
- n_q: encuestados de la pregunta q, con Nmin ≤ n_q ≤ Nmax.

Como toda pregunta tiene al menos un encuestado: **K ≤ P ≤ N** y **K·M² = P·M ≤ N·M**.

## 1. Convención de comparadores

Todos los ordenamientos reciben un comparador al estilo de `qsort`:

```c
typedef int (*Comparador)(const void* a, const void* b);
// < 0  si a va ANTES que b en la salida final
// > 0  si a va DESPUÉS que b
// == 0 solo si a y b son el mismo elemento (los órdenes son totales, ver 02 §4)
```

Así, cada algoritmo de ordenamiento se escribe **una sola vez** y sirve para los cuatro criterios. Ambos ordenamientos dejan los elementos **ascendentes según el comparador**, es decir, en el orden final de impresión.

## 2. Módulo común (`src/comun/`)

Este módulo **no contiene contenedores**. Solo tiene lo que no depende de la estructura de datos:

| Archivo | Contenido |
|---|---|
| `modelo.h` | `Encuestado { int id; char* nombre; int experticia; int opinion; bool asignado; }`, `StatsPregunta { int tema, idx, n; long long suma_op, suma_exp; double prom_op, prom_exp; }`, `StatsTema { int idx; char* nombre; int n; double prom_op, prom_exp; }` |
| `comparadores.{h,cpp}` | `cmp_encuestado_pregunta` (02 §4.1), `cmp_pregunta` (§4.2), `cmp_tema` (§4.3), `cmp_encuestado_global` (§4.4), `cmp_pregunta_exp` (§5.1), `cmp_id_asc` (auxiliar de la solución 2) |
| `lector.{h,cpp}` | Lector por **callbacks**: recorre el archivo y llama a `on_cabecera(K,M,Nmin,Nmax,N)`, `on_encuestado(...)`, `on_tema(nombre)`, `on_inicio_pregunta()`, `on_id(id)` y `on_fin_pregunta()`. No guarda colecciones: cada solución decide dónde almacenar. También valida formato y rangos |
| `salida.{h,cpp}` | Funciones de impresión de una línea (tema, pregunta, encuestado, consultas). Los recorridos los hace cada solución con su estructura |
| `tiempo.h` | Temporizador con `std::chrono::steady_clock` (único header de la STL permitido) |

¿Por qué callbacks? Si el lector devolviera un arreglo con los datos leídos, la solución 1 estaría "cargando en arreglo" y eso viola la regla 2 del enunciado. Con callbacks, **cada solución carga directamente en su propia estructura**.

## 3. Solución 1 — Listas simplemente enlazadas

### Estructuras
```c
struct Nodo  { void* dato; Nodo* sig; };
struct Lista { Nodo* cabeza; Nodo* cola; int tam; };
```
Es una lista genérica de punteros con operaciones `lista_crear`, `lista_agregar_final` (O(1) gracias a `cola`), `lista_buscar(lista, pred)`, `lista_ordenar_insercion(lista, cmp)` y `lista_liberar`.

- **Registro:** `Lista` de `Encuestado*` en el orden de entrada. Esta misma lista, ya ordenada, **es la lista global** (02 §4.4).
- `PreguntaL { StatsPregunta st; Lista encuestados; }`
- `TemaL { StatsTema st; Lista preguntas; }`
- **Encuesta:** `Lista` de `TemaL*`.

### Algoritmos
- **Carga:** cada encuestado se agrega al final del registro (O(1)), pero antes se verifica que su id no esté repetido recorriendo el registro (O(N)). Cada `on_id` busca el encuestado en el registro con **búsqueda lineal** (O(N)), verifica que no esté `asignado` y lo agrega a la pregunta actual.
- **Insertion sort sobre lista:**
  ```
  ordenada ← vacía
  para cada nodo x de la lista original (desconectándolo):
      si ordenada está vacía o cmp(x, cabeza) < 0: insertar x al inicio
      si no: avanzar p desde la cabeza mientras p.sig ≠ nulo y cmp(p.sig, x) < 0;
             insertar x después de p
  lista ← ordenada (y se actualiza la cola)
  ```
  Reutiliza los nodos existentes: no reserva memoria nueva. Peor caso y caso promedio **Θ(n²)**. El mejor caso es **Θ(n)** y ocurre cuando la entrada viene en el *orden inverso* al final, porque cada elemento se inserta en la cabeza.
- **Promedios:** un recorrido por pregunta y otro por tema.
- **Consultas:** recorridos lineales que guardan el mejor y el peor según el comparador (02 §5).

### Complejidad
| Paso | Costo |
|---|---|
| Cargar registro y verificar ids únicos | O(N²) |
| Asignar ids a preguntas (búsqueda lineal) | O(N²) |
| Ordenar encuestados de cada pregunta | Σ O(n_q²) ≤ O(Nmax·N) |
| Ordenar preguntas de cada tema | O(K·M²) ⊆ O(N·M) |
| Ordenar temas | O(K²) |
| Ordenar la lista global | O(N²) |
| Promedios y consultas | O(N + P) |
| **Total** | **O(N²)** |

Espacio: O(N).

## 4. Solución 2 — Arreglos dinámicos de punteros

### Estructuras
```c
struct Arreglo { void** datos; int tam; int cap; };  // crece duplicando la capacidad
```
Operaciones: `arreglo_crear(cap)`, `arreglo_agregar` (O(1) amortizado), `arreglo_heapsort(arr, cmp)`, `arreglo_busqueda_binaria(arr, clave, cmp)` y `arreglo_liberar`.

- **Registro:** `Arreglo` de `Encuestado*`, creado con capacidad exacta N (se conoce desde la cabecera).
- `PreguntaA { StatsPregunta st; Arreglo encuestados; }`
- `TemaA { StatsTema st; Arreglo preguntas; }`
- **Encuesta:** `Arreglo` de `TemaA*`.
- **Lista global:** un `Arreglo` aparte con los mismos punteros del registro. Es necesario porque el registro queda ordenado por id para poder buscar.

### Algoritmos
- **Carga:** los encuestados se agregan al registro (O(N)). Cuando llega la primera línea `TEMA|`, el registro se ordena por id con heapsort (O(N log N)) y se verifica que no haya ids repetidos comparando vecinos (O(N)). Cada `on_id` hace una **búsqueda binaria** por id (O(log N)).
- **Heapsort (max-heap según el comparador):**
  ```
  construir heap: para i = ⌊n/2⌋−1 hasta 0: hundir(i, n)
  para fin = n−1 hasta 1:
      intercambiar(0, fin)      // el que va "más al final" queda en su lugar
      hundir(0, fin)
  hundir(i, n): mientras i tenga hijo en [0, n):
      h ← el hijo "mayor" (cmp(h1, h2) > 0 ⇒ h1 va después ⇒ es mayor)
      si cmp(h, i) > 0: intercambiar(i, h); i ← h; si no: parar
  ```
  Es in-place y cuesta **Θ(n log n)** en todos los casos. No es estable, pero como los órdenes son totales eso no afecta.
- **Búsqueda binaria** sobre el registro ordenado por id: O(log N).
- **Promedios y consultas:** igual que la solución 1, pero recorriendo arreglos.

### Complejidad
| Paso | Costo |
|---|---|
| Cargar registro, ordenarlo por id y verificar unicidad | O(N log N) |
| Asignar ids a preguntas (búsqueda binaria) | O(N log N) |
| Ordenar encuestados de cada pregunta | Σ O(n_q log n_q) ≤ O(N log Nmax) |
| Ordenar preguntas de cada tema | O(K·M log M) |
| Ordenar temas | O(K log K) |
| Copiar y ordenar la lista global | O(N log N) |
| Promedios y consultas | O(N + P) |
| **Total** | **O(N log N)** |

Espacio: O(N).

## 5. Por qué las soluciones son distintas (regla 1 del enunciado)

| | Solución 1 | Solución 2 |
|---|---|---|
| Contenedor | Lista enlazada (nodos dispersos en memoria) | Arreglo contiguo con acceso aleatorio |
| Búsqueda de encuestado | Lineal | Binaria sobre arreglo ordenado |
| Ordenamiento | Insertion sort reenlazando nodos | Heapsort in-place con índices |
| Complejidad | O(N²) | O(N log N) |

Lo único compartido son el modelo de datos, los comparadores, el lector y el formateo de líneas. Ninguno de ellos es una estructura de datos contenedora.
