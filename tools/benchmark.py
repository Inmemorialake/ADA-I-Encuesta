#!/usr/bin/env python3
"""Mide las dos soluciones y escribe resultados/<experimento>.csv.

Una fila por instancia y solución, con la MEDIANA de las repeticiones. No se
cuenta la impresión de la salida (se usa --bench --quiet).
Uso: python3 tools/benchmark.py [casos comparaciones e1 e2 e3 e4]     (por defecto, todos)
"""
import csv
import glob
import os
import platform
import re
import statistics
import subprocess
import sys
import time

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GENERADOS = os.path.join(RAIZ, "tests", "generados")
RESULTADOS = os.path.join(RAIZ, "resultados")
REPETICIONES = 5
CORTE_S = 30  # si una ejecución pasa de aquí, se corta la serie de esa solución
SEMILLA = 42
NUCLEO = 2
CALENTAMIENTO_S = 0.1
COLUMNAS = ["sol", "N", "K", "M", "nmin", "nmax", "semilla", "orden",
            "carga_ms", "orden_ms", "consultas_ms", "total_ms"]
FASES = COLUMNAS[-4:]


def fijar_nucleo():
    """Este proceso y los que lance corren siempre en el mismo núcleo: la CPU es
    híbrida y mover el proceso entre núcleos rápidos y lentos alteraría los tiempos."""
    try:
        os.sched_setaffinity(0, {NUCLEO})
        return True
    except (AttributeError, OSError):
        return False


def calentar():
    """Ocupa el núcleo un momento para que suba su frecuencia. Sin esto, las
    ejecuciones de pocos milisegundos se miden con la CPU en reposo y salen infladas."""
    fin = time.perf_counter() + CALENTAMIENTO_S
    while time.perf_counter() < fin:
        pass


def generar(n, m=10, nmin=5, nmax=50, orden="aleatorio"):
    """Crea la instancia y devuelve su descripción. N es aproximado."""
    ruta = os.path.join(GENERADOS, f"n{n}_m{m}_{nmin}-{nmax}_{orden}.txt")
    with open(ruta, "w", encoding="utf-8") as f:
        subprocess.run([sys.executable, os.path.join(RAIZ, "tools", "generar.py"),
                        "--n-objetivo", str(n), "--M", str(m), "--nmin", str(nmin), "--nmax", str(nmax),
                        "--semilla", str(SEMILLA), "--orden-registro", orden], stdout=f, check=True)
    return {"ruta": ruta, "nmin": nmin, "nmax": nmax, "semilla": SEMILLA, "orden": orden}


def medir(sol, inst):
    """Mediana de cada fase, o None si una ejecución supera el corte."""
    medidas = []
    for _ in range(REPETICIONES):
        calentar()
        try:
            r = subprocess.run([os.path.join(RAIZ, "bin", f"sol{sol}"), inst["ruta"], "--bench", "--quiet"],
                               capture_output=True, text=True, check=True, timeout=CORTE_S)
        except subprocess.TimeoutExpired:
            return None
        medidas.append(dict(re.findall(r"(\w+)=([\d.]+)", r.stderr)))
    fila = {"sol": sol, **{c: medidas[0][c] for c in ("N", "K", "M")},
            **{c: inst[c] for c in ("nmin", "nmax", "semilla", "orden")}}
    fila.update({f: f"{statistics.median(float(x[f]) for x in medidas):.3f}" for f in FASES})
    return fila


def experimento(nombre, instancias):
    """instancias: lista de (soluciones a medir, kwargs de generar)."""
    filas, cortadas = [], set()
    for soluciones, kwargs in instancias:
        inst = generar(**kwargs)
        for sol in soluciones:
            if sol in cortadas:
                continue
            fila = medir(sol, inst)
            if fila is None:
                print(f"{nombre}: sol{sol} supera {CORTE_S} s en {kwargs}; se corta su serie", flush=True)
                cortadas.add(sol)
                continue
            print(nombre, *(f"{c}={fila[c]}" for c in COLUMNAS), flush=True)
            filas.append(fila)
        os.remove(inst["ruta"])
    escribir_csv(nombre, filas)


def instancias_de_prueba():
    """Las cuatro instancias tests/casos/10_* a 13_* → resultados/casos.csv."""
    filas = []
    for ruta in sorted(glob.glob(os.path.join(RAIZ, "tests", "casos", "1[0-3]_*.txt"))):
        with open(ruta, encoding="utf-8") as f:
            p = dict(x.split("=") for x in f.readline().split()[2:])
        inst = {"ruta": ruta, "orden": p["orden-registro"], **{c: p[c] for c in ("nmin", "nmax", "semilla")}}
        filas += [medir(sol, inst) for sol in (1, 2)]
        print(filas[-2], filas[-1], sep="\n", flush=True)
    escribir_csv("casos", filas)


def comparaciones():
    """Comparaciones y tiempo del ordenamiento global → resultados/comparaciones.csv."""
    subprocess.run(["make", "-s", "-C", RAIZ, "contar"], check=True)
    # Los tres órdenes con N ≈ 20 000 y, para ver cómo crecen, otros N en orden aleatorio.
    instancias = [(20000, o) for o in ("aleatorio", "asc", "desc")]
    instancias += [(n, "aleatorio") for n in (1000, 10000, 100000, 1000000)]
    with open(os.path.join(RESULTADOS, "comparaciones.csv"), "w", encoding="utf-8") as f:
        f.write("N,orden,algoritmo,comparaciones,ms,ns_por_comparacion\n")
        for n_objetivo, orden in instancias:
            inst = generar(n_objetivo, orden=orden)
            with open(inst["ruta"], encoding="utf-8") as g:
                n = int(g.readlines()[2])
            tiempos, conteos = {}, {}
            for _ in range(REPETICIONES):
                calentar()
                r = subprocess.run([os.path.join(RAIZ, "bin", "contar"), inst["ruta"]],
                                   capture_output=True, text=True, check=True)
                for alg, cuenta, ms in re.findall(r"^(.+?)\s+comparaciones=(\d+)\s+ms=([\d.]+)", r.stdout, re.M):
                    tiempos.setdefault(alg, []).append(float(ms))
                    conteos[alg] = int(cuenta)  # es determinista: igual en todas las repeticiones
            for alg, ms in tiempos.items():
                mediana = statistics.median(ms)
                linea = f"{n},{orden},{alg},{conteos[alg]},{mediana:.3f},{mediana * 1e6 / conteos[alg]:.2f}"
                print(linea, flush=True)
                f.write(linea + "\n")
            os.remove(inst["ruta"])


def escribir_csv(nombre, filas):
    with open(os.path.join(RESULTADOS, f"{nombre}.csv"), "w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(f, COLUMNAS, lineterminator="\n")
        w.writeheader()
        w.writerows(filas)


def describir_maquina(fijado):
    def leer(ruta, patron):
        with open(ruta, encoding="utf-8") as f:
            return re.search(patron, f.read(), re.M).group(1)
    try:
        cpu = leer("/proc/cpuinfo", r"^model name\s*:\s*(.+)$")
        ram = f"{int(leer('/proc/meminfo', r'^MemTotal:\s*(\d+)')) / 2**20:.1f} GiB"
        so = leer("/etc/os-release", r'^PRETTY_NAME="?([^"\n]+)')
    except (OSError, AttributeError):
        cpu, ram, so = platform.processor(), "desconocida", platform.system()
    caches = []
    for i in (0, 2, 3):  # L1 de datos, L2 y L3 del núcleo usado
        try:
            base = f"/sys/devices/system/cpu/cpu{NUCLEO}/cache/index{i}/"
            caches.append(f"L{leer(base + 'level', '(.+)')} {leer(base + 'size', '(.+)')}")
        except OSError:
            pass
    gcc = subprocess.run(["g++", "--version"], capture_output=True, text=True).stdout.splitlines()[0]
    with open(os.path.join(RESULTADOS, "maquina.txt"), "w", encoding="utf-8") as f:
        f.write(f"CPU: {cpu}\nCachés del núcleo usado: {', '.join(caches)}\nRAM: {ram}\nSistema operativo: {so} (kernel {platform.release()})\n"
                f"Compilador: {gcc}\nOpciones: -std=c++17 -O2\n"
                f"Metodología: mediana de {REPETICIONES} repeticiones, "
                f"{f'proceso fijado al núcleo {NUCLEO}' if fijado else 'sin fijar núcleo'}, "
                f"calentamiento de {CALENTAMIENTO_S * 1000:.0f} ms antes de cada una, "
                f"corte de {CORTE_S} s, semilla {SEMILLA}\n")


AMBAS = (1, 2)
EXPERIMENTOS = {
    "e1": [(AMBAS, {"n": n}) for n in (1000, 2000, 5000, 10000, 20000, 30000, 50000)]
        + [((2,), {"n": n}) for n in (100000, 200000, 500000, 1000000)],
    "e2": [(AMBAS, {"n": 20000, "nmax": x}) for x in (10, 100, 1000, 5000)],
    "e3": [(AMBAS, {"n": 20000, "orden": o}) for o in ("aleatorio", "asc", "desc")],
    "e4": [(AMBAS, {"n": 20000, "m": m}) for m in (2, 10, 100, 1000)],
}


def main():
    os.makedirs(GENERADOS, exist_ok=True)
    os.makedirs(RESULTADOS, exist_ok=True)
    subprocess.run(["make", "-s", "-C", RAIZ, "all"], check=True)
    describir_maquina(fijar_nucleo())
    for nombre in sys.argv[1:] or ["casos", "comparaciones", *EXPERIMENTOS]:
        if nombre == "casos":
            instancias_de_prueba()
        elif nombre == "comparaciones":
            comparaciones()
        else:
            experimento(nombre, EXPERIMENTOS[nombre])


if __name__ == "__main__":
    main()
