#!/usr/bin/env python3
"""Convierte informe/informe.md en informe/informe.pdf.

Requiere el paquete `markdown` de Python y Google Chrome o Chromium.
Alternativa con pandoc, desde la carpeta informe/:
    pandoc informe.md -o informe.pdf --pdf-engine=xelatex -V lang=es -V geometry:margin=2.5cm
"""
import os
import shutil
import subprocess
import sys
import tempfile

import markdown

CARPETA = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "informe")
ESTILO = """
@page { size: letter; margin: 2.2cm 2.2cm 2.4cm; }
body { font: 10.5pt/1.5 'Noto Sans', 'DejaVu Sans', Arial, sans-serif; color: #191919; }
h1 { font-size: 22pt; line-height: 1.25; } h2 { font-size: 15pt; margin-top: 1.6em; }
h3 { font-size: 12pt; margin-top: 1.3em; } h1, h2, h3 { break-after: avoid; }
table { border-collapse: collapse; margin: 1em 0; font-size: 9pt; width: 100%; }
tr, pre, img { break-inside: avoid; }
th, td { border-bottom: 1px solid #ccc; padding: 4px 7px; text-align: left; vertical-align: top; }
th { border-bottom: 1.5px solid #555; }
code { font-family: 'DejaVu Sans Mono', monospace; font-size: .88em; }
pre { background: #f6f6f6; padding: 9px 12px; line-height: 1.35; font-size: 9pt; }
img { max-width: 100%; max-height: 11cm; display: block; margin: 1em auto; }
blockquote { border-left: 3px solid #f2a600; margin-left: 0; padding: 2px 12px; background: #fff8e6; }
.portada { text-align: center; padding-top: 5cm; break-after: page; }
.portada h1 { margin: 2.5cm 0; }
"""


def main():
    chrome = next((c for c in ("google-chrome-stable", "google-chrome", "chromium", "chromium-browser")
                   if shutil.which(c)), None)
    if chrome is None:
        sys.exit("No se encontró Chrome ni Chromium; use el comando de pandoc de la cabecera de este archivo.")
    with open(os.path.join(CARPETA, "informe.md"), encoding="utf-8") as f:
        texto = f.read().replace('<div class="portada">', '<div class="portada" markdown="1">')
    cuerpo = markdown.markdown(texto, extensions=["extra", "sane_lists"])
    html = os.path.join(CARPETA, ".informe.html")  # junto al .md para que sirvan las rutas de las figuras
    with open(html, "w", encoding="utf-8") as f:
        f.write(f'<!DOCTYPE html><html lang="es"><head><meta charset="utf-8"><title>Mini Proyecto ADA I</title>'
                f"<style>{ESTILO}</style></head><body>{cuerpo}</body></html>")
    pdf = os.path.join(CARPETA, "informe.pdf")
    try:
        with tempfile.TemporaryDirectory() as perfil:  # perfil aparte: no toca el Chrome del usuario
            subprocess.run([chrome, "--headless", "--disable-gpu", f"--user-data-dir={perfil}",
                            "--no-pdf-header-footer", f"--print-to-pdf={pdf}", f"file://{html}"],
                           check=True, stderr=subprocess.DEVNULL, timeout=120)
    finally:
        os.remove(html)
    print(f"Generado {pdf}")


if __name__ == "__main__":
    main()
