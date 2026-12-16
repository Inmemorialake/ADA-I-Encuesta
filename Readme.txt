MINI PROYECTO - PROCESAMIENTO DE UNA ENCUESTA
Análisis y Diseño de Algoritmos I - Universidad del Valle - 2026-2

Autor:   Andrés Gerardo González Rosero
Código:  202416541

ENLACE DEL VIDEO: ________


1. QUÉ ES
---------
Dos soluciones al mismo problema, con estructuras de datos distintas y la misma
salida, escritas en C++17 al estilo de C, sin contenedores ni ordenamientos de
librería:

  Solución 1 (sol1): listas simplemente enlazadas, búsqueda lineal e insertion
                     sort. Complejidad O(N^2).
  Solución 2 (sol2): arreglos dinámicos de punteros, búsqueda binaria y
                     heapsort. Complejidad O(N log N).


2. REQUISITOS
-------------
  - Linux (o WSL en Windows), g++ con soporte de C++17, make y bash.
  - Python 3, solo para la prueba cruzada y las herramientas.
  - El paquete matplotlib de Python, solo para volver a hacer las gráficas.


3. COMPILAR Y EJECUTAR
----------------------
Desde la carpeta principal del proyecto:

  make                                        compila bin/sol1 y bin/sol2
  ./bin/sol1 tests/casos/00_enunciado.txt     ejemplo del enunciado, solución 1
  ./bin/sol2 tests/casos/00_enunciado.txt     el mismo ejemplo, solución 2

Uso general:

  ./bin/sol1 <archivo_entrada> [--bench] [--quiet]
  ./bin/sol2 <archivo_entrada> [--bench] [--quiet]

  --bench   muestra los tiempos de carga, orden y consultas (en stderr)
  --quiet   no imprime la salida del problema

Códigos de salida: 0 correcto; 1 no se pudo abrir el archivo o uso incorrecto;
2 entrada inválida (el motivo se muestra en pantalla).

Sin make, se puede compilar directamente:

  mkdir -p bin
  g++ -std=c++17 -O2 -Isrc -o bin/sol1 src/comun/*.cpp src/sol1_listas/*.cpp
  g++ -std=c++17 -O2 -Isrc -o bin/sol2 src/comun/*.cpp src/sol2_arreglos/*.cpp


4. FORMATO DE ENTRADA
---------------------
Las líneas vacías y las que empiezan con # se ignoran.

  K M NMIN NMAX
  N
  <id>|<nombre>|<experticia>|<opinion>      N líneas, en cualquier orden
  TEMA|<nombre del tema>                    K bloques; cada uno con esta línea
  <id> <id> ... <id>                        y M líneas de ids, una por pregunta


5. PROBAR
---------
  make test     todas las pruebas (unos 25 segundos)
  make lint     verifica que no se usen librerías prohibidas
  make clean    borra lo compilado


6. MEDIR TIEMPOS
----------------
  python3 tools/benchmark.py       repite todos los experimentos (unos 8 minutos)
  python3 tools/benchmark.py e1    solo uno: casos, comparaciones, e1, e2, e3 o e4
  python3 tools/graficar.py        vuelve a hacer las gráficas con esos datos

Para generar una instancia propia:

  python3 tools/generar.py --K 20 --M 10 --nmin 5 --nmax 50 --semilla 42 > x.txt


7. GENERAR EL PDF DEL INFORME
-----------------------------
  python3 tools/informe_pdf.py     requiere el paquete markdown de Python y Chrome

Con pandoc, desde la carpeta informe/:

  pandoc informe.md -o informe.pdf --pdf-engine=xelatex -V lang=es -V geometry:margin=2.5cm


8. ARCHIVOS ENTREGADOS
----------------------
Readme.txt                   este archivo
README.md                    presentación del repositorio
CLAUDE.md                    reglas dadas al asistente de IA (ver "Uso de IA" en el informe)
Makefile                     compilación y pruebas
.gitignore                   archivos que no se versionan

informe/
  informe.pdf                informe del proyecto
  informe.md                 fuente del informe

src/comun/                   lo que comparten las soluciones (sin contenedores)
  modelo.h, modelo.cpp       encuestado, promedios de preguntas y temas
  comparadores.h, .cpp       criterios de orden y desempates
  lector.h, lector.cpp       lectura y validación del archivo, por callbacks
  salida.h, salida.cpp       formato de cada línea de la salida
  opciones.h, opciones.cpp   opciones de la línea de comandos
  tiempo.h                   temporizador

src/sol1_listas/             SOLUCIÓN 1
  lista.h, lista.cpp         lista enlazada, búsqueda lineal, insertion sort
  encuesta.h, encuesta.cpp   carga, promedios, ordenamientos, consultas, impresión
  main.cpp                   programa principal

src/sol2_arreglos/           SOLUCIÓN 2
  arreglo.h, arreglo.cpp     arreglo dinámico, búsqueda binaria, heapsort
  encuesta.h, encuesta.cpp   carga, promedios, ordenamientos, consultas, impresión
  main.cpp                   programa principal

tests/
  run_tests.sh               ejecuta los casos de prueba
  casos/00_enunciado.txt     ejemplo del enunciado
  casos/01_* a 05_*          casos con el cálculo explicado en comentarios
  casos/10_* a 13_*          cuatro instancias de distintos tamaños y parámetros
  casos/err_*                entradas inválidas, una por validación
  esperados/*.out            salida esperada de cada caso
  unit/test_comparadores.cpp prueba de los comparadores

tools/
  generar.py                 generador de instancias aleatorias
  comparar.sh                prueba cruzada con 200 instancias
  referencia.py              implementación de referencia, solo para las pruebas
  lint.sh                    verificación de las reglas del proyecto
  benchmark.py               mide los tiempos
  contar_comparaciones.cpp   cuenta las comparaciones de cada ordenamiento
  graficar.py                hace las gráficas
  informe_pdf.py             genera el PDF del informe
  empaquetar.sh              genera el archivo de entrega

resultados/
  casos.csv, e1.csv, e2.csv, e3.csv, e4.csv, comparaciones.csv   mediciones
  resumen.txt                pendientes y razones calculadas
  maquina.txt                equipo en el que se midió
  figuras/*.png              gráficas del informe

docs/
  Enunciado_miniproyecto.pdf    enunciado original
  01-enunciado.md               resumen del enunciado y erratas
  02-especificacion.md          comportamiento exacto de las soluciones
  03-diseno.md                  diseño y análisis de complejidad
  04-pruebas-y-benchmarks.md    plan de pruebas y mediciones
  05-informe-esqueleto.md       estructura del informe
  06-guion-video.md             guion del video
  decisiones-adicionales.md     decisiones tomadas durante la implementación
