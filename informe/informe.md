<div class="portada">

**Universidad del Valle**

Escuela de Ingeniería de Sistemas y Computación

Análisis y Diseño de Algoritmos I (2026-2)

# Mini Proyecto: procesamiento de una encuesta

**Autor:** Andrés Gerardo González Rosero

**Código:** 202416541

**Profesor:** Jesús Alexander Aranda Bueno

17 de diciembre de 2026

</div>

## 1. Introducción

Una consultoría tiene una encuesta con K temas y M preguntas por tema. Cada pregunta la responde un grupo de personas, y de cada persona se conoce su experticia y su opinión, ambas entre 0 y 10. Hay que ordenar los encuestados de cada pregunta, las preguntas de cada tema, los temas y la lista completa de encuestados, y además responder diez consultas sobre máximos, mínimos y promedios.

Este informe presenta dos soluciones con estructuras de datos distintas:

| | Estructuras | Algoritmos principales | Complejidad temporal |
|---|---|---|---|
| Solución 1 | Listas simplemente enlazadas | Búsqueda lineal e insertion sort | O(N²) |
| Solución 2 | Arreglos dinámicos de punteros | Búsqueda binaria y heapsort | O(N log N) |

Ambas están escritas en C++17 **al estilo de C**: `struct`, punteros y memoria manejada a mano, sin contenedores ni algoritmos de la biblioteca estándar. Así cada estructura y cada algoritmo queda a la vista, y su costo se puede analizar línea por línea.

**Notación.** N es el total de encuestados, P = K·M es el total de preguntas y n_q es el número de encuestados de la pregunta q, con Nmin ≤ n_q ≤ Nmax.

## 2. Especificación del problema

### 2.1 Entrada y salida

La entrada es un archivo de texto. Las líneas vacías y las que empiezan con `#` se ignoran.

```
K M NMIN NMAX
N
<id>|<nombre>|<experticia>|<opinion>     (N líneas, en cualquier orden)
TEMA|<nombre del tema>                   (K bloques)
<id> <id> ... <id>                       (M líneas por bloque, una por pregunta)
```

La salida muestra cada tema con su promedio, sus preguntas con sus promedios y los ids ordenados; luego, la lista global y los resultados de las consultas. Los promedios se imprimen con dos decimales. Si la entrada es inválida (rangos, ids repetidos, una persona en dos preguntas, etc.), el programa explica el problema en stderr y termina con código 2.

El promedio de un **tema** es el promedio de los promedios de sus preguntas, como pide el enunciado. Los promedios **globales** se calculan sobre los N encuestados.

### 2.2 Criterios de orden y decisiones de desempate

| Qué se ordena | Criterio del enunciado | Desempate agregado |
|---|---|---|
| Encuestados de una pregunta | opinión desc, experticia desc | id ascendente |
| Preguntas de un tema | promedio de opinión desc, promedio de experticia desc, n_q desc | etiqueta ascendente |
| Temas | promedio de opinión desc, promedio de experticia desc, número de encuestados desc | índice ascendente |
| Lista global | experticia desc, id desc | no hace falta: el id es único |

El enunciado no dice qué hacer si persiste el empate. Agregué un último criterio único en cada caso para que el orden sea **total**: nunca hay dos elementos iguales. La consecuencia es que solo existe una salida correcta, y cualquier algoritmo de ordenamiento correcto la produce, sea estable o no. Eso permite exigir que las dos soluciones impriman exactamente los mismos bytes.

Para las consultas de preguntas por experticia uso el orden simétrico: promedio de experticia, promedio de opinión, n_q y etiqueta. En todas las consultas, "mayor" es el primer elemento según el criterio y "menor" es el último.

**Comparación de promedios.** Los promedios de dos preguntas son fracciones y se comparan sin dividir: a/n_a > b/n_b equivale a a·n_b > b·n_a cuando los denominadores son positivos. Es aritmética entera, exacta. Los promedios de temas suman fracciones con denominadores distintos, así que se comparan como `double` con una tolerancia de 10⁻⁹. Sin ella habría errores reales: 1/2 + 2/3 + 1/3 y 1/3 + 2/3 + 1/2 son iguales, pero divididos entre 3 dan 0,49999999999999994 y 0,5 en un `double`. El caso de prueba 03 usa exactamente esos valores.

### 2.3 Erratas en el ejemplo del enunciado

Al recalcular el ejemplo a mano encontré dos errores en la salida impresa:

1. **Tema 2, etiquetas intercambiadas.** El grupo {11, 8, 7} es la Pregunta **2.1** (promedio 7,00) y {3, 4, 5} es la **2.2** (promedio 0,33). El enunciado las imprime al revés.
2. **Lista global incompleta.** Falta el encuestado 8, que tiene experticia 4.

La salida corregida, que ambas soluciones producen, es:

```
[8.25] Tema 1:
    [9.50] Pregunta 1.1: (2, 10)
    [7.00] Pregunta 1.2: (6, 12, 1, 9)
[3.67] Tema 2:
    [7.00] Pregunta 2.1: (8, 7, 11)
    [0.33] Pregunta 2.2: (4, 3, 5)
Lista de encuestados:
{4, 3, 6, 9, 5, 2, 12, 8, 10, 7, 11, 1}
```

## 3. Solución 1: listas simplemente enlazadas

### 3.1 Idea general

Todo se guarda en listas enlazadas. Cada encuestado se agrega al final de una lista de registro. Cuando el archivo menciona un id, se busca recorriendo esa lista. Cada lista se ordena **reenlazando sus propios nodos** con insertion sort, sin copiar los datos a otra estructura. Cuando el registro queda ordenado, él mismo es la lista global.

### 3.2 Estructuras de datos

```
struct Nodo  { void* dato; Nodo* sig; };
struct Lista { Nodo* cabeza; Nodo* cola; int tam; };
```

La Pregunta 1.2 del ejemplo, recién cargada:

```
Lista
 cabeza ──► [ 1 | ●]──► [ 9 | ●]──► [12 | ●]──► [ 6 | ∅]
 cola   ──────────────────────────────────────────▲
 tam = 4
```

La encuesta es una lista de temas; cada tema tiene una lista de preguntas y cada pregunta una lista de encuestados. Los nodos de las preguntas apuntan a los mismos encuestados del registro, así que los datos de cada persona se guardan una sola vez. El puntero `cola` permite agregar al final en O(1).

### 3.3 Algoritmos

**Búsqueda lineal.** Recorre la lista hasta encontrar el id. En una lista enlazada no hay alternativa mejor: aunque estuviera ordenada, no se puede saltar a la mitad.

```
buscar(lista, id):
    para cada nodo x de la lista:
        si x.dato.id = id: retornar x.dato
    retornar nulo
```

**Insertion sort sobre lista** (algoritmo existente, adaptado a listas simples). Mantiene una lista `ordenada`, que empieza vacía. Saca los nodos de la lista original uno por uno e inserta cada uno en su lugar. La versión clásica sobre arreglos busca el lugar de derecha a izquierda; una lista simple no permite retroceder, así que aquí se busca desde la cabeza.

```
ordenar(lista, cmp):
    ordenada ← vacía
    para cada nodo x de la lista original (desconectándolo):
        si ordenada está vacía o cmp(x, cabeza de ordenada) < 0:
            insertar x al inicio
        si no:
            p ← cabeza de ordenada
            mientras p.sig ≠ nulo y cmp(p.sig, x) < 0: p ← p.sig
            insertar x después de p
    lista ← ordenada
```

`cmp(a, b) < 0` significa que a va antes que b en la salida. La **invariante** es que `ordenada` siempre está ordenada y contiene exactamente los nodos ya procesados; al terminar los contiene a todos.

**Traza con la Pregunta 1.2.** Los datos son (opinión, experticia): 1 = (6, 1), 9 = (5, 7), 12 = (8, 6) y 6 = (9, 8).

| Paso | x | Comparaciones | `ordenada` después |
|---|---|---|---|
| 1 | 1 (op 6) | ninguna, la lista está vacía | 1 |
| 2 | 9 (op 5) | con 1: 5 < 6, va después; no hay más nodos | 1 → 9 |
| 3 | 12 (op 8) | con 1: 8 > 6, va antes | 12 → 1 → 9 |
| 4 | 6 (op 9) | con 12: 9 > 8, va antes | 6 → 12 → 1 → 9 |

El resultado es (6, 12, 1, 9), con solo 3 comparaciones.

**Mejor y peor caso.** El mejor caso es una entrada en el **orden inverso** al final: cada nodo va antes que todos los anteriores, se inserta en la cabeza con una comparación y el total es n − 1, o sea Θ(n). El peor es una entrada **ya ordenada**: cada nodo recorre toda la lista `ordenada` para quedar al final, con 1 + 2 + … + (n − 1) = n(n − 1)/2 comparaciones, o sea Θ(n²). Es lo contrario de la versión sobre arreglos, justamente porque aquí se busca desde la cabeza. En promedio cada nodo recorre la mitad de la lista: unas n²/4 comparaciones, también Θ(n²).

**Consultas.** Un recorrido lineal conserva el primero y el último según el comparador. No hace falta volver a ordenar.

### 3.4 Análisis de complejidad

| Paso | Costo | Deducción |
|---|---|---|
| Cargar el registro verificando ids únicos | O(N²) | antes de agregar el i-ésimo se recorren los i − 1 anteriores |
| Asignar ids a preguntas | O(N²) | N búsquedas lineales de O(N) |
| Ordenar los encuestados de cada pregunta | O(Nmax·N) | Σ n_q² ≤ Nmax·Σ n_q = Nmax·N |
| Ordenar las preguntas de cada tema | O(K·M²) | K listas de M elementos |
| Ordenar los temas | O(K²) | una lista de K elementos |
| Ordenar la lista global | O(N²) | una lista de N elementos |
| Promedios y consultas | O(N + P) | recorridos lineales |
| **Total** | **O(N²)** | |

Los términos con K y M no superan a N². Toda pregunta tiene al menos un encuestado, así que K ≤ P ≤ N y M ≤ P ≤ N. Entonces K·M² = P·M ≤ N·M ≤ N² y K² ≤ N². Para los encuestados de las preguntas, Σ n_q² ≤ (Σ n_q)² = N².

Ni siquiera el mejor caso del insertion sort baja el total: las búsquedas de la carga siguen siendo cuadráticas.

**Espacio:** O(N). El ordenamiento usa O(1) adicional.

## 4. Solución 2: arreglos dinámicos y heapsort

### 4.1 Idea general

Los datos se guardan en arreglos de punteros. Al terminar de leer los encuestados, el registro se ordena por id una sola vez; desde ahí, cada id se encuentra con búsqueda binaria. Todos los ordenamientos se hacen con heapsort. La lista global es un segundo arreglo con los mismos punteros, porque el registro debe conservar su orden por id.

### 4.2 Estructuras de datos

```
struct Arreglo { void** datos; int tam; int cap; };

 datos ──► [ ● | ● | ● | ● | ● |   |   |   ]     tam = 5, cap = 8
             │   │   │   │   │
             ▼   ▼   ▼   ▼   ▼
            encuestados (compartidos con el registro)
```

Cuando el arreglo se llena, se reserva uno del **doble** de capacidad y se copian los punteros. Esa inserción cuesta O(n), pero es rara: en n inserciones las copias suman 1 + 2 + 4 + … < 2n. Repartido entre todas, cada inserción cuesta **O(1) amortizado**. Si se creciera de a una posición, las copias sumarían 1 + 2 + … + n, que es Θ(n²).

### 4.3 Algoritmos

**Búsqueda binaria** (algoritmo existente). Invariante: si el id existe, está entre `izq` y `der`. Cada paso descarta la mitad, así que termina en O(log N).

```
buscar(A, id):
    izq ← 0; der ← tam − 1
    mientras izq ≤ der:
        mitad ← izq + ⌊(der − izq) / 2⌋
        si A[mitad].id = id: retornar A[mitad]
        si A[mitad].id < id: izq ← mitad + 1
        si no: der ← mitad − 1
    retornar nulo
```

**Heapsort** (algoritmo existente). Un max-heap es un árbol binario completo guardado en el arreglo: los hijos de la posición i están en 2i + 1 y 2i + 2, y todo padre es mayor o igual que sus hijos. Aquí "mayor" significa **que va más al final de la salida**, es decir `cmp(a, b) > 0`.

```
heapsort(A, n):
    para i = ⌊n/2⌋ − 1 hasta 0: hundir(i, n)       // construir el heap
    para fin = n − 1 hasta 1:
        intercambiar A[0] y A[fin]                 // el mayor queda en su lugar
        hundir(0, fin)

hundir(i, n):
    mientras i tenga algún hijo en [0, n):
        h ← el mayor de sus hijos
        si A[h] no es mayor que A[i]: parar
        intercambiar A[i] y A[h]; i ← h
```

**El heap de la lista global del ejemplo.** El arreglo llega ordenado por id (1, 2, …, 12). En la lista global va más al final quien tiene menor experticia y, si empatan, menor id. Por eso la raíz es el encuestado 1 (experticia 1). Tras construir el heap queda así, en formato id:experticia:

```
                         1:1
                 ┌────────┴────────┐
               11:1               7:2
             ┌───┴───┐          ┌──┴──┐
            8:4    10:2       12:6   3:9
           ┌─┴─┐   ┌─┴─┐      ┌┘
         4:10 9:7 2:7 5:7    6:8

posición:  0   1   2   3   4   5   6   7   8   9  10  11
id:        1  11   7   8  10  12   3   4   9   2   5   6
```

Las dos primeras extracciones:

| Extracción | Sale hacia el final | Heap restante | Parte ya ordenada |
|---|---|---|---|
| 1 | 1 | 11, 10, 7, 8, 2, 12, 3, 4, 9, 6, 5 | 1 |
| 2 | 11 | 7, 10, 12, 8, 2, 5, 3, 4, 9, 6 | 11, 1 |

Al terminar, el arreglo es 4, 3, 6, 9, 5, 2, 12, 8, 10, 7, 11, 1: la lista global correcta.

**Por qué construir el heap cuesta O(n).** Parecen n/2 llamadas de O(log n), pero casi todos los nodos están cerca del fondo y se hunden poco. Hay a lo sumo ⌈n/2^(h+1)⌉ nodos de altura h, y la suma de n·h/2^(h+1) sobre todas las alturas está acotada por n.

### 4.4 Análisis de complejidad

| Paso | Costo | Deducción |
|---|---|---|
| Cargar, ordenar por id y verificar unicidad | O(N log N) | un heapsort; los ids repetidos quedan vecinos y se detectan en O(N) |
| Asignar ids a preguntas | O(N log N) | N búsquedas binarias |
| Ordenar los encuestados de cada pregunta | O(N log Nmax) | Σ n_q log n_q ≤ log Nmax · Σ n_q |
| Ordenar las preguntas de cada tema | O(K·M log M) | K arreglos de M elementos |
| Ordenar los temas | O(K log K) | un arreglo de K elementos |
| Copiar y ordenar la lista global | O(N log N) | un arreglo de N elementos |
| Promedios y consultas | O(N + P) | recorridos lineales |
| **Total** | **O(N log N)** | |

El heapsort es Θ(n log n) en todos los casos cuando los elementos son distintos, y aquí siempre lo son porque el orden es total. No depende del orden de entrada. **Espacio:** O(N); el heapsort usa O(1) adicional.

## 5. Diferencias entre las soluciones

| | Solución 1 | Solución 2 |
|---|---|---|
| Contenedor | Lista enlazada, nodos dispersos en memoria | Arreglo contiguo con acceso por índice |
| Búsqueda de un encuestado | Lineal, O(N) | Binaria, O(log N) |
| Ordenamiento | Insertion sort reenlazando nodos | Heapsort en el mismo arreglo |
| Complejidad temporal | O(N²) | O(N log N) |

Las soluciones solo comparten el modelo de datos, los comparadores, el lector y el formato de las líneas; ninguno de ellos es un contenedor. El lector trabaja con *callbacks*: avisa de cada dato y cada solución lo guarda directamente en su estructura. Si devolviera un arreglo, la solución 1 estaría cargando en un arreglo, y el enunciado lo prohíbe.

## 6. Pruebas

### 6.1 Corrección

`make test` ejecuta todo lo siguiente sobre las dos soluciones:

| Prueba | Qué verifica |
|---|---|
| `00_enunciado` | El ejemplo del enunciado con las erratas corregidas |
| `01_empates_encuestados` | Desempate por experticia y por id dentro de una pregunta |
| `02_empates_preguntas` | Cinco preguntas con el mismo promedio de opinión |
| `03_empates_temas` | Cuatro temas con promedio 1/2 y la tolerancia de 10⁻⁹ |
| `04_ids_no_consecutivos` | Ids dispersos y desordenados |
| `05_extremos` | Valores 0 y 10, preguntas con n = Nmin y n = Nmax |
| `06_formato_windows` | Finales de línea de Windows y archivo sin salto de línea final |
| 20 archivos `err_*` | Cada validación: código de salida 2 y el mensaje correcto |
| Comparadores | Cada nivel de desempate por separado |
| Estructuras | Ordenamientos y búsquedas de la lista y del arreglo con n de 0 a 100 |
| Prueba cruzada | 200 instancias aleatorias: las dos soluciones y una implementación de referencia en Python deben producir la misma salida byte a byte |

Las salidas esperadas de los casos 01 a 05 se calcularon a partir de la especificación, antes de ejecutar el código; los cálculos están como comentarios en cada archivo. Las de los casos 10 a 13 las produjo la implementación de referencia en Python, que es independiente de las dos soluciones.

### 6.2 Instancias de prueba

Cuatro instancias de distintos tamaños y parámetros (`tests/casos/10_*` a `13_*`), con los tiempos medidos:

| Instancia | N | K | M | Nmin–Nmax | Semilla | Solución 1 (ms) | Solución 2 (ms) |
|---|---|---|---|---|---|---|---|
| `10_pequena` | 124 | 3 | 4 | 5–15 | 10 | 0,15 | 0,17 |
| `11_mediana` | 502 | 8 | 5 | 5–20 | 11 | 1,25 | 0,52 |
| `12_muchas_preguntas` | 2 217 | 4 | 100 | 1–10 | 12 | 23,53 | 2,01 |
| `13_preguntas_grandes` | 5 597 | 3 | 4 | 100–800 | 13 | 163,90 | 6,53 |

En la más pequeña las dos soluciones empatan. Para N ≈ 100, la diferencia entre N² y N log N es menor que los costos fijos.

Las instancias grandes no se incluyen por su tamaño. `tools/benchmark.py` las vuelve a generar, idénticas, con la semilla 42.

## 7. Análisis de resultados

**Máquina.** Intel Core i5-12450H (núcleo usado: L1 de 48 KB, L2 de 1,25 MB y L3 compartida de 12 MB), 7,5 GiB de RAM, Arch Linux y g++ 16.2.1 con `-O2`.

**Metodología.** Cada dato es la mediana de 5 repeticiones. Se mide la carga, el orden y las consultas, pero no la impresión. El proceso se fija a un núcleo y se calienta antes de cada medición, para que la frecuencia de la CPU no altere los tiempos cortos. Si una ejecución pasa de 30 s, se corta la serie de esa solución.

**Experimento principal (E1).** M = 10, Nmin = 5, Nmax = 50 y N creciente:

| N | Solución 1 (ms) | t/N² (ns) | Solución 2 (ms) | t/(N log₂ N) (ns) | Veces más rápida |
|---|---|---|---|---|---|
| 1 034 | 5,06 | 4,73 | 0,98 | 94,5 | 5,2 |
| 1 792 | 15,15 | 4,72 | 1,70 | 87,9 | 8,9 |
| 4 935 | 123,28 | 5,06 | 5,50 | 90,9 | 22,4 |
| 9 724 | 538,73 | 5,70 | 10,17 | 79,0 | 53,0 |
| 20 031 | 3 357,97 | 8,37 | 23,80 | 83,2 | 141,1 |
| 30 139 | 9 497,65 | 10,46 | 39,02 | 87,0 | 243,4 |
| 50 619 | > 30 000 | — | 68,85 | 87,0 | — |
| 101 971 | — | — | 162,90 | 96,0 | — |
| 202 665 | — | — | 477,42 | 133,6 | — |
| 503 121 | — | — | 1 753,31 | 184,0 | — |
| 998 851 | — | — | 3 986,53 | 200,3 | — |

![Tiempo contra N en escala lineal](../resultados/figuras/e1_tiempo_lineal.png)

![Tiempo contra N en escala log-log](../resultados/figuras/e1_tiempo_loglog.png)

![Razón entre el tiempo medido y el modelo teórico](../resultados/figuras/e1_razon_modelo.png)

### 7.1 Teórico vs. real, solución 1

En escala log-log, un tiempo proporcional a N² es una recta de pendiente 2. La pendiente medida es **2,23** en toda la serie y **2,08** si solo se toman los N menores que 10 000.

La razón t/N² lo muestra mejor: es casi constante (4,7 a 5,1 ns) hasta N ≈ 5 000 y luego sube hasta 10,5 ns en N ≈ 30 000. El número de operaciones sí es cuadrático: en la instancia de N = 20 031, el ordenamiento global hace 100,9 millones de comparaciones y la teoría predice N²/4 = 100,3 millones. Lo que cambia es **cuánto cuesta cada operación**, y la explicación más probable es la memoria caché. Cada encuestado ocupa unos 110 bytes entre su registro, su nombre y su nodo, así que con N ≈ 10 000 los datos llegan a cerca de 1,1 MB y empiezan a no caber en la caché L2 de 1,25 MB. Desde ahí, seguir un puntero cuesta más: cada comparación del ordenamiento global pasa de 5,7 ns con N ≈ 1 000 a 18,1 ns con N ≈ 20 000.

### 7.2 Teórico vs. real, solución 2

Como N log N crece un poco más que N, no se espera una pendiente de 1 exacto: el modelo N log₂ N, evaluado en los mismos puntos, da 1,10. La pendiente medida es **1,21** en toda la serie y **1,11** para N hasta ≈ 100 000.

La razón t/(N log₂ N) se mantiene entre 79 y 96 ns hasta N ≈ 100 000 y sube a 200 ns en N ≈ 1 millón. El patrón es el mismo, pero más tarde, y coincide con el siguiente nivel de caché: con 100 000 encuestados los datos rondan los 10 MB, cerca de los 12 MB de la L3. Desde ahí hay que ir a la memoria principal. El conteo de comparaciones lo respalda: el heapsort de la lista global hace entre 1,69 y 1,85 veces N log₂ N comparaciones en todo el rango, de mil a un millón de encuestados, pero cada una pasa de unos 12 ns a 36 ns. El heapsort sufre la falta de caché porque salta entre posiciones lejanas del arreglo (de i a 2i + 1) y porque cada comparación sigue un puntero.

En ambas soluciones, entonces, la complejidad teórica se confirma mientras los datos caben en caché, y el aumento posterior se debe a la constante, no al número de operaciones.

### 7.3 Comparación entre soluciones

Con N ≈ 100 no hay diferencia; con N ≈ 500 la solución 2 ya es 2,4 veces más rápida, y con N ≈ 1 000, 5,2 veces. En el mayor N común, **30 139, es 243 veces más rápida**: 39 ms contra 9,5 s. La ventaja crece con N, como debe ocurrir entre dos órdenes de complejidad distintos.

En N ≈ 50 000 la solución 1 superó el límite de 30 s. La solución 2 resolvió esa instancia en 69 ms y procesó casi un millón de encuestados en 4 s.

![Desglose del tiempo por fase](../resultados/figuras/e1_desglose.png)

En la solución 1 el tiempo se reparte entre la carga (las búsquedas lineales) y el orden (sobre todo la lista global): las dos partes son cuadráticas, así que mejorar solo una no cambiaría la complejidad. En la solución 2 domina la carga, que incluye leer el archivo, reservar memoria, ordenar por id y hacer las búsquedas binarias. Las consultas son despreciables en ambas, como corresponde a un recorrido lineal.

### 7.4 Efectos secundarios

**Orden de la entrada (E3).** Con N = 20 031 y los mismos datos, solo cambia el orden de las líneas del registro:

| Orden del registro | Sol. 1, fase de orden (ms) | Sol. 1, total (ms) | Sol. 2, total (ms) |
|---|---|---|---|
| Aleatorio | 1 872,4 | 3 389,4 | 22,9 |
| Ya ordenado (peor caso teórico) | 831,4 | 2 353,4 | 23,2 |
| Orden inverso (mejor caso) | 1,8 | 1 999,1 | 24,5 |

![Solución 1 según el orden de entrada](../resultados/figuras/e3_orden_entrada.png)

El mejor caso se cumple con claridad: si el registro viene en orden inverso, la fase de orden baja de 1,9 s a 1,8 ms. El tiempo total no baja tanto porque la carga sigue siendo cuadrática. La carga hace el mismo trabajo en los tres casos; sus diferencias (de 1,5 a 2,0 s) son variación entre corridas. La solución 2 casi no cambia, como se espera del heapsort.

El resultado inesperado es que el **peor caso teórico tarda menos que el aleatorio**. Para entenderlo conté las comparaciones del ordenamiento global (`make contar`):

| Orden | Comparaciones | Teoría | Tiempo (ms) | ns por comparación |
|---|---|---|---|---|
| Aleatorio | 100 885 700 | N²/4 = 100 310 240 | 1 824,1 | 18,1 |
| Ya ordenado (peor caso teórico) | 200 610 465 | N(N−1)/2 = 200 610 465 | 819,5 | 4,1 |
| Orden inverso (mejor caso) | 20 030 | N−1 = 20 030 | 0,2 | 8,6 |

La teoría acierta en las operaciones: el peor caso hace el doble de comparaciones que el aleatorio. Pero si el registro ya está ordenado, los nodos de la lista quedan en el mismo orden en que se reservaron en memoria. El recorrido es entonces secuencial y el procesador puede anticipar las lecturas. Con datos aleatorios, cada nodo siguiente está en cualquier parte y cada comparación cuesta unas 4 veces más. La notación asintótica cuenta operaciones; el reloj también mide dónde están los datos.

**Tamaño de las preguntas (E2) y número de preguntas por tema (E4).** Con N ≈ 20 000, para la solución 1:

| Nmax (M = 10) | N | t/N² (ns) | | M (Nmax = 50) | N | t/N² (ns) |
|---|---|---|---|---|---|---|
| 10 | 20 147 | 8,99 | | 2 | 19 988 | 8,38 |
| 100 | 19 678 | 9,30 | | 10 | 20 031 | 8,36 |
| 1 000 | 17 287 | 8,93 | | 100 | 19 208 | 8,30 |
| 5 000 | 19 251 | 8,53 | | 1 000 | 27 590 | 10,00 |

N no queda idéntico porque depende de tamaños aleatorios; por eso se compara t/N². Ni Nmax ni M producen una tendencia. El valor más alto, con M = 1 000, se explica por su N mayor: con 27 590 encuestados cae entre los 8,37 ns de N = 20 031 y los 10,46 ns de N = 30 139 de E1. Es lo esperado: las búsquedas de la carga y la lista global pesan mucho más que los ordenamientos dentro de preguntas y temas.

## 8. Conclusiones

1. Las mediciones confirman la teoría. La solución 1 crece como N² y la solución 2 como N log N, con pendientes de 2,08 y 1,11 mientras los datos caben en caché. Con 30 139 encuestados la diferencia es de 9,5 s contra 39 ms: la solución 2 es 243 veces más rápida.
2. La estructura de datos determina qué algoritmos son posibles. La búsqueda binaria y el heapsort necesitan acceso por índice; con una lista enlazada no queda otra opción que recorrer.
3. Para que una solución sea O(N log N), todas sus partes deben serlo. Cambiar solo el ordenamiento de la solución 1 la dejaría en O(N²) por las búsquedas lineales de la carga.
4. La complejidad asintótica no lo explica todo. El peor caso teórico del insertion sort tardó menos que el caso aleatorio, aunque hizo el doble de comparaciones, porque recorre la memoria de forma más ordenada y aprovecha mejor la caché.
5. Definir órdenes totales, con un desempate final en cada criterio, hizo que la salida fuera única. Eso permitió comparar las dos soluciones byte a byte y buscar errores con la prueba cruzada.
6. Lo más difícil fue resolver el mismo problema de dos maneras realmente distintas, sin reutilizar estructuras entre una y otra y sin apoyarme en librerías. Vengo de la programación competitiva, donde lo normal es incluir `<bits/stdc++.h>` y tener a mano `sort`, `vector` o `priority_queue`; aquí la lista enlazada, el arreglo dinámico, el heapsort y la búsqueda binaria están implementados desde cero, y tuve que entenderlos por dentro. Cuesta más trabajo, pero obliga a entender qué hace cada estructura y cuánto cuesta cada operación, que es justo lo que se analiza en el curso.
7. Las pruebas también hay que ponerlas a prueba. Al introducir errores a propósito en el código, dos de catorce pasaron sin ser detectados; uno era quitar el manejo de los finales de línea de Windows (`\r\n`). El lector ya los aceptaba, pero ninguna prueba lo verificaba, así que se agregó el caso `06_formato_windows`. La lección es que un programa que lee archivos no puede asumir las convenciones de un solo sistema operativo, y que una prueba solo sirve si falla cuando debe.
8. Como trabajo futuro, paralelizaría el procesamiento para aprovechar todos los núcleos del procesador. Los encuestados de cada pregunta y las preguntas de cada tema se pueden ordenar de forma independiente, y el ordenamiento global podría hacerse con un merge sort paralelo. Sin embargo, la paralelización divide el tiempo entre los núcleos, pero no cambia la complejidad: la solución 1 seguiría siendo O(N²). La mejora de fondo sigue siendo elegir bien la estructura y el algoritmo.

## Referencias

- Cormen, T. H., Leiserson, C. E., Rivest, R. L. y Stein, C. *Introduction to Algorithms*. MIT Press. Capítulos sobre insertion sort, heapsort y análisis amortizado.
- Material del curso Análisis y Diseño de Algoritmos I, Universidad del Valle.
