CXX ?= g++
CXXFLAGS ?= -std=c++20 -O3 -march=native -Wall -Wextra
all: build/core
build/%: src/%.cpp src/core.hpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@

build/lrat-check: third_party/drat-trim/lrat-check.c
	mkdir -p build
	$(CC) -O2 $< -o $@
build/drat-trim: third_party/drat-trim/drat-trim.c
	mkdir -p build
	$(CC) -O2 $< -o $@
.PHONY: external
external: build/lrat-check build/drat-trim
	@set -e; for d in results/hit48 results/bean47 results/test2 results/test3 results/test4; do \
	  echo "$$d"; \
	  build/lrat-check "$$d/alternative.cnf" "$$d/unique.lrat" | grep '^c VERIFIED$$'; \
	  build/drat-trim "$$d/alternative.cnf" "$$d/unique.drat" | tr '\r' '\n' | grep 's VERIFIED'; \
	done
