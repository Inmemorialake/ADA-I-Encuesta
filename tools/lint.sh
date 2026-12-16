#!/usr/bin/env bash
# Verifica las reglas duras del proyecto sobre src/. Sale con 1 si alguna se rompe.
cd "$(dirname "$0")/.." || exit 1
fallas=0

# reportar <descripción> <líneas encontradas>: falla si hay líneas.
reportar() {
    if [ -n "$2" ]; then
        echo "LINT: $1"
        echo "$2" | sed 's/^/    /'
        fallas=1
    fi
}

# Lista blanca: cualquier header de sistema que no esté aquí es una falla.
permitidos='<(cstdio|cstdlib|cstring|cstdint|cmath)>'
reportar "header no permitido" "$(grep -rnE '^[[:space:]]*#[[:space:]]*include[[:space:]]*<' src \
    | grep -vE "$permitidos" | grep -vE '^src/comun/tiempo\.h:[0-9]+:.*<chrono>')"

# De std:: solo se acepta std::chrono, y solo en tiempo.h.
reportar "uso de std:: fuera del temporizador" \
    "$(grep -rnE 'std::|using[[:space:]]+namespace' src | grep -vE '^src/comun/tiempo\.h:[0-9]+:.*std::chrono')"

reportar "función de ordenamiento o búsqueda de librería" \
    "$(grep -rnwE 'qsort|qsort_r|bsearch|lsearch|lfind|tsearch|stable_sort|partial_sort|nth_element|lower_bound|upper_bound|binary_search|make_heap|sort_heap' src)"

# Separación de estructuras entre soluciones.
reportar "sol1_listas incluye algo de sol2_arreglos" "$(grep -rnE '#.*include.*(sol2|arreglo)' src/sol1_listas 2>/dev/null)"
reportar "sol2_arreglos incluye algo de sol1_listas" "$(grep -rnE '#.*include.*(sol1|lista)' src/sol2_arreglos 2>/dev/null)"
reportar "comun incluye algo de una solución" "$(grep -rnE '#.*include.*(sol1|sol2|lista|arreglo)' src/comun 2>/dev/null)"

[ "$fallas" -eq 0 ] && echo "lint: OK"
exit "$fallas"
