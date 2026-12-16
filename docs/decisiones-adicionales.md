# Decisiones adicionales

Ambigüedades que aparecieron al implementar y la opción (la más simple) que se tomó. Ninguna cambia lo que fija `02-especificacion.md`.

## Código

1. **Archivos extra en `src/comun/`.** `opciones.{h,cpp}` contiene la lectura de la línea de comandos y la línea `BENCH`, que son iguales en ambas soluciones; `modelo.cpp` crea y libera un `Encuestado`. Ninguno define contenedores.
2. **Uso incorrecto de la línea de comandos:** código de salida 1, igual que un archivo que no se puede abrir. El 2 queda reservado para entradas inválidas.
3. **`lista_buscar` recibe además la clave.** El diseño la escribe como `lista_buscar(lista, pred)`, pero en C el predicado no puede capturar el id buscado, así que se pasa aparte: `lista_buscar(lista, pred, clave)`.
4. **Los comparadores de preguntas y temas reciben `StatsPregunta*` y `StatsTema*`.** `PreguntaL`, `PreguntaA`, `TemaL` y `TemaA` tienen ese struct como **primer campo**, y el estándar garantiza que un puntero al struct también apunta a su primer campo. Así los comparadores no conocen las estructuras de cada solución.
5. **Los promedios de los temas se suman en el orden de entrada de las preguntas**, antes de ordenar, en las dos soluciones. La suma de `double` depende del orden, y sumar distinto podría cambiar el último decimal impreso.
6. **Nombres vacíos** de encuestado o de tema: se rechazan como error de formato. Se aceptan finales de línea de Windows (`\r\n`) y se ignoran los espacios al final de una línea.
7. **Dónde se valida cada cosa.** El lector valida formato, rangos y cantidades. Lo que exige buscar ids (repetidos, inexistentes, en dos preguntas, sin pregunta) lo valida cada solución con su estructura. La solución 2 detecta los ids repetidos al ordenar el registro, es decir, al llegar el primer `TEMA|`. Si un archivo tiene varios errores a la vez, las dos soluciones pueden reportar uno distinto, pero siempre con código 2.

## Limitación conocida

La comparación de temas con `EPS = 1e-9` (fijada en la especificación) trata como iguales dos promedios que difieran en menos de 1e-9. Con preguntas de muchísimos encuestados podrían existir promedios distintos tan cercanos; en ese caso se aplicaría el siguiente criterio de desempate. No ocurre en ninguna de las pruebas.

Otra limitación: la solución 2 reserva el registro con la capacidad N de la cabecera. Si un archivo inválido declara un N o un K descomunal (miles de millones), la reserva de memoria puede fallar y abortar el programa antes de llegar a la validación.

## Pruebas y herramientas

8. **Significado de `--orden-registro`.** `asc` es "ascendente según el comparador", es decir, el registro ya viene en el orden de la lista global (**peor** caso del insertion sort). `desc` es el orden inverso (**mejor** caso). No se refiere a la experticia.
9. **`tools/referencia.py`.** La prueba cruzada compara además contra una implementación independiente en Python, con fracciones exactas. Las dos soluciones comparten comparadores, lector y formato, así que un error ahí no se vería comparándolas solo entre ellas. También produce los `.out` de los casos `10` a `13`.
10. **`--max-valor` en el generador.** Limita la experticia y la opinión para provocar muchos empates en la prueba cruzada.
11. **Mensaje esperado en los `err_*.txt`.** Cada uno lleva una línea `# ESPERA: <texto>` y se verifica que stderr lo contenga. Así se comprueba que falla por la validación correcta y no por otra.

## Benchmarks

12. **E1 tiene un punto extra en N ≈ 30 000.** En N ≈ 50 000 la solución 1 supera el corte de 30 s y su serie termina. El punto extra da un N común mayor que 20 000.
13. **E2 y E4 usan N ≈ 20 000 en lugar de ≈ 50 000**, por la misma razón: con 50 000 no habría datos de la solución 1. N no queda exactamente fijo (depende de la suma de tamaños aleatorios), por eso se comparan con t/N².
14. **Condiciones de medición.** El proceso se fija a un núcleo (la CPU es híbrida, con núcleos rápidos y lentos) y se calienta 100 ms antes de cada ejecución. Sin eso, las ejecuciones de pocos milisegundos salían a más del doble porque la CPU arrancaba a baja frecuencia.
15. **Columna `orden` en los CSV**, además de las que pide `04` §3, para distinguir las variantes de E3.
16. **La mediana se calcula por columna.** Por eso `total_ms` puede no ser exactamente la suma de las medianas de las tres fases.
17. **`tools/contar_comparaciones.cpp`** (`make contar`) cuenta las comparaciones de cada ordenamiento. Se agregó para explicar con datos un resultado inesperado de E3: el peor caso teórico tarda menos que el aleatorio. Con más de 50 000 encuestados solo mide el heapsort.
18. **E4 se midió de nuevo.** La primera corrida dio un tiempo 20 % más alto con M = 2 que no se repitió en dos corridas posteriores; se reporta la última.

## Informe

19. **PDF sin pandoc.** Esta máquina no tiene `pandoc`, así que `tools/informe_pdf.py` genera el PDF con el paquete `markdown` de Python y Chrome. El comando equivalente de pandoc está en el `Readme.txt`.
