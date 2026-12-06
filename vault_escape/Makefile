CXX ?= g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O1 -Isrc/core -Isrc/core/levels -Isrc/gui

ifeq ($(OS),Windows_NT)
CXX := C:/raylib/w64devkit/bin/g++.exe
EXEEXT := .exe
RAYLIB_DIR ?= C:/raylib/raylib/src
GAME_CPPFLAGS := -I$(RAYLIB_DIR)
GAME_LDFLAGS := -L$(RAYLIB_DIR) -static -static-libgcc -static-libstdc++
GAME_LIBS := -lraylib -lopengl32 -lgdi32 -lwinmm
RUN_TESTS = powershell -NoProfile -Command "$$failed=0; foreach ($$t in '$(TEST_BINS)'.Split(' ')) { & (Join-Path (Get-Location) $$t) '--log=build/test_log.txt'; if ($$LASTEXITCODE -ne 0) { $$failed=1 } }; exit $$failed"
RESET_LOG = powershell -NoProfile -Command "if (Test-Path 'build/test_log.txt') { Remove-Item 'build/test_log.txt' }"
MAKE_BUILD_DIR = if not exist build mkdir build
CLEAN_BUILD = if exist build rmdir /S /Q build
RUN_GAME = ./vault_escape.exe
CLEAN_GAME = if exist vault_escape.exe del /Q vault_escape.exe
RUN_EVIDENCE = cmd /C "build\trace_runner.exe > docs\EXECUTION_EVIDENCE.md"
else
EXEEXT :=
RAYLIB_DIR ?= /usr/local
GAME_CPPFLAGS := -I$(RAYLIB_DIR)/include
GAME_LDFLAGS := -L$(RAYLIB_DIR)/lib
GAME_LIBS := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
RUN_TESTS = set -e; for test in $(TEST_BINS); do ./$$test --log=build/test_log.txt; done
RESET_LOG = rm -f build/test_log.txt
MAKE_BUILD_DIR = mkdir -p build
CLEAN_BUILD = rm -rf build
RUN_GAME = ./vault_escape
CLEAN_GAME = rm -f vault_escape
RUN_EVIDENCE = ./build/trace_runner > docs/EXECUTION_EVIDENCE.md
endif

CORE_SOURCES := $(wildcard src/core/*.cpp)
LEVEL_SOURCES := $(wildcard src/core/levels/*.cpp)
ALL_SOURCES := $(CORE_SOURCES) $(LEVEL_SOURCES)
TEST_SOURCES := tests/test_avl.cpp tests/test_containers.cpp tests/test_traversal.cpp tests/test_paths.cpp \
	tests/test_mst.cpp tests/test_order.cpp tests/test_cuts.cpp tests/test_flow.cpp \
	tests/test_validator.cpp tests/test_random.cpp tests/test_campaign_a.cpp \
	tests/test_score.cpp tests/test_levels.cpp tests/test_bots.cpp
TEST_BINS := $(patsubst tests/test_%.cpp,build/test_%$(EXEEXT),$(TEST_SOURCES))
TRACE_RUNNER := build/trace_runner$(EXEEXT)
GAME_TARGET := vault_escape$(EXEEXT)
GUI_SOURCES := $(wildcard src/gui/*.cpp)
GAME_SOURCES := $(GUI_SOURCES) $(ALL_SOURCES)

.DEFAULT_GOAL := game

.PHONY: all game run test evidence report clean

all: game

game: $(GAME_TARGET)

$(GAME_TARGET): $(GAME_SOURCES)
	$(CXX) $(CXXFLAGS) $(GAME_CPPFLAGS) $(GAME_SOURCES) \
		$(GAME_LDFLAGS) -o $@ $(GAME_LIBS)

run: game
	$(RUN_GAME)

build:
	$(MAKE_BUILD_DIR)

build/test_%$(EXEEXT): tests/test_%.cpp $(ALL_SOURCES) | build
	$(CXX) $(CXXFLAGS) $< $(ALL_SOURCES) -o $@

$(TRACE_RUNNER): tools/trace_runner.cpp $(ALL_SOURCES) | build
	$(CXX) $(CXXFLAGS) $< $(ALL_SOURCES) -o $@

test: $(TEST_BINS)
	$(RESET_LOG)
	$(RUN_TESTS)

evidence: $(TRACE_RUNNER)
	$(RUN_EVIDENCE)

report: test
	python tools/make_test_report.py --output docs/TEST_REPORT.md build/test_log.txt

clean:
	$(CLEAN_BUILD)
	$(CLEAN_GAME)
