# 04 — Pruebas y benchmarks

Los cambios hechos durante la implementación están en `decisiones-adicionales.md`.

## 1. Pruebas de corrección

| Caso | Propósito |
|---|---|
| `00_enunciado` | El ejemplo del enunciado, con las erratas corregidas |
| `01_empates_encuestados` | Opiniones y experticias iguales dentro de una pregunta (activa el desempate por id) |
| `02_empates_preguntas` | Preguntas con igual `prom_op` e igual `prom_exp` (activa el desempate por n y luego por etiqueta) |
| `03_empates_temas` | Temas con igual promedio de promedios (prueba la comparación con EPS) |
| `04_ids_no_consecutivos` | Ids dispersos y desordenados, por ejemplo 9001, 17, 450 |
| `05_extremos` | Todo en 0, todo en 10, n_q = Nmin y n_q = Nmax |
| `06_formato_windows` | Finales de línea de Windows y sin salto de línea al final |
| `err_*.txt` | Un archivo por cada validación de 02 §6; se espera código de salida 2 |

Las salidas esperadas de los casos 01 a 05 se calculan a partir de la especificación, antes de correr el código.

**Prueba cruzada:** `tools/comparar.sh` genera unas 200 instancias aleatorias pequeñas con semillas distintas y verifica que `sol1` y `sol2` produzcan exactamente la misma salida. También las compara con `tools/referencia.py`, una implementación aparte, para detectar errores en el código que las dos comparten.

**Pruebas unitarias** (`tests/unit/`): los comparadores, nivel por nivel, y las operaciones de la lista y del arreglo con n de 0 a 100.

`make test` corre todo lo anterior.

## 2. Generador (`tools/generar.py`)

```
python3 tools/generar.py --K 20 --M 10 --nmin 5 --nmax 50 --semilla 42 \
        [--orden-registro aleatorio|asc|desc] > tests/generados/x.txt
```

- Los ids se toman de una permutación aleatoria de [1, N] y se reparten entre las preguntas.
- Cada n_q es uniforme en [Nmin, Nmax].
- Los nombres son combinaciones de listas de nombres y apellidos.
- `--orden-registro`: `asc` o `desc` emiten el registro ya ordenado según el orden global o al revés. Sirven para mostrar el mejor y el peor caso del insertion sort.
- `--n-objetivo X`: elige K de modo que N ≈ X, manteniendo M, Nmin y Nmax.

## 3. Metodología de medición

- Compilar con `-O2`. Usar la misma máquina para todo y anotar CPU, RAM, sistema operativo y versión de `g++`.
- Ejecutar `--bench --quiet`. Se toman **5 repeticiones por instancia** y se reporta la **mediana**.
- `tools/benchmark.py` escribe `resultados/<experimento>.csv` con las columnas `sol, N, K, M, nmin, nmax, semilla, carga_ms, orden_ms, consultas_ms, total_ms`.
- Si la solución 1 tarda más de 30 s en un tamaño, se corta su serie ahí. Eso también es un resultado: se reporta como tal.

## 4. Experimentos

| # | Qué varía | Configuración | Qué debe mostrar |
|---|---|---|---|
| E1 | N | M = 10, Nmin = 5, Nmax = 50; N ≈ 1k, 2k, 5k, 10k, 20k, 50k (ambas soluciones) y 100k, 200k, 500k, 1M (solo la solución 2) | Curvas N² vs. N log N |
| E2 (opcional) | Nmax (tamaño de pregunta) con N fijo ≈ 50k | Nmax ∈ {10, 100, 1000, 5000} | En la solución 1 crece el término Σ n_q², aunque domina la lista global |
| E3 | Orden del registro con N fijo ≈ 20k | aleatorio / asc / desc | Mejor y peor caso del insertion sort; el heapsort no cambia |
| E4 (opcional) | M con N fijo | M ∈ {2, 10, 100, 1000} | Efecto del ordenamiento de preguntas (debería ser despreciable) |

Las ≥ 4 instancias de distintos tamaños que exige el enunciado quedan cubiertas por E1. Se dejan 4 instancias representativas en `tests/casos/10_*.txt` a `13_*.txt`, y se generan las grandes con la semilla documentada para no subir archivos pesados.

## 5. Gráficas (`tools/graficar.py`)

1. **Tiempo vs. N**, ambas soluciones en la misma figura y en escala lineal (E1).
2. **La misma gráfica en log-log**, con una recta ajustada para cada solución. Se espera una pendiente ≈ 2 para la solución 1 y ≈ 1 (algo más) para la solución 2.
3. **Razón tiempo / modelo teórico vs. N**: t/N² para la solución 1 y t/(N log₂ N) para la solución 2. Si la razón se estabiliza en una constante, la complejidad teórica se confirma.
4. **Desglose carga / orden / consultas**, como barras apiladas para un N fijo.
5. **E3**: barras de tiempo de la solución 1 según el orden de entrada.

Las imágenes se guardan en `resultados/figuras/*.png` con títulos y ejes en español, indicando las unidades (ms).
