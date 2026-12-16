#!/usr/bin/env python3
"""Lee resultados/*.csv y produce resultados/figuras/*.png y resultados/resumen.txt."""
import csv
import math
import os

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.ticker import FuncFormatter

RESULTADOS = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "resultados")
FIGURAS = os.path.join(RESULTADOS, "figuras")
TINTA, GRIS, REJILLA = "#191919", "#666666", "#e6e6e6"
COLOR = {1: "#257de0", 2: "#f47230"}
MARCA = {1: "o", 2: "s"}
NOMBRE = {1: "Solución 1 (listas)", 2: "Solución 2 (arreglos)"}
FASES = [("carga_ms", "Carga", "#00b894"), ("orden_ms", "Orden", "#6a4ce2"), ("consultas_ms", "Consultas", "#f2a600")]

plt.rcParams.update({
    "font.size": 10, "text.color": TINTA, "axes.labelcolor": GRIS, "axes.edgecolor": "#bbbbbb",
    "axes.titlesize": 11, "axes.titlelocation": "left", "xtick.color": GRIS, "ytick.color": GRIS,
    "axes.grid": True, "grid.color": REJILLA, "grid.linewidth": 0.8, "axes.axisbelow": True,
    "axes.spines.top": False, "axes.spines.right": False, "legend.frameon": False,
    "lines.linewidth": 2, "lines.markersize": 7, "figure.dpi": 100, "savefig.dpi": 160,
})


def num(x, dec=0):
    """Número con el formato del español: 1 234,5."""
    return f"{x:,.{dec}f}".replace(",", " ").replace(".", ",")


MILES = FuncFormatter(lambda x, _: num(x) if x == int(x) else f"{x:g}".replace(".", ","))


def leer(nombre):
    with open(os.path.join(RESULTADOS, f"{nombre}.csv"), encoding="utf-8") as f:
        return [{k: v if k == "orden" else float(v) for k, v in fila.items()} for fila in csv.DictReader(f)]


def serie(filas, sol):
    puntos = [(f["N"], f["total_ms"]) for f in filas if f["sol"] == sol]
    return [p[0] for p in puntos], [p[1] for p in puntos]


def ajustar(xs, ys):
    """Mínimos cuadrados sobre los logaritmos: t ≈ c·N^pendiente."""
    lx, ly = [math.log10(x) for x in xs], [math.log10(y) for y in ys]
    mx, my = sum(lx) / len(lx), sum(ly) / len(ly)
    pendiente = sum((a - mx) * (b - my) for a, b in zip(lx, ly)) / sum((a - mx) ** 2 for a in lx)
    return pendiente, 10 ** (my - pendiente * mx)


def guardar(fig, nombre):
    fig.tight_layout()
    fig.savefig(os.path.join(FIGURAS, f"{nombre}.png"))
    plt.close(fig)


def tiempo_lineal(e1):
    fig, (a, b) = plt.subplots(1, 2, figsize=(10, 4.2))
    comun = max(serie(e1, 1)[0])
    for sol in (1, 2):
        xs, ys = serie([f for f in e1 if f["N"] <= comun], sol)
        a.plot(xs, ys, color=COLOR[sol], marker=MARCA[sol], label=NOMBRE[sol])
    a.set_title("Ambas soluciones, hasta el mayor N común")
    a.legend(loc="upper left")
    xs, ys = serie(e1, 2)
    b.plot(xs, ys, color=COLOR[2], marker=MARCA[2])
    b.set_title("Solo la solución 2, hasta N ≈ 1 millón")
    for ax in (a, b):
        ax.set(xlabel="N (encuestados)", ylabel="Tiempo total (ms)")
        ax.set_ylim(bottom=0)
        ax.set_xlim(left=0)
        ax.xaxis.set_major_formatter(MILES)
        ax.yaxis.set_major_formatter(MILES)
    b.xaxis.set_major_locator(plt.MultipleLocator(250000))
    guardar(fig, "e1_tiempo_lineal")


def tiempo_loglog(e1):
    fig, ax = plt.subplots(figsize=(7.5, 5))
    for sol in (1, 2):
        xs, ys = serie(e1, sol)
        m, c = ajustar(xs, ys)
        ax.plot([xs[0], xs[-1]], [c * xs[0] ** m, c * xs[-1] ** m], color=COLOR[sol], linestyle="--", linewidth=1.5)
        ax.plot(xs, ys, color=COLOR[sol], marker=MARCA[sol], linestyle="none",
                label=f"{NOMBRE[sol]}: pendiente {num(m, 2)}")
    ax.set_xscale("log")
    ax.set_yscale("log")
    ax.xaxis.set_major_formatter(MILES)
    ax.yaxis.set_major_formatter(MILES)
    ax.set(xlabel="N (encuestados), escala logarítmica", ylabel="Tiempo total (ms), escala logarítmica",
           title="Tiempo vs. N en log-log, con recta ajustada")
    ax.legend(loc="lower right")
    guardar(fig, "e1_tiempo_loglog")


def razones(e1):
    fig, ejes = plt.subplots(1, 2, figsize=(10, 4.2))
    modelos = {1: (lambda n: n * n, "t / N²"), 2: (lambda n: n * math.log2(n), "t / (N log₂ N)")}
    for sol, ax in zip((1, 2), ejes):
        xs, ys = serie(e1, sol)
        modelo, texto = modelos[sol]
        ax.plot(xs, [1e6 * y / modelo(x) for x, y in zip(xs, ys)], color=COLOR[sol], marker=MARCA[sol])
        ax.set_xscale("log")
        ax.set_ylim(bottom=0)
        ax.xaxis.set_major_formatter(MILES)
        ax.yaxis.set_major_formatter(MILES)
        ax.set(xlabel="N (encuestados), escala logarítmica", ylabel=f"{texto} (ns)", title=f"{NOMBRE[sol]}: {texto}")
    guardar(fig, "e1_razon_modelo")


def barras_apiladas(ax, etiquetas, filas, fases):
    """Barras horizontales apiladas; el total va escrito al final de cada barra."""
    tope = max(f["total_ms"] for f in filas)
    for i, f in enumerate(filas):
        izquierda = 0
        for clave, nombre, color in fases:
            ancho = f[clave]
            ax.barh(i, ancho, left=izquierda, height=0.5, color=color, edgecolor="white", linewidth=1.5,
                    label=nombre if i == 0 else None)
            if ancho > 0.12 * tope:
                ax.text(izquierda + ancho / 2, i + 0.33, num(ancho, 0 if tope > 100 else 1), ha="center",
                        va="bottom", color=GRIS, fontsize=9)
            izquierda += ancho
        ax.text(izquierda + 0.015 * tope, i, f"total {num(f['total_ms'], 0 if tope > 100 else 1)} ms", va="center")
    ax.set_yticks(range(len(filas)), etiquetas)
    ax.set_ylim(-0.6, len(filas) - 0.35)
    ax.set_xlim(0, tope * 1.25)
    ax.grid(axis="y", visible=False)
    ax.xaxis.set_major_formatter(MILES)


def desglose(e1):
    n = max(f["N"] for f in e1 if f["sol"] == 1)
    fig, ejes = plt.subplots(2, 1, figsize=(8, 4))
    for sol, ax in zip((1, 2), ejes):
        fila = next(f for f in e1 if f["sol"] == sol and f["N"] == n)
        barras_apiladas(ax, [f"Solución {sol}"], [fila], FASES)
    ejes[0].set_title(f"Desglose por fase con N = {num(n)} (cada panel tiene su propia escala)")
    ejes[1].set_xlabel("Tiempo (ms)")
    manijas, nombres = ejes[0].get_legend_handles_labels()
    fig.legend(manijas, nombres, loc="lower center", ncols=3, bbox_to_anchor=(0.5, -0.01))
    fig.tight_layout(rect=(0, 0.07, 1, 1))
    fig.savefig(os.path.join(FIGURAS, "e1_desglose.png"))
    plt.close(fig)


def orden_entrada(e3):
    fig, ax = plt.subplots(figsize=(8, 3.8))
    etiquetas = {"aleatorio": "Aleatorio", "asc": "Ya ordenado\n(peor caso teórico)", "desc": "Orden inverso\n(mejor caso)"}
    filas = [next(f for f in e3 if f["sol"] == 1 and f["orden"] == o) for o in ("desc", "asc", "aleatorio")]
    barras_apiladas(ax, [etiquetas[f["orden"]] for f in filas], filas, FASES[:2])
    ax.set(xlabel="Tiempo (ms)", title=f"Solución 1 según el orden del registro, N = {num(filas[0]['N'])}")
    ax.legend(loc="upper center", bbox_to_anchor=(0.5, -0.17), ncols=2)
    guardar(fig, "e3_orden_entrada")


# Hasta estos N los datos caben en la caché L2 (solución 1) y en la L3 (solución 2).
TRAMO_EN_CACHE = {1: 10000, 2: 110000}


def resumen(e1):
    lineas = []
    for sol in (1, 2):
        xs, ys = serie(e1, sol)
        lineas.append(f"sol{sol}: pendiente log-log = {ajustar(xs, ys)[0]:.3f} "
                      f"(N de {xs[0]:.0f} a {xs[-1]:.0f}, {len(xs)} puntos)")
        corto = [(x, y) for x, y in zip(xs, ys) if x <= TRAMO_EN_CACHE[sol]]
        lineas.append(f"    solo N <= {TRAMO_EN_CACHE[sol]}: pendiente = {ajustar(*zip(*corto))[0]:.3f}")
        modelo = (lambda n: n * n) if sol == 1 else (lambda n: n * math.log2(n))
        lineas += [f"    N={x:.0f} total_ms={y:.3f} razon_ns={1e6 * y / modelo(x):.3f}" for x, y in zip(xs, ys)]
    t2 = dict(zip(*serie(e1, 2)))
    lineas.append("veces más rápida la solución 2:")
    lineas += [f"    N={x:.0f}: {y / t2[x]:.1f}" for x, y in zip(*serie(e1, 1))]
    # Cuánto de la pendiente de la solución 2 viene del factor logarítmico.
    xs, _ = serie(e1, 2)
    lineas.append(f"pendiente log-log de N log2 N en los mismos puntos = "
                  f"{ajustar(xs, [x * math.log2(x) for x in xs])[0]:.3f}")
    texto = "\n".join(lineas) + "\n"
    with open(os.path.join(RESULTADOS, "resumen.txt"), "w", encoding="utf-8") as f:
        f.write(texto)
    print(texto)


def main():
    os.makedirs(FIGURAS, exist_ok=True)
    e1 = leer("e1")
    tiempo_lineal(e1)
    tiempo_loglog(e1)
    razones(e1)
    desglose(e1)
    orden_entrada(leer("e3"))
    resumen(e1)


if __name__ == "__main__":
    main()
