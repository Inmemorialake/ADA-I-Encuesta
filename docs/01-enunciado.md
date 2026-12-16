# 01 — Resumen del enunciado

El enunciado original está en `Enunciado_miniproyecto.pdf`. Este archivo lo resume y anota lo que hay que tener presente.

## El problema

Una encuesta tiene **K temas**. Cada tema tiene un nombre y **M preguntas**. Cada pregunta la responden entre **Nmin y Nmax encuestados**, con K, M, Nmin y Nmax enteros positivos y Nmin < Nmax.

Cada encuestado tiene:
- un identificador numérico,
- un nombre,
- una experticia entera en [0, 10],
- una opinión entera en [0, 10], donde 0 es totalmente desfavorable y 10 totalmente favorable.

**Cada persona responde exactamente una pregunta.**

## Qué hay que producir

1. **Encuestados de cada pregunta:** por opinión descendente; si empatan, por experticia descendente.
2. **Preguntas de cada tema:** por promedio de opinión descendente; si empatan, por promedio de experticia descendente; si siguen empatadas, por número de encuestados descendente.
3. **Temas:** por el promedio de los promedios de opinión de sus preguntas, descendente; si empatan, por el promedio de los promedios de experticia, descendente; si siguen empatados, por número de encuestados descendente.
4. **Lista global de encuestados:** por experticia descendente; si empatan, por id descendente.
5. **Consultas:**
   - pregunta con mayor y con menor promedio de opiniones;
   - pregunta con mayor y con menor promedio de experticia;
   - encuestado con mayor y con menor experticia;
   - encuestado con menor y con mayor opinión;
   - promedio global de experticia y promedio global de opinión.

Los detalles exactos de formato y desempate están en `02-especificacion.md`.

## Restricciones de implementación

- **Dos soluciones con estructuras de datos distintas.** Una estructura usada en la solución 1 no se puede reutilizar en la solución 2.
- **Cargar, ordenar y mostrar con la misma estructura.** Por ejemplo, no vale ordenar en un arreglo y luego pasar los datos a una cola. Solo si la estructura no admite ordenamiento se permite una estructura auxiliar, implementada por uno mismo.
- **Sin métodos predefinidos.** Nada de `sort` ni de algoritmos de librería: todo se escribe a mano.
- **Lenguaje:** Java, C++ o Python. Usamos C++17 al estilo de C (ver `CLAUDE.md`).

## Entregables

| Entregable | Detalle |
|---|---|
| Código fuente | Ambas soluciones, con instrucciones para ejecutarlas |
| Pruebas | Mínimo 4 instancias con distintos tamaños y parámetros |
| Informe (PDF) | Idea de cada solución, estructuras y algoritmos (descripción algorítmica), complejidad teórica, análisis de resultados con gráficas de tamaño vs. tiempo, comparación teórico vs. real, comparación entre soluciones y conclusiones |
| Readme.txt | Describe todos los archivos entregados y cómo ejecutar |
| Video | Máximo 15 minutos: idea de las alternativas, estructuras, algoritmos más relevantes y su complejidad, lenguaje, descripción de una implementación y demostración de uso |
| Empaquetado | Un solo archivo comprimido nombrado con los apellidos (p. ej., `GonzalezRosero.zip`), subido por un integrante |

Si no se entrega el video, baja la nota y hay que hacer sustentación con el profesor.

## Erratas del ejemplo del enunciado

Las verificamos recalculando el ejemplo a mano.

1. **Tema 2, etiquetas intercambiadas.** El conjunto {11, 8, 7} es la Pregunta 2.1, con promedio 7.00 y orden (8, 7, 11). El conjunto {3, 4, 5} es la Pregunta 2.2, con promedio 0.33 y orden (4, 3, 5). El enunciado imprime esas etiquetas al revés.
2. **Lista global incompleta.** Falta el encuestado 8 (experticia 4). La lista correcta es `{4, 3, 6, 9, 5, 2, 12, 8, 10, 7, 11, 1}`.

La salida corregida está en `tests/esperados/00_enunciado.out`. **Hay que mencionar ambas erratas en el informe.**

## Pendiente por confirmar con el profesor

- [ ] ¿Va a entregar archivos de prueba propios? Si sí, ¿en qué formato? Si su formato difiere del nuestro (`02-especificacion.md` §1), se adapta solo el lector de `src/comun/`.
