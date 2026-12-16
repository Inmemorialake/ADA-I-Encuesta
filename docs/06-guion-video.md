# 07 — Guion del video (≤ 15 min)

Objetivo: **12–13 minutos**, para tener margen. El video es individual, así que lo presentas tú solo. Puedes grabar pantalla con cámara en una esquina (OBS sirve).

| # | Tiempo | Bloque | Contenido | Qué se muestra |
|---|---|---|---|---|
| 1 | 0:00–0:45 | Presentación | Nombre, curso, problema en una frase, lenguaje (C++ al estilo de C) | Diapositiva de título |
| 2 | 0:45–2:00 | El problema | Los 4 órdenes, las consultas y las erratas encontradas en el ejemplo | Diapositiva con el caso 00 |
| 3 | 2:00–4:00 | Solución 1 | Lista enlazada, búsqueda lineal e insertion sort; **traza de la Pregunta 1.2** | Diagrama de nodos y traza paso a paso |
| 4 | 4:00–5:00 | Complejidad sol. 1 | De dónde sale O(N²): búsqueda, lista global; mejor y peor caso | Tabla de complejidad |
| 5 | 5:00–7:00 | Solución 2 | Arreglo dinámico, heapsort (construir heap + `hundir`) y búsqueda binaria | Dibujo del heap del caso 00 |
| 6 | 7:00–8:00 | Complejidad sol. 2 | De dónde sale O(N log N); por qué duplicar la capacidad es O(1) amortizado | Tabla de complejidad |
| 7 | 8:00–10:00 | Implementación | Recorrido por el código de **una** solución (sugerencia: la 2): `arreglo_heapsort`, `hundir`, comparadores, `main` | Editor de código |
| 8 | 10:00–11:00 | Demostración | `make`, `./bin/sol2 tests/casos/00_enunciado.txt`, `make test` | Terminal |
| 9 | 11:00–12:30 | Resultados | Gráficas de t vs. N y log-log, razones t/modelo y cuántas veces más rápida es la sol. 2 | Figuras |
| 10 | 12:30–13:00 | Cierre | Conclusión principal y qué aprendiste | Diapositiva final |

## Consejos

- Practica las trazas (bloques 3 y 5) hasta poder hacerlas **sin leer**. Es donde más se nota si entiendes.
- En el bloque 7, explica el *porqué* de cada decisión, no lo que hace cada línea.
- Ten la terminal lista con una fuente grande antes de grabar.
- Si te pasas de 15 min, recorta primero el bloque 2 y luego el 7.
