# Subgraph Team Matching — build
#
# Compila a raylib vendorizada (third_party/) e a interface. Só precisa de um compilador C/C++ e do make.
#   make          compila tudo: a interface (bin/teams_gui) e a CLI (bin/teams_bench)
#   make run      abre a interface
#   make bench    roda o benchmark e grava results/bench.csv (ex.: make bench BENCH_ARGS="--timeout 60")
#   make hard     roda um solver nos casos difíceis de data/hard (ex.: make hard SOLVER=brute_force)
#   make calibrate calibra o algoritmo genético e grava results/calibration*.csv
#   make clean    apaga os artefatos de build
#
# No Windows, use o make do w64devkit (veja o README).

# ---------------------------------------------------------------------------
# Detecção do sistema operacional
# ---------------------------------------------------------------------------
ifeq ($(OS),Windows_NT)
    PLATFORM := windows
else
    UNAME_S := $(shell uname -s)
    ifeq ($(UNAME_S),Darwin)
        PLATFORM := macos
    else
        PLATFORM := linux
    endif
endif

# ---------------------------------------------------------------------------
# Pastas e ferramentas
# ---------------------------------------------------------------------------
CC  ?= cc
CXX ?= g++
AR  ?= ar

BUILD_DIR  := build
BIN_DIR    := bin
RAYLIB_SRC := third_party/raylib/src
RAYGUI_DIR := third_party/raygui

# ---------------------------------------------------------------------------
# raylib (código de terceiros: compilado sem avisos, uma única vez)
# ---------------------------------------------------------------------------
# raudio fica de fora: o projeto não usa áudio.
RAYLIB_MODULES := rcore rshapes rtextures rtext rmodels utils rglfw
RAYLIB_OBJS    := $(addprefix $(BUILD_DIR)/raylib/,$(addsuffix .o,$(RAYLIB_MODULES)))
RAYLIB_LIB     := $(BUILD_DIR)/libraylib.a

RAYLIB_CFLAGS := -std=c99 -O2 -w -DPLATFORM_DESKTOP -DGRAPHICS_API_OPENGL_33 \
                 -I$(RAYLIB_SRC) -I$(RAYLIB_SRC)/external/glfw/include

# ---------------------------------------------------------------------------
# Código do projeto
# ---------------------------------------------------------------------------
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -MMD -MP -Isrc -I$(RAYLIB_SRC) -I$(RAYGUI_DIR)
CFLAGS   := -std=c99 -O2 -MMD -MP -I$(RAYLIB_SRC) -I$(RAYGUI_DIR)

# Núcleo compartilhado pela interface e pelo benchmark (não depende da raylib)
CORE_SRCS   := src/graph.cpp src/context.cpp src/generator.cpp src/dataset.cpp src/format.cpp \
               src/bench_csv.cpp src/solvers/registry.cpp
# Um arquivo por solver (registrado em src/solvers/registry.cpp)
SOLVER_SRCS := src/solvers/brute_force.cpp src/solvers/genetic.cpp
CORE_OBJS   := $(addprefix $(BUILD_DIR)/,$(CORE_SRCS:.cpp=.o) $(SOLVER_SRCS:.cpp=.o))

GUI_CXX_SRCS := src/gui/main.cpp src/gui/app.cpp src/gui/theme.cpp src/gui/layout.cpp src/gui/graph_view.cpp \
                src/gui/bench_view.cpp
GUI_C_SRCS   := src/gui/raygui_impl.c
GUI_OBJS     := $(addprefix $(BUILD_DIR)/,$(GUI_CXX_SRCS:.cpp=.o) $(GUI_C_SRCS:.c=.o))

BENCH_SRCS := src/bench/main.cpp src/bench/benchmark.cpp src/bench/genetic_options.cpp src/bench/calibration.cpp \
              src/bench/llm_prompt.cpp
BENCH_OBJS := $(addprefix $(BUILD_DIR)/,$(BENCH_SRCS:.cpp=.o))

# ---------------------------------------------------------------------------
# Ajustes por plataforma
# ---------------------------------------------------------------------------
ifeq ($(PLATFORM),windows)
    EXE      := .exe
    # -static evita depender das DLLs do compilador ao rodar o .exe em outra máquina
    LDFLAGS  := -static
    LDLIBS   := -lopengl32 -lgdi32 -lwinmm
    BENCH_LDFLAGS := -static
    # Ícone e informações de versão do .exe (src/gui/teams_gui.rc)
    WINDRES  ?= windres
    GUI_RES  := $(BUILD_DIR)/src/gui/teams_gui.res.o
endif
ifeq ($(PLATFORM),linux)
    EXE      :=
    # O GLFW precisa saber qual sistema de janelas usar no Linux (X11 funciona também sob Wayland)
    RAYLIB_CFLAGS += -D_GNU_SOURCE -D_GLFW_X11
    # A interface roda a busca numa thread separada
    CXXFLAGS += -pthread
    LDFLAGS  := -pthread
    LDLIBS   := -lGL -lm -lpthread -ldl -lrt -lX11
endif
ifeq ($(PLATFORM),macos)
    EXE      :=
    LDLIBS   := -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
endif

GUI_BIN   := $(BIN_DIR)/teams_gui$(EXE)
BENCH_BIN := $(BIN_DIR)/teams_bench$(EXE)

# ---------------------------------------------------------------------------
# Alvos
# ---------------------------------------------------------------------------
.PHONY: all run bench hard calibrate llm-prompts clean

all: $(GUI_BIN) $(BENCH_BIN)

run: $(GUI_BIN)
	./$(GUI_BIN)

# Opções extras: make bench BENCH_ARGS="--timeout 60" (veja ./bin/teams_bench --help)
bench: $(BENCH_BIN)
	./$(BENCH_BIN) --bench $(BENCH_ARGS)

# Casos difíceis (veja data/hard/README.md). Tempo limite de 60 s por caso; opções extras em HARD_ARGS.
SOLVER    ?= genetic
HARD_ARGS ?=
hard: $(BENCH_BIN)
	@for c in data/hard/case*; do \
		echo "=== $$c"; \
		./$(BENCH_BIN) --run $$c/pattern.txt --company $$c/company.txt --solver $(SOLVER) --timeout 60 $(HARD_ARGS); \
		echo; \
	done

# Opções extras: make calibrate CALIB_ARGS="--budget 100000 --reps 5"
calibrate: $(BENCH_BIN)
	./$(BENCH_BIN) --calibrate $(CALIB_ARGS)

# Mensagens do experimento com LLM da Etapa 4 (veja llm/hard/README.md): para cada caso difícil, uma
# versão sem código (caseN.txt) e uma que libera a LLM para escrever e executar código (caseN_code.txt).
llm-prompts: $(BENCH_BIN)
	@mkdir -p llm/hard/prompts
	@for c in data/hard/case*; do \
		name=$$(basename $$c); \
		./$(BENCH_BIN) --prompt $$c/pattern.txt --company $$c/company.txt > llm/hard/prompts/$$name.txt; \
		./$(BENCH_BIN) --prompt $$c/pattern.txt --company $$c/company.txt --allow-code > llm/hard/prompts/$${name}_code.txt; \
		echo "llm/hard/prompts/$$name.txt e $${name}_code.txt"; \
	done

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

$(GUI_BIN): $(GUI_OBJS) $(GUI_RES) $(CORE_OBJS) $(RAYLIB_LIB)
	@mkdir -p $(@D)
	$(CXX) $(LDFLAGS) -o $@ $(GUI_OBJS) $(GUI_RES) $(CORE_OBJS) $(RAYLIB_LIB) $(LDLIBS)

$(BUILD_DIR)/src/gui/teams_gui.res.o: src/gui/teams_gui.rc
	@mkdir -p $(@D)
	$(WINDRES) -c 65001 -i $< -o $@

# O benchmark não usa a raylib: só o núcleo
$(BENCH_BIN): $(BENCH_OBJS) $(CORE_OBJS)
	@mkdir -p $(@D)
	$(CXX) $(BENCH_LDFLAGS) -o $@ $^

$(RAYLIB_LIB): $(RAYLIB_OBJS)
	$(AR) rcs $@ $^

# No macOS, o GLFW (rglfw.c) precisa ser compilado como Objective-C
ifeq ($(PLATFORM),macos)
$(BUILD_DIR)/raylib/rglfw.o: $(RAYLIB_SRC)/rglfw.c
	@mkdir -p $(@D)
	$(CC) -x objective-c $(RAYLIB_CFLAGS) -c $< -o $@
endif

$(BUILD_DIR)/raylib/%.o: $(RAYLIB_SRC)/%.c
	@mkdir -p $(@D)
	$(CC) $(RAYLIB_CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

# A implementação da raygui é código de terceiros: sem avisos
$(BUILD_DIR)/src/gui/raygui_impl.o: CFLAGS += -w

-include $(GUI_OBJS:.o=.d) $(CORE_OBJS:.o=.d) $(BENCH_OBJS:.o=.d)
