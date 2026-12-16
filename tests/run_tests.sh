#!/usr/bin/env bash
# Corre los casos de tests/casos contra cada binario recibido como argumento.
#   - caso normal:  stdout debe ser idéntico a tests/esperados/<caso>.out y el código 0.
#   - err_*.txt:    código 2, stdout vacío y stderr con el texto de su línea "# ESPERA: ...".
# Uso: tests/run_tests.sh bin/sol1 bin/sol2
cd "$(dirname "$0")/.." || exit 1
tmp=$(mktemp -d) || exit 1
trap 'rm -rf "$tmp"' EXIT
ok=0
fallas=0

falla() { echo "FALLA  $1"; fallas=$((fallas + 1)); }

for bin in "$@"; do
    for caso in tests/casos/*.txt; do
        nombre=$(basename "$caso" .txt)
        "$bin" "$caso" > "$tmp/out" 2> "$tmp/err"
        codigo=$?
        if [[ $nombre == err_* ]]; then
            espera=$(sed -n 's/^# ESPERA: //p' "$caso")
            if [ "$codigo" -ne 2 ]; then
                falla "$bin $nombre: código $codigo, se esperaba 2"
            elif [ -s "$tmp/out" ]; then
                falla "$bin $nombre: no debía escribir en stdout"
            elif [ -z "$espera" ] || ! grep -qF -- "$espera" "$tmp/err"; then
                # Sin esto, un archivo mal escrito pasaría por la razón equivocada.
                falla "$bin $nombre: se esperaba el mensaje '$espera' y salió: $(cat "$tmp/err")"
            else
                ok=$((ok + 1))
            fi
        elif [ "$codigo" -ne 0 ]; then
            falla "$bin $nombre: código $codigo ($(cat "$tmp/err"))"
        elif ! diff -u "tests/esperados/$nombre.out" "$tmp/out" > "$tmp/diff"; then
            falla "$bin $nombre: la salida difiere"
            head -20 "$tmp/diff"
        else
            ok=$((ok + 1))
        fi
    done

    "$bin" "$tmp/no_existe.txt" > /dev/null 2>&1
    if [ $? -eq 1 ]; then ok=$((ok + 1)); else falla "$bin: archivo inexistente debía dar código 1"; fi
done

echo "casos: $ok correctos, $fallas fallidos"
[ "$fallas" -eq 0 ]
