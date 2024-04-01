BIN_DIR := bin
OBJ_DIR := obj
SRC_DIR := src
HEADERS := include
INCLUDE := /usr/local/include $(HEADERS)
LIBRARY := /usr/local/lib
#
EXEC    := $(BIN_DIR)/main
DEPS    := $(LIBRARY)/libglfw.3.dylib
MODULES := primitives shaders shapes
OBJECTS := $(OBJ_DIR)/glad.o \
  $(OBJ_DIR)/main.o\
  $(OBJ_DIR)/primitives/Vertex.o \
  $(OBJ_DIR)/shaders/Shader.o \
  $(OBJ_DIR)/shaders/ShaderProgram.o \
  $(OBJ_DIR)/shapes/Shape.o \
  $(OBJ_DIR)/shapes/Triangle.o \
  $(OBJ_DIR)/shapes/Rectangle.o 
#
CXX_FLAGS := -std=c++17 -g
CXX_FLAGS += $(addprefix -I, $(INCLUDE))
#
run: build
	./$(EXEC)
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
clean: 
	-rm -R $(BIN_DIR) $(OBJ_DIR)
#
$(OBJ_DIR)/glad.o: $(SRC_DIR)/glad.c
	$(CC) -c $< -o $@
#
$(OBJ_DIR)/main.o: $(SRC_DIR)/main.cpp \
  $(HEADERS)/primitives/Vertex.h \
  $(HEADERS)/shaders/Shader.h \
  $(HEADERS)/shaders/ShaderProgram.h \
  $(HEADERS)/shapes/Triangle.h \
  $(HEADERS)/shapes/Rectangle.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/primitives/Vertex.o: $(SRC_DIR)/primitives/Vertex.cpp \
  $(HEADERS)/primitives/Vertex.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/shaders/Shader.o: $(SRC_DIR)/shaders/Shader.cpp \
  $(HEADERS)/shaders/Shader.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/shaders/ShaderProgram.o: $(SRC_DIR)/shaders/ShaderProgram.cpp \
  $(HEADERS)/shaders/ShaderProgram.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/shapes/Shape.o: $(SRC_DIR)/shapes/Shape.cpp \
  $(HEADERS)/shapes/Shape.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/shapes/Triangle.o: $(SRC_DIR)/shapes/Triangle.cpp \
  $(HEADERS)/shapes/Shape.h \
  $(HEADERS)/shapes/Triangle.h \
  $(HEADERS)/primitives/Vertex.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/shapes/Rectangle.o: $(SRC_DIR)/shapes/Rectangle.cpp \
  $(HEADERS)/shapes/Rectangle.h \
  $(HEADERS)/shapes/Shape.h \
  $(HEADERS)/primitives/Vertex.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
