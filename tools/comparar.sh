#!/usr/bin/env bash
# Prueba cruzada: genera instancias aleatorias pequeñas y exige que sol1, sol2 y
# la implementación de referencia produzcan la misma salida byte a byte.
# Uso: tools/comparar.sh [cantidad de semillas, por defecto 200]
cd "$(dirname "$0")/.." || exit 1
semillas=${1:-200}
dir=tests/generados/cruzada
mkdir -p "$dir"

for ((s = 1; s <= semillas; s++)); do
    # Los parámetros salen de la semilla: una falla siempre se puede reproducir.
    K=$((s % 6 + 1)); M=$((s / 6 % 5 + 1)); nmin=$((s / 30 % 3 + 1)); nmax=$((nmin + 1 + s % 7))
    # Las semillas pares usan solo valores 0..2 para provocar muchos empates.
    if ((s % 2 == 0)); then max=2; else max=10; fi
    python3 tools/generar.py --K $K --M $M --nmin $nmin --nmax $nmax --semilla $s \
        --max-valor $max > "$dir/in.txt" || exit 1
    ./bin/sol1 "$dir/in.txt" > "$dir/sol1.out" || { echo "FALLA  sol1 con semilla $s"; exit 1; }
    ./bin/sol2 "$dir/in.txt" > "$dir/sol2.out" || { echo "FALLA  sol2 con semilla $s"; exit 1; }
    python3 tools/referencia.py "$dir/in.txt" > "$dir/ref.out" || exit 1
    if ! cmp "$dir/sol1.out" "$dir/sol2.out" || ! cmp "$dir/sol1.out" "$dir/ref.out"; then
        echo "FALLA  semilla $s; los archivos quedan en $dir"
        exit 1
    fi
done
rm -rf "$dir"
echo "prueba cruzada: $semillas instancias idénticas (sol1 = sol2 = referencia)"
