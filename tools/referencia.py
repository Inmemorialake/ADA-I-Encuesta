#!/usr/bin/env python3
"""Implementación de referencia para las pruebas. NO es una de las soluciones.

Escrita aparte, con `sorted` y fracciones exactas, sirve para detectar errores
que las dos soluciones podrían compartir (comparadores, lector o formato).
Uso: python3 tools/referencia.py <archivo_entrada>
"""
import sys
from fractions import Fraction


def main():
    with open(sys.argv[1], encoding="utf-8") as f:
        lineas = [x.strip() for x in f if x.strip() and not x.startswith("#")]
    k, m, _, _ = map(int, lineas[0].split())
    n = int(lineas[1])
    gente = {}
    for x in lineas[2:2 + n]:
        i, nombre, exp, op = x.split("|")
        gente[int(i)] = (int(i), nombre, int(exp), int(op))

    def en_pregunta(e):
        return (-e[3], -e[2], e[0])

    def por_op(q):
        return (-q["op"], -q["exp"], -q["n"], q["etiqueta"])

    def por_exp(q):
        return (-q["exp"], -q["op"], -q["n"], q["etiqueta"])

    temas, todas = [], []
    for t in range(k):
        bloque = lineas[2 + n + t * (m + 1):][:m + 1]
        preguntas = []
        for j, x in enumerate(bloque[1:], 1):
            enc = [gente[int(i)] for i in x.split()]
            preguntas.append({"etiqueta": (t + 1, j), "n": len(enc), "enc": sorted(enc, key=en_pregunta),
                              "op": Fraction(sum(e[3] for e in enc), len(enc)),
                              "exp": Fraction(sum(e[2] for e in enc), len(enc))})
        todas += preguntas
        op, exp = (sum(q[c] for q in preguntas) / m for c in ("op", "exp"))
        # Para imprimir se usa la misma suma de doubles, en orden de entrada, que en C++.
        op_impreso = sum_c([float(q["op"]) for q in preguntas]) / m
        temas.append((-op, -exp, -sum(q["n"] for q in preguntas), t, op_impreso,
                      bloque[0][len("TEMA|"):], sorted(preguntas, key=por_op)))

    for *_, op, nombre, preguntas in sorted(temas, key=lambda t: t[:4]):
        print(f"[{op:.2f}] {nombre}:")
        for q in preguntas:
            ids = ", ".join(str(e[0]) for e in q["enc"])
            print(f"    [{float(q['op']):.2f}] Pregunta {q['etiqueta'][0]}.{q['etiqueta'][1]}: ({ids})")
    lista = sorted(gente.values(), key=lambda e: (-e[2], -e[0]))
    print("Lista de encuestados:\n{" + ", ".join(str(e[0]) for e in lista) + "}\n\nResultados:")

    for que, orden, campo in (("opiniones", por_op, "op"), ("experticia", por_exp, "exp")):
        orden_q = sorted(todas, key=orden)
        for cual, q in (("mayor", orden_q[0]), ("menor", orden_q[-1])):
            print(f"Pregunta con {cual} promedio de {que}: [{float(q[campo]):.2f}] "
                  f"Pregunta {q['etiqueta'][0]}.{q['etiqueta'][1]}")
    por_opinion = sorted(gente.values(), key=en_pregunta)
    for que, e in (("mayor experticia", lista[0]), ("menor experticia", lista[-1]),
                   ("menor opinión", por_opinion[-1]), ("mayor opinión", por_opinion[0])):
        print(f"Encuestado con {que}: {{id: {e[0]}, Nombre: {e[1]}, Experticia: {e[2]}, Opinión: {e[3]}}}")
    print(f"Promedio de experticia: {sum(e[2] for e in gente.values()) / n:.2f}")
    print(f"Promedio de opinión: {sum(e[3] for e in gente.values()) / n:.2f}")


def sum_c(valores):
    """Suma de doubles como en C. (`sum` de Python >= 3.12 compensa el error y daría otro valor.)"""
    total = 0.0
    for v in valores:
        total += v
    return total


if __name__ == "__main__":
    main()
