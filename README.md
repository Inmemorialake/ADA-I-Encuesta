# ADA I — Mini Proyecto: Procesamiento de una encuesta

Mini Proyecto del curso **Análisis y Diseño de Algoritmos I** (Universidad del Valle, 2026-2).
Autor: Andrés Gerardo González Rosero (202416541).
Entrega: **17 de diciembre de 2026, 23:59** por el campus virtual.

Dos soluciones al mismo problema, cada una con estructuras de datos distintas. Están implementadas en **C++17 escrito al estilo de C**: sin STL y sin funciones de ordenamiento de librería. Todos los algoritmos están escritos a mano.

| | Estructuras | Algoritmos principales | Complejidad temporal |
|---|---|---|---|
| Solución 1 | Listas simplemente enlazadas | Insertion sort sobre lista, búsqueda lineal | O(N²) |
| Solución 2 | Arreglos dinámicos de punteros | Heapsort, búsqueda binaria | O(N log N) |

N = número total de encuestados.

## Estructura del repositorio

```
.
├── CLAUDE.md                  # Reglas para Claude Code (leer antes de tocar código)
├── README.md
├── Makefile
├── Readme.txt                 # Readme de la entrega
├── docs/
│   ├── Enunciado_miniproyecto.pdf
│   ├── 01-enunciado.md        # Resumen del enunciado, erratas y entregables
│   ├── 02-especificacion.md   # FUENTE DE VERDAD: entrada, salida, órdenes, desempates
│   ├── 03-diseno.md           # Diseño de ambas soluciones y análisis de complejidad
│   ├── 04-pruebas-y-benchmarks.md
│   ├── 05-informe-esqueleto.md
│   ├── 06-guion-video.md
│   ├── decisiones-adicionales.md
│   └── guia-sustentacion.md   # Trazas y preguntas para preparar el video
├── src/
│   ├── comun/                 # Modelo, comparadores, lector, formateo, temporizador
│   ├── sol1_listas/           # Solución 1
│   └── sol2_arreglos/         # Solución 2
├── tests/
│   ├── casos/                 # Entradas (.txt)
│   ├── esperados/             # Salidas esperadas (.out)
│   └── run_tests.sh
├── tools/
│   ├── generar.py             # Generador de instancias
│   ├── benchmark.py           # Mide tiempos y escribe resultados/*.csv
│   ├── graficar.py            # Gráficas para el informe
│   ├── comparar.sh            # Prueba cruzada sol1 vs. sol2
│   ├── referencia.py          # Implementación de referencia para las pruebas
│   ├── lint.sh                # Verifica las reglas del proyecto
│   ├── contar_comparaciones.cpp # Cuenta comparaciones (make contar)
│   ├── informe_pdf.py         # Genera informe/informe.pdf
│   └── empaquetar.sh          # Arma y verifica el .zip de entrega
├── resultados/                # CSV y gráficas de los benchmarks
└── informe/                   # Fuente del informe y PDF final
```

El código, las herramientas, los resultados y el informe los genera Claude Code siguiendo `CLAUDE.md`.

## Compilar y ejecutar

Requisitos: `g++` con soporte de C++17, `make` y Python 3 con `matplotlib` (solo para las herramientas).

```bash
make                                   # compila bin/sol1 y bin/sol2
./bin/sol1 tests/casos/00_enunciado.txt
./bin/sol2 tests/casos/00_enunciado.txt
make test                              # compara ambas soluciones contra tests/esperados
make lint                              # verifica que no se usen headers prohibidos
```

Opciones de ejecución (ver `docs/02-especificacion.md` §7):

```bash
./bin/sol2 entrada.txt --bench         # imprime tiempos en stderr
./bin/sol2 entrada.txt --bench --quiet # solo tiempos, sin la salida del problema
```
