# Guía de sustentación

Material de estudio para el video. No se entrega. El guion con los tiempos está en `06-guion-video.md`.

**La idea en 20 segundos:** hay dos soluciones con la misma salida. La primera usa listas enlazadas, busca recorriendo y ordena con insertion sort: O(N²). La segunda usa arreglos, busca con búsqueda binaria y ordena con heapsort: O(N log N). Con 30 139 encuestados, la segunda es 243 veces más rápida.

## 1. Traza del insertion sort: Pregunta 1.2

El archivo dice `1 9 12 6`. Orden: opinión desc, experticia desc, id asc.

| id | opinión | experticia |
|---|---|---|
| 1 | 6 | 1 |
| 9 | 5 | 7 |
| 12 | 8 | 6 |
| 6 | 9 | 8 |

1. **Sale el 1.** `ordenada` está vacía, entra a la cabeza.
   `1` · pendientes: 9 → 12 → 6
2. **Sale el 9 (op 5).** ¿Va antes que la cabeza, el 1 (op 6)? No. `p` = 1 y `p.sig` es nulo, así que entra después de `p`.
   `1 → 9` · pendientes: 12 → 6
3. **Sale el 12 (op 8).** ¿Va antes que el 1 (op 6)? Sí, entra a la cabeza.
   `12 → 1 → 9` · pendiente: 6
4. **Sale el 6 (op 9).** ¿Va antes que el 12 (op 8)? Sí, entra a la cabeza.
   `6 → 12 → 1 → 9`

Resultado: **(6, 12, 1, 9)** con 3 comparaciones. La experticia nunca decidió porque no hubo empates en opinión.

**Para el video:** muestra que no se crean nodos, solo cambian las flechas `sig`. En el paso 3, por ejemplo: `x.sig = cabeza` y `cabeza = x`.

## 2. Heap de la lista global del caso 00

Orden global: experticia desc, id desc. El max-heap pone arriba al **mayor**, y mayor significa "va más al final": menor experticia y, si empatan, menor id.

| id | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| experticia | 1 | 7 | 9 | 10 | 7 | 8 | 2 | 4 | 7 | 2 | 1 | 6 |

### Construcción

El arreglo llega ordenado por id, porque el registro se ordenó así para la búsqueda binaria. Con n = 12 se hunde desde i = 12/2 − 1 = 5 hasta 0.

| i | Elemento | Qué pasa | Arreglo después |
|---|---|---|---|
| 5 | 6 | su hijo 12 (exp 6) va después que él (exp 8): cambian | 1 2 3 4 5 **12** 7 8 9 10 11 **6** |
| 4 | 5 | hijos 10 y 11; el mayor es 11 (exp 1): cambian | 1 2 3 4 **11** 12 7 8 9 10 **5** 6 |
| 3 | 4 | hijos 8 y 9; el mayor es 8 (exp 4): cambian | 1 2 3 **8** 11 12 7 **4** 9 10 5 6 |
| 2 | 3 | hijos 12 y 7; el mayor es 7 (exp 2): cambian | 1 2 **7** 8 11 12 **3** 4 9 10 5 6 |
| 1 | 2 | baja dos niveles: cambia con 11 y luego con 10 | 1 **11** 7 8 **10** 12 3 4 9 **2** 5 6 |
| 0 | 1 | es el mayor de todos (exp 1, menor id): no se mueve | igual |

Heap construido (id:experticia):

```
                         1:1
                 ┌────────┴────────┐
               11:1               7:2
             ┌───┴───┐          ┌──┴──┐
            8:4    10:2       12:6   3:9
           ┌─┴─┐   ┌─┴─┐      ┌┘
         4:10 9:7 2:7 5:7    6:8
```

### Primera extracción

Se intercambian la raíz (1) y la última posición (6). El **1 queda fijo al final**. Se hunde el 6: cambia con 11, con 10 y con 2.

```
                        11:1
                 ┌────────┴────────┐
               10:2               7:2
             ┌───┴───┐          ┌──┴──┐
            8:4     2:7       12:6   3:9
           ┌─┴─┐   ┌─┴─┐
         4:10 9:7 6:8 5:7              fijo: 1
```

### Segunda extracción

Se intercambian el 11 y el último del heap (5). El **11 queda fijo**. Se hunde el 5: cambia con 7 y con 12.

```
                         7:2
                 ┌────────┴────────┐
               10:2              12:6
             ┌───┴───┐          ┌──┴──┐
            8:4     2:7        5:7   3:9
           ┌─┴─┐   ┌┘
         4:10 9:7 6:8                  fijos: 11, 1
```

Detalle que conviene explicar: 7 y 10 empatan en experticia 2. Gana el 7 porque tiene menor id y en la lista global el id va descendente, así que el 7 va más al final.

Los siguientes en salir son 7, 10, 8, 12, 2, 5, 9, 6, 3, y el 4 queda de primero. Leído de izquierda a derecha: **4, 3, 6, 9, 5, 2, 12, 8, 10, 7, 11, 1**.

## 3. El porqué de cada complejidad

**Solución 1**
- **Cargar, O(N²):** antes de agregar cada encuestado se recorre el registro para ver si su id ya existe: 0 + 1 + 2 + … + (N − 1).
- **Asignar ids, O(N²):** son N búsquedas, y cada una recorre en promedio media lista.
- **Insertion sort, Θ(n²):** cada nodo recorre en promedio la mitad de la parte ordenada, unas n²/4 comparaciones.
- **Mejor caso, Θ(n):** la entrada viene al revés y cada nodo entra por la cabeza con una comparación.
- **Preguntas, O(K·M²) ⊆ O(N²):** K·M² = P·M, y tanto P como M son ≤ N porque cada pregunta tiene al menos una persona.

**Solución 2**
- **Agregar, O(1) amortizado:** al duplicar, las copias suman 1 + 2 + 4 + … < 2n en n inserciones.
- **Ordenar el registro por id, O(N log N):** un heapsort, una sola vez.
- **Asignar ids, O(N log N):** N búsquedas binarias; cada paso descarta la mitad.
- **`hundir`, O(log n):** baja a lo sumo la altura del árbol, que es ⌊log₂ n⌋.
- **Construir el heap, O(n):** la mitad de los nodos son hojas y no se hunden; solo unos pocos bajan mucho.
- **Heapsort, Θ(n log n):** n − 1 extracciones con un `hundir` cada una.
- **Encuestados de las preguntas, O(N log Nmax):** Σ n_q log n_q ≤ log Nmax · Σ n_q = N log Nmax.

**Ambas**
- **Consultas, O(N + P):** un recorrido guardando el primero y el último. Los promedios globales salen del mismo recorrido.

## 4. Multiplicación en cruz y EPS

**Preguntas: en cruz.** a/n_a > b/n_b equivale a a·n_b > b·n_a si los denominadores son positivos. Son enteros, así que el resultado es exacto. Se usa `long long` porque el producto puede no caber en 32 bits.

**Temas: EPS.** El promedio de un tema suma fracciones con denominadores distintos; hacerlo exacto obligaría a manejar un denominador común enorme. Se usa `double`, pero los `double` redondean y el resultado depende del orden de la suma:
- (1/2 + 2/3 + 1/3) / 3 = 0,49999999999999994
- (1/3 + 2/3 + 1/2) / 3 = 0,5

Son el mismo número. Comparando con `==`, el segundo tema quedaría primero por un error de redondeo. Con EPS = 10⁻⁹ se reconocen como empate y deciden los siguientes criterios. Es el caso 03.

## 5. Recorrido sugerido por el código (bloque 7 del video)

1. `src/sol2_arreglos/main.cpp`: las cuatro fases y dónde se mide el tiempo.
2. `src/sol2_arreglos/arreglo.cpp`: `hundir`, luego `arreglo_heapsort` y luego `arreglo_busqueda_binaria`.
3. `src/comun/comparadores.cpp`: `cmp_pregunta`, para mostrar la multiplicación en cruz.
4. `src/sol2_arreglos/encuesta.cpp`: `al_leer_tema`, donde se ordena el registro al llegar el primer tema.

## 6. Quince preguntas probables

**1. ¿Por qué las dos soluciones son realmente distintas?**
Una guarda todo en listas enlazadas y la otra en arreglos; ninguna usa la estructura de la otra. Por eso también cambian los algoritmos: sin acceso por índice no hay búsqueda binaria ni heapsort eficientes.

**2. Comparten código en `src/comun/`. ¿Eso no viola la regla?**
No. Ahí están el modelo de datos, los comparadores, el lector y el formato de la salida. Ninguno es un contenedor. El lector avisa dato por dato mediante callbacks y cada solución lo guarda en su estructura.

**3. ¿Por qué insertion sort y no merge sort en la lista?**
Merge sort sobre listas sería O(n log n). Elegí insertion sort porque es natural en una lista (insertar es O(1) una vez se conoce el lugar) y porque quería contrastar dos órdenes de complejidad distintos. Además, solo con merge sort la solución seguiría en O(N²) por las búsquedas lineales.

**4. ¿Por qué tu mejor caso es la entrada al revés, si en los libros es la entrada ordenada?**
El libro usa arreglos y busca desde el final. Una lista simple no puede retroceder, así que busco desde la cabeza y el caso se invierte.

**5. ¿Por qué heapsort y no quicksort?**
Heapsort garantiza Θ(n log n) también en el peor caso y ordena en el mismo arreglo. Quicksort tiene peor caso Θ(n²).

**6. Heapsort no es estable. ¿Importa?**
No. La estabilidad solo importa cuando hay elementos iguales, y mis criterios terminan en un identificador único: nunca hay empates.

**7. ¿Por qué un max-heap si la lista global va de mayor a menor experticia?**
"Mayor" se define con el comparador: es el que va más al final. El heap saca primero ese elemento y lo coloca en la última posición. Al terminar, el arreglo queda en orden de impresión.

**8. ¿Por qué la solución 2 tiene dos arreglos con los encuestados?**
El registro debe quedar ordenado por id para la búsqueda binaria, y la lista global va por experticia. Son dos arreglos de punteros a los mismos datos: cuesta O(N) de memoria.

**9. ¿Por qué duplicar la capacidad y no sumar una cantidad fija?**
Al sumar una constante c, habría n/c copias de tamaño creciente: Θ(n²) en total. Al duplicar, las copias suman menos de 2n, es decir O(1) amortizado por inserción.

**10. ¿Cómo sabes que las salidas son correctas?**
Hay casos con el resultado calculado a partir de la especificación antes de correr el código. Además, 200 instancias aleatorias se comparan entre las dos soluciones y una tercera implementación en Python con fracciones exactas.

**11. La pendiente te dio 2,23 y no 2. ¿La teoría falló?**
No. Las comparaciones son casi exactamente N²/4: 100,9 millones contra 100,3 de la teoría. Lo que sube es el costo de cada una. Por ejemplo, de 5,7 ns con N ≈ 1 000 a 18 ns con N ≈ 20 000. Hasta N ≈ 10 000, cuando los datos caben en la caché L2, la pendiente es 2,08.

**12. ¿Por qué el peor caso teórico tardó menos que el caso aleatorio?**
Hizo el doble de comparaciones, pero cada una costó unas 4 veces menos. Con el registro ya ordenado, los nodos están seguidos en memoria y el procesador anticipa las lecturas; con datos aleatorios, el recorrido salta por toda la memoria.

**13. ¿Qué parte de la solución 1 es la más lenta?**
Con N = 30 139, la carga toma 3,8 s y el orden 5,6 s. Las dos son cuadráticas: arreglar solo una no cambia la complejidad.

**14. ¿Qué errores tiene el ejemplo del enunciado?**
Las etiquetas 2.1 y 2.2 están intercambiadas en la salida y en la lista global falta el encuestado 8.

**15. ¿Qué pasa si el archivo está mal, por ejemplo con una persona en dos preguntas?**
El programa explica el error en stderr y termina con código 2. Cada encuestado tiene una marca `asignado`: si ya está en verdadero al asignarlo, se detecta en O(1).

## 7. Antes de grabar

- Haz las dos trazas en papel, sin mirar, hasta que salgan.
- Ten claro qué significa "mayor" en el heap: es lo que más confunde.
- Comandos de la demostración:

```bash
make
./bin/sol2 tests/casos/00_enunciado.txt
make test        # tarda unos 25 segundos
./bin/sol2 tests/casos/13_preguntas_grandes.txt --bench --quiet
./bin/sol1 tests/casos/13_preguntas_grandes.txt --bench --quiet
```
