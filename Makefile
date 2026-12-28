CXX ?= g++
CXXFLAGS ?= -O3 -DNDEBUG -march=native -std=c++17 -Wall -Wextra -Wpedantic
BLOCK ?= 32
TARGET := build/matmul_bench

.PHONY: all clean
all: $(TARGET)

$(TARGET): src/main.cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -DBLOCK_SIZE=$(BLOCK) $< -o $@

clean:
	rm -rf build
