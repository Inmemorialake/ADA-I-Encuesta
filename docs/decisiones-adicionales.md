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
