#!/usr/bin/env python3
"""Genera una instancia aleatoria en el formato de docs/02-especificacion.md §1.

Con la misma semilla y los mismos parámetros siempre produce el mismo archivo.
Ejemplo:
    python3 tools/generar.py --K 20 --M 10 --nmin 5 --nmax 50 --semilla 42 > x.txt
"""
import argparse
import random
import sys

NOMBRES = ["Sofía", "Alejandro", "Valentina", "Juan", "Martina", "Sebastián", "Camila", "Mateo",
           "Isabella", "Daniel", "Luciana", "Lucas", "María José", "Andrés", "Íngrid", "Óscar"]
APELLIDOS = ["García", "Torres", "Rodríguez", "López", "Martínez", "Pérez", "Fernández", "González",
             "Díaz", "Ruiz", "Sánchez", "Vásquez", "Ñáñez", "Güiza", "Muñoz", "Rojas"]


def leer_argumentos():
    p = argparse.ArgumentParser(description="Generador de instancias de la encuesta")
    p.add_argument("--K", type=int, help="número de temas")
    p.add_argument("--n-objetivo", type=int, help="elige K para que N sea aproximadamente este valor")
    p.add_argument("--M", type=int, default=10, help="preguntas por tema")
    p.add_argument("--nmin", type=int, default=5)
    p.add_argument("--nmax", type=int, default=50)
    p.add_argument("--semilla", type=int, default=42)
    p.add_argument("--max-valor", type=int, default=10,
                   help="tope de experticia y opinión; un valor bajo produce muchos empates")
    p.add_argument("--orden-registro", choices=["aleatorio", "asc", "desc"], default="aleatorio",
                   help="asc: el registro ya viene en el orden de la lista global (peor caso del "
                        "insertion sort); desc: viene al revés (mejor caso)")
    a = p.parse_args()
    if (a.K is None) == (a.n_objetivo is None):
        p.error("indique exactamente una de --K y --n-objetivo")
    if a.n_objetivo is not None:
        a.K = max(1, round(a.n_objetivo / (a.M * (a.nmin + a.nmax) / 2)))
    if not (a.K >= 1 and a.M >= 1 and 1 <= a.nmin < a.nmax and 0 <= a.max_valor <= 10):
        p.error("se requiere K, M, nmin >= 1, nmin < nmax y 0 <= max-valor <= 10")
    return a


def main():
    a = leer_argumentos()
    rng = random.Random(a.semilla)

    tamanos = [rng.randint(a.nmin, a.nmax) for _ in range(a.K * a.M)]
    n = sum(tamanos)
    ids = list(range(1, n + 1))
    rng.shuffle(ids)

    registro = [(i, f"{rng.choice(NOMBRES)} {rng.choice(APELLIDOS)}",
                 rng.randint(0, a.max_valor), rng.randint(0, a.max_valor)) for i in range(1, n + 1)]
    # El orden se aplica al final: con la misma semilla, los datos son idénticos
    # en las tres variantes y solo cambia el orden de las líneas.
    if a.orden_registro == "aleatorio":
        rng.shuffle(registro)
    else:
        registro.sort(key=lambda e: (-e[2], -e[0]), reverse=(a.orden_registro == "desc"))

    out = [f"# generar.py K={a.K} M={a.M} nmin={a.nmin} nmax={a.nmax} semilla={a.semilla} "
           f"max-valor={a.max_valor} orden-registro={a.orden_registro}",
           f"{a.K} {a.M} {a.nmin} {a.nmax}", str(n)]
    out += [f"{i}|{nombre}|{exp}|{op}" for i, nombre, exp, op in registro]
    pos = 0
    for q, tam in enumerate(tamanos):
        if q % a.M == 0:
            out.append(f"TEMA|Tema {q // a.M + 1}")
        out.append(" ".join(map(str, ids[pos:pos + tam])))
        pos += tam
    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
