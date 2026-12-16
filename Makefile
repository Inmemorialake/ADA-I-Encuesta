# Mini Proyecto ADA I. Uso: make [all|sol1|sol2|test|lint|clean]
CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -pedantic -Isrc

COMUN := $(wildcard src/comun/*.cpp)
SOL1  := $(wildcard src/sol1_listas/*.cpp)
SOL2  := $(wildcard src/sol2_arreglos/*.cpp)
UNIT  := $(wildcard tests/unit/*.cpp)

BINS      := bin/sol1 bin/sol2
BINS_UNIT := $(patsubst tests/unit/%.cpp,bin/%,$(UNIT))

obj = $(patsubst %.cpp,build/%.o,$(1))

.PHONY: all sol1 sol2 test lint contar clean
all: $(BINS)
sol1: bin/sol1
sol2: bin/sol2

bin/sol1: $(call obj,$(COMUN) $(SOL1))
bin/sol2: $(call obj,$(COMUN) $(SOL2))
ESTRUCTURAS := build/src/sol1_listas/lista.o build/src/sol2_arreglos/arreglo.o
$(BINS_UNIT): bin/%: build/tests/unit/%.o $(call obj,$(COMUN)) $(ESTRUCTURAS)

$(BINS) $(BINS_UNIT):
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -o $@ $^

# -MMD -MP genera las dependencias de los .h para recompilar lo necesario.
build/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -MMD -MP -c -o $@ $<

test: $(BINS) $(BINS_UNIT)
	@for t in $(BINS_UNIT); do ./$$t || exit 1; done
	@bash tests/run_tests.sh $(BINS)
	@bash tools/comparar.sh

lint:
	@bash tools/lint.sh

# Herramienta para el análisis del informe; no hace parte de las soluciones.
contar: bin/contar
bin/contar: tools/contar_comparaciones.cpp $(call obj,$(COMUN)) $(ESTRUCTURAS)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	rm -rf bin build

-include $(shell find build -name '*.d' 2>/dev/null)
