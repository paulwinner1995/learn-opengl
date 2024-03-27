BIN_DIR := bin
OBJ_DIR := obj
SRC_DIR := src
HEADERS := include
INCLUDE := /usr/local/include $(HEADERS)
LIBRARY := /usr/local/lib
#
EXEC    := $(BIN_DIR)/main
DEPS    := $(LIBRARY)/libglfw.3.dylib
MODULES := shaders
OBJECTS := $(OBJ_DIR)/glad.o \
  $(OBJ_DIR)/main.o\
  $(OBJ_DIR)/shaders/Shader.o \
  $(OBJ_DIR)/shaders/ShaderProgram.o
#
CXX_FLAGS := -std=c++17 -g
CXX_FLAGS += $(addprefix -I, $(INCLUDE))
#
all: clean dirs build run
#
run: build
	./$(EXEC)
#
clean: 
	-rm -R $(BIN_DIR) $(OBJ_DIR)
#
build: dirs compile linkage
#
compile: dirs $(OBJECTS)
#
linkage: compile
	$(CXX) -Wl, -rpath $(LIBRARY) -o $(EXEC) $(OBJECTS) $(DEPS)
#
dirs:
	mkdir -p $(BIN_DIR) $(addprefix $(OBJ_DIR)/, $(MODULES)) 
#
$(OBJ_DIR)/glad.o: $(SRC_DIR)/glad.c
	$(CC) -c $< -o $@
#
$(OBJ_DIR)/main.o: $(SRC_DIR)/main.cpp \
  $(HEADERS)/shaders/Shader.h \
  $(HEADERS)/shaders/ShaderProgram.h 
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/shaders/Shader.o: $(SRC_DIR)/shaders/Shader.cpp \
  $(HEADERS)/shaders/Shader.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/shaders/ShaderProgram.o: $(SRC_DIR)/shaders/ShaderProgram.cpp \
  $(HEADERS)/shaders/ShaderProgram.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
