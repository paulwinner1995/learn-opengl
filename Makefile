BIN := bin
OBJ := obj
SRC := src/glad.c src/*.cpp

INCLUDE := /usr/local/include ./include
LIBRARY := /usr/local/lib

CXX       := /usr/bin/clang++
CXX_FLAGS := -std=c++17 -g
CXX_FLAGS += $(addprefix -I, $(INCLUDE))
CXX_FLAGS += $(addprefix -L, $(LIBRARY))

LD_FLAGS := -Wl, -rpath $(LIBRARY)

EXECUTABLE := $(BIN)/main

all: clean folders build run
run:
	./$(EXECUTABLE)
build:
	$(CXX) $(CXX_FLAGS) $(LD_FLAGS) $(SRC) $(LIBRARY)/libglfw.3.dylib -o $(EXECUTABLE)
clean: 
	-rm -R $(BIN) $(OBJ)
# Create output folders if not exist
folders:
	mkdir -p $(OBJ) $(BIN)
