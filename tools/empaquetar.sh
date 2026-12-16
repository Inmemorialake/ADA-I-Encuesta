#!/usr/bin/env bash
# Genera GonzalezRosero.zip con los archivos versionados en git, menos el material
# de trabajo (guía, esqueleto, guion y este script). bin/, build/ y tests/generados/ quedan fuera porque git los ignora.
# Después descomprime el zip en una carpeta limpia y verifica que compile y pase las pruebas.
set -euo pipefail
cd "$(dirname "$0")/.."
nombre=GonzalezRosero
zip_final="$PWD/$nombre.zip"

if [ -n "$(git status --porcelain)" ]; then
    echo "AVISO: hay cambios sin commit. Los archivos nuevos sin 'git add' no se incluyen."
fi
[ informe/informe.md -nt informe/informe.pdf ] &&
    echo "AVISO: informe.md es más reciente que el PDF. Ejecute python3 tools/informe_pdf.py"
grep -q "BORRADOR" informe/informe.md && echo "AVISO: el informe todavía tiene secciones marcadas como BORRADOR."
grep -q "Profesor:\*\* __" informe/informe.md && echo "AVISO: falta el nombre del profesor en la portada del informe."
grep -q "VIDEO: ____" Readme.txt && echo "AVISO: falta el enlace del video en Readme.txt."

tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
mkdir "$tmp/$nombre"
git ls-files -z | grep -zvxE \
    'docs/(guia-sustentacion|05-informe-esqueleto|06-guion-video)\.md|tools/empaquetar\.sh' | xargs -0 cp --parents -t "$tmp/$nombre"
rm -f "$zip_final"
(cd "$tmp" && zip -qr "$zip_final" "$nombre")

echo "Verificando el zip en una carpeta limpia..."
mkdir "$tmp/limpia"
unzip -q "$zip_final" -d "$tmp/limpia"
make -s -C "$tmp/limpia/$nombre" all lint test
echo "Listo: $zip_final ($(du -h "$zip_final" | cut -f1))"
