# 06 — Esqueleto del informe

**Portada:** universidad, curso, título, autor y código, profesor, fecha.

## 1. Introducción
- El problema en 1 párrafo, con tus propias palabras.
- Qué se presenta: dos soluciones, en qué lenguaje y por qué C++ al estilo de C (control explícito de memoria y estructuras, sin STL).

## 2. Especificación del problema
- Formato de entrada y salida (resumen de `02-especificacion.md` §1–§2).
- Criterios de orden y **decisiones de desempate** no definidas por el enunciado, con su justificación. La idea central: si cada orden es total, la salida es determinista y cualquier algoritmo correcto da el mismo resultado.
- **Erratas encontradas en el ejemplo del enunciado** y la salida corregida.

## 3. Solución 1: listas simplemente enlazadas
### 3.1 Idea general
### 3.2 Estructuras de datos (con diagrama de nodos)
### 3.3 Algoritmos
- Búsqueda lineal: descripción y pseudocódigo.
- Insertion sort sobre lista: descripción, pseudocódigo, **traza con la Pregunta 1.2** y por qué el mejor caso es la entrada en orden inverso.
### 3.4 Análisis de complejidad
- La tabla de `03-diseno.md` §3, con la deducción de cada fila.
- Por qué K·M² ⊆ O(N·M) ⊆ O(N²).

## 4. Solución 2: arreglos dinámicos + heapsort
### 4.1 Idea general
### 4.2 Estructuras de datos (arreglo dinámico; por qué duplicar la capacidad da O(1) amortizado)
### 4.3 Algoritmos
- Heapsort: construcción del heap en O(n), `hundir` y extracción. Incluir pseudocódigo y el **dibujo del heap** del caso 00.
- Búsqueda binaria.
### 4.4 Análisis de complejidad (tabla de `03-diseno.md` §4)

## 5. Diferencias entre las soluciones (tabla de `03-diseno.md` §5)

## 6. Pruebas
- Casos de corrección y qué prueba cada uno.
- Prueba cruzada entre soluciones.
- Instancias de rendimiento: parámetros y semillas.

## 7. Análisis de resultados
- Máquina y metodología (mediana de 5 repeticiones, `-O2`, sin contar la impresión).
- **7.1 Teórico vs. real, solución 1:** figura de t vs. N, razón t/N² y pendiente en log-log.
- **7.2 Teórico vs. real, solución 2:** lo mismo con N log N.
- **7.3 Comparación entre soluciones:** con qué N empieza a notarse la diferencia y cuántas veces más rápida es la solución 2 en el mayor N común.
- **7.4 Efectos secundarios:** E3 (y E2/E4 si se corrieron); desglose carga / orden / consultas; localidad de caché (arreglo contiguo vs. nodos dispersos).

## 8. Conclusiones
Las escribes tú: lo técnico (qué confirmaron los datos) y lo personal (qué aprendiste).

## 9. Uso de IA
Una declaración breve y honesta. Por ejemplo: se usó Claude (Anthropic) como asistente para la planeación, para redactar la documentación y para implementar bajo especificaciones escritas por el autor; el diseño, las decisiones de desempate, las trazas a mano, la verificación de los resultados, el análisis y las conclusiones son del autor, que revisó y entiende todo el código entregado. Ajústalo a lo que de verdad haya pasado.

## Referencias
- Cormen, Leiserson, Rivest y Stein, *Introduction to Algorithms* (heapsort, insertion sort, búsqueda binaria, análisis amortizado).
- Material del curso.
