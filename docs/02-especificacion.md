# 02 — Especificación (fuente de verdad)

Este documento define el comportamiento exacto de **ambas** soluciones. Las dos deben producir una salida **idéntica byte a byte** para la misma entrada. Las decisiones que el enunciado no fija están marcadas con **[Decisión]** y hay que justificarlas en el informe.

## 1. Formato de entrada

Archivo de texto UTF-8. Las líneas vacías y las que empiezan con `#` se ignoran.

```
K M NMIN NMAX
N
<id>|<nombre>|<experticia>|<opinion>     ← N líneas, en cualquier orden
TEMA|<nombre del tema>                   ← K bloques; cada uno abre con esta línea...
<id> <id> ... <id>                       ← ...seguida de M líneas: una por pregunta, ids separados por espacios
```

- `N` es el total de encuestados.
- Los ids son enteros positivos y únicos, **no necesariamente consecutivos** ni ordenados.
- El nombre puede tener espacios y tildes, pero no `|`.
- Los temas se numeran 1..K y las preguntas 1..M dentro de su tema, según el orden en que aparecen en el archivo. La etiqueta de una pregunta es `t.p`, por ejemplo `2.1`.

Ejemplo: `tests/casos/00_enunciado.txt`.

## 2. Formato de salida (stdout)

```
[<prom_op_tema>] <nombre del tema>:
    [<prom_op_preg>] Pregunta <t.p>: (<id>, <id>, ...)
    ...
...
Lista de encuestados:
{<id>, <id>, ...}

Resultados:
Pregunta con mayor promedio de opiniones: [<prom_op>] Pregunta <t.p>
Pregunta con menor promedio de opiniones: [<prom_op>] Pregunta <t.p>
Pregunta con mayor promedio de experticia: [<prom_exp>] Pregunta <t.p>
Pregunta con menor promedio de experticia: [<prom_exp>] Pregunta <t.p>
Encuestado con mayor experticia: {id: <id>, Nombre: <nombre>, Experticia: <e>, Opinión: <o>}
Encuestado con menor experticia: {id: ..., ...}
Encuestado con menor opinión: {id: ..., ...}
Encuestado con mayor opinión: {id: ..., ...}
Promedio de experticia: <valor>
Promedio de opinión: <valor>
```

- Todos los números con decimales se imprimen con `printf("%.2f")`.
- Las preguntas van indentadas con **4 espacios**.
- Hay una línea en blanco antes de `Resultados:`.
- Las consultas se imprimen en el mismo orden en que las lista el enunciado.
- La salida termina con un salto de línea.

## 3. Definiciones de promedios

Para una pregunta *q* con *n_q* encuestados:
- `prom_op(q) = Σ opiniones / n_q`
- `prom_exp(q) = Σ experticias / n_q`

Para un tema *t* con preguntas *q_1..q_M*:
- `prom_op(t) = (Σ_j prom_op(q_j)) / M` (promedio de promedios, como dice el enunciado)
- `prom_exp(t) = (Σ_j prom_exp(q_j)) / M`
- `n(t) = Σ_j n_{q_j}`

Promedios globales: suma sobre **todos** los encuestados dividida entre N. No es un promedio de promedios.

## 4. Criterios de orden

Cada criterio define un **orden total**: nunca hay dos elementos "iguales". Por eso la estabilidad del algoritmo de ordenamiento es irrelevante.

### 4.1 Encuestados dentro de una pregunta
1. opinión, descendente
2. experticia, descendente
3. **[Decisión]** id, ascendente (el enunciado no define este caso)

### 4.2 Preguntas dentro de un tema
1. `prom_op`, descendente
2. `prom_exp`, descendente
3. `n_q`, descendente
4. **[Decisión]** etiqueta `t.p`, ascendente

Los promedios de preguntas **se comparan sin punto flotante**, multiplicando en cruz con `long long`:
`a/na > b/nb ⇔ a·nb > b·na` (con na, nb > 0).

### 4.3 Temas
1. `prom_op(t)`, descendente
2. `prom_exp(t)`, descendente
3. `n(t)`, descendente
4. **[Decisión]** índice del tema, ascendente

Los promedios de temas son promedios de fracciones con distintos denominadores. Se comparan como `double` con tolerancia `EPS = 1e-9`: dos valores son iguales si `|a − b| < EPS`.

### 4.4 Lista global de encuestados
1. experticia, descendente
2. id, descendente (lo define el enunciado)

## 5. Consultas

| Consulta | Definición |
|---|---|
| Pregunta con mayor / menor promedio de opiniones | La primera / la última entre **todas** las preguntas según el orden 4.2 |
| Pregunta con mayor / menor promedio de experticia | La primera / la última según el orden **5.1** |
| Encuestado con mayor / menor experticia | El primero / el último de la lista global (orden 4.4) |
| Encuestado con mayor / menor opinión | El primero / el último entre todos según el orden 4.1 |
| Promedios globales | §3 |

**5.1 [Decisión]** Orden de preguntas por experticia: `prom_exp` desc; luego `prom_op` desc; luego `n_q` desc; luego etiqueta asc.

Las consultas sobre "el primero / el último" se resuelven con **un recorrido lineal** que conserva el mejor y el peor según el comparador. No hace falta ordenar otra vez.

## 6. Validaciones

Si la entrada viola alguna de estas condiciones, el programa imprime un mensaje claro en **stderr** y termina con **código de salida 2**:

- K, M, NMIN, NMAX ≥ 1 y NMIN < NMAX
- experticia y opinión en [0, 10]
- ids únicos en el bloque de encuestados
- cada id de una pregunta existe en el bloque de encuestados
- ningún id aparece en dos preguntas
- todo encuestado aparece en exactamente una pregunta
- cada pregunta tiene entre NMIN y NMAX ids
- hay exactamente K temas y M preguntas por tema

Si el archivo no se puede abrir, el código de salida es 1.

## 7. Interfaz de línea de comandos

```
./bin/solX <archivo_entrada> [--bench] [--quiet]
```

- `--bench`: al terminar, imprime en **stderr** una sola línea:
  `BENCH sol=<1|2> N=<N> K=<K> M=<M> carga_ms=<f> orden_ms=<f> consultas_ms=<f> total_ms=<f>`
  - `carga`: leer el archivo y construir las estructuras, incluida la asignación de encuestados a preguntas.
  - `orden`: los cuatro ordenamientos de §4 y el cálculo de promedios.
  - `consultas`: §5.
  - `total`: la suma de las tres. **No incluye la impresión de la salida.**
- `--quiet`: no imprime la salida del problema en stdout. Se usa junto con `--bench` para medir instancias grandes.

## 8. Caso de referencia

`tests/casos/00_enunciado.txt` → `tests/esperados/00_enunciado.out`. Es la salida del enunciado, con las erratas de `01-enunciado.md` corregidas.
