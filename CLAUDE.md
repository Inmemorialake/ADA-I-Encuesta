# CLAUDE.md — Reglas para Claude Code

Proyecto: Mini Proyecto de ADA I (Univalle). El autor es Gerardo y trabaja solo. **La entrega es el jueves 17 de diciembre de 2026 a las 23:59** y el tiempo es corto, así que vas a construir **todo el proyecto en una sola corrida**. Él tiene que defender cada línea en un video de sustentación, así que tu trabajo es implementar **y** dejarlo en condiciones de explicarlo.

## Lee primero

1. `docs/01-enunciado.md` — qué se pide.
2. `docs/02-especificacion.md` — **la fuente de verdad**. Si el código y este documento discrepan, el código está mal.
3. `docs/03-diseno.md` — estructuras, algoritmos y complejidades. Implementa exactamente ese diseño.
4. `docs/04-pruebas-y-benchmarks.md` — pruebas, generador, experimentos y gráficas.
5. `docs/05-informe-esqueleto.md` y `docs/06-guion-video.md` — estructura del informe y del video.

## Reglas duras (no negociables)

- **Lenguaje:** C++17 al estilo de C. Usa `struct`, punteros, `malloc`/`free` o `new`/`delete`, `char*` y `printf`/`fopen`.
- **Headers permitidos:** `<cstdio>`, `<cstdlib>`, `<cstring>`, `<cstdint>`, `<cmath>`, `<chrono>` (este último solo en `src/comun/tiempo.h`).
- **Prohibido:** `<algorithm>`, `<vector>`, `<list>`, `<deque>`, `<queue>`, `<stack>`, `<map>`, `<set>`, `<unordered_*>`, `<string>`, `<iostream>`, `<functional>`, `qsort`, `bsearch` y cualquier función de ordenamiento o búsqueda de librería. `make lint` debe fallar si aparece alguno de ellos.
- **Separación de estructuras:** `src/sol1_listas/` no puede incluir nada de `src/sol2_arreglos/`, y viceversa. `src/comun/` no define contenedores.
- **Cada solución carga, ordena y muestra con su propia estructura.** Nada de copiar los datos a un arreglo para ordenarlos en la solución 1.
- **Salidas idénticas:** `sol1` y `sol2` deben producir la misma salida byte a byte.
- **Nunca edites `tests/esperados/00_enunciado.out` para que un test pase.** Esa salida se verificó a mano. Si crees que está mal, detente y explica por qué.
- **No cambies las decisiones de `docs/02-especificacion.md`.** Ante una ambigüedad real, toma la opción más simple, anótala en `docs/decisiones-adicionales.md` y sigue: no te detengas a preguntar.
- Las herramientas (`tools/*.py`) pueden usar Python 3 y `matplotlib` libremente. La restricción de "sin librerías" aplica solo a las soluciones en `src/`.

## Estilo de código

- Los identificadores del dominio van en español (`encuestado`, `pregunta`, `tema`, `prom_op`). Los términos técnicos pueden ir en inglés (`heap`, `sift`, `swap`).
- Comentarios en español que expliquen el **porqué**, no el qué.
- Cada función que implemente un algoritmo lleva un comentario de cabecera con:
  - qué hace;
  - **complejidad temporal** (mejor, promedio y peor caso cuando difieran) y **espacial**;
  - la invariante principal, si la tiene (por ejemplo, la propiedad del heap o "la lista `ordenada` siempre está ordenada").
- Funciones cortas y nombres claros. Nada de trucos que no se puedan explicar en voz alta en 30 segundos.
- Compilar con `-std=c++17 -O2 -Wall -Wextra -pedantic` sin warnings.

## Orden de construcción

Trabaja en este orden. Haz un commit al cerrar cada punto y **no avances si `make && make lint && make test` falla**. Si el tiempo no alcanza, lo prioritario son los puntos 1 a 6: sin código correcto no hay nada que medir.

1. **Esqueleto:** `Makefile` (targets `all`, `sol1`, `sol2`, `test`, `lint`, `clean`; binarios en `bin/`), `tests/run_tests.sh` (compara cada `tests/casos/*.txt` contra su `.out` con `diff` para ambas soluciones; para los `err_*.txt` verifica el código de salida 2).
2. **`src/comun/`** según `03-diseno.md` §1–§2, más `tests/unit/test_comparadores.cpp` integrado en `make test`.
3. **Casos de prueba** `01` a `05` y `err_*` de `04-pruebas-y-benchmarks.md` §1. Calcula cada `.out` **a mano a partir de la especificación, antes de correr el código**, y deja el cálculo como comentarios `#` dentro del `.txt` de entrada.
4. **Solución 1** (`src/sol1_listas/`) según `03-diseno.md` §3.
5. **Solución 2** (`src/sol2_arreglos/`) según `03-diseno.md` §4.
6. **`tools/generar.py`** y **`tools/comparar.sh`** (prueba cruzada con 200 semillas, integrada en `make test`).
7. **Benchmarks:** `tools/benchmark.py` y `tools/graficar.py` según `04` §3–§5. Por tiempo: **E1 y E3 son obligatorios**; E2 y E4 solo si sobra tiempo. Usa un corte de 30 s por ejecución de la solución 1. Guarda `resultados/maquina.txt` con CPU, RAM, sistema operativo y versión de g++. Deja 4 instancias representativas en `tests/casos/10_*.txt` a `13_*.txt` (las ≥ 4 pruebas que pide el enunciado).
8. **Informe:** `informe/informe.md` siguiendo `docs/05-informe-esqueleto.md`, con las figuras reales de `resultados/figuras/` y los números reales de los CSV. Incluye pseudocódigo, la traza del insertion sort con la Pregunta 1.2 y el dibujo (ASCII o tabla) del heap de la lista global del caso 00. En **Conclusiones** escribe un borrador marcado con `> BORRADOR — revisar y reescribir con palabras propias`. En **Uso de IA** deja el texto del esqueleto marcado igual, para que Gerardo lo ajuste. Si `pandoc` está disponible, genera `informe/informe.pdf`; si no, deja el comando exacto en el Readme.
9. **`docs/guia-sustentacion.md`:** guía de estudio para el video. Debe tener la traza paso a paso del insertion sort sobre la Pregunta 1.2, el heap de la lista global del caso 00 (construido y tras las dos primeras extracciones), el porqué de cada complejidad en una o dos frases, el porqué de la multiplicación en cruz y del EPS, y **15 preguntas probables del profesor con su respuesta corta**.
10. **Entrega:** `Readme.txt` (texto plano, en español, sin Markdown: describe cada archivo y carpeta entregada, requisitos, cómo compilar, ejecutar, probar y medir, y un espacio `ENLACE DEL VIDEO: ________`) y `tools/empaquetar.sh`, que genere `GonzalezRosero.zip` según `01-enunciado.md`, excluyendo `bin/`, `tests/generados/` y `docs/guia-sustentacion.md`. Verifica que el zip descomprimido en una carpeta limpia compile y pase `make test`.

## Al terminar

Entrega un resumen de ≤ 15 líneas con:
- qué quedó hecho y qué no;
- los resultados clave de los benchmarks (pendientes log-log y cuántas veces más rápida es la solución 2 en el mayor N común);
- lo que Gerardo debe revisar sí o sí antes de entregar (conclusiones, Uso de IA, enlace del video).

## Git

- Commits pequeños, uno por punto del orden de construcción, con mensajes en español según Conventional Commits (`feat:`, `fix:`, `test:`, `docs:`, `refactor:`, `chore:`).
- **Nunca agregues líneas `Co-Authored-By` ni "Generated with Claude Code"** en commits ni en PR.
- El uso de IA se declara **solo** en una sección `## Uso de IA` de la descripción del PR.
- No hagas `push` ni abras un PR sin que yo lo pida.
