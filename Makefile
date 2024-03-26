BIN := bin
OBJ := obj
SRC := src/glad.c src/*.cpp

INCLUDE := /usr/local/include
LIBRARY := /usr/local/lib

COMPILER       := /usr/bin/clang++
COMPILER_FLAGS := -std=c++17 -g
LD_FLAGS       := -Wl, -rpath $(LIBRARY)

EXECUTABLE := $(BIN)/main

all: clean folders build run
run:
	./$(EXECUTABLE)
build:
	$(COMPILER) $(COMPILER_FLAGS) $(LD_FLAGS) -I./src/Include -I$(INCLUDE) -L$(LIBRARY) $(SRC) $(LIBRARY)/libglfw.3.dylib -o $(EXECUTABLE)
clean: 
	-rm -R $(BIN) $(OBJ)
# Create output folders if not exist
folders:
	mkdir -p $(OBJ) $(BIN)
