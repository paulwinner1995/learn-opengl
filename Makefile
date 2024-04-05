BIN_DIR := bin
LIB_DIR := lib
OBJ_DIR := obj
SRC_DIR := src
LIB_SRC := $(LIB_DIR)/source
HEADERS := include
INCLUDE := /usr/local/include $(LIB_DIR)/include $(HEADERS)
LIBRARY := /usr/local/lib
#
EXEC    := $(BIN_DIR)/main
DEPS    := $(LIBRARY)/libglfw.3.dylib
MODULES := geometry lib math primitives shaders texture
OBJECTS := $(OBJ_DIR)/lib/glad.o \
  $(OBJ_DIR)/lib/std_image.o \
  $(OBJ_DIR)/main.o \
  $(OBJ_DIR)/geometry/BufferGeometry.o \
  $(OBJ_DIR)/math/Vector.o \
  $(OBJ_DIR)/primitives/Vertex.o \
  $(OBJ_DIR)/shaders/Shader.o \
  $(OBJ_DIR)/shaders/ShaderProgram.o \
  $(OBJ_DIR)/texture/Texture.o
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
$(OBJ_DIR)/lib/glad.o: $(LIB_SRC)/glad/glad.c
	$(CC) -c $< -o $@
#
$(OBJ_DIR)/lib/std_image.o: $(LIB_SRC)/stb/stb_image.cpp \
  $(LIB_DIR)/include/stb/stb_image.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/main.o: $(SRC_DIR)/main.cpp \
  $(HEADERS)/geometry/BufferGeometry.h \
  $(HEADERS)/math/Vector.h \
  $(HEADERS)/primitives/Vertex.h \
  $(HEADERS)/primitives/TexCoords.h \
  $(HEADERS)/shaders/Shader.h \
  $(HEADERS)/shaders/ShaderProgram.h \
  $(HEADERS)/texture/Texture.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/primitives/Vertex.o: $(SRC_DIR)/primitives/Vertex.cpp \
  $(HEADERS)/primitives/Vertex.h \
  $(HEADERS)/primitives/TexCoords.h \
  $(HEADERS)/math/Vector.h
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
$(OBJ_DIR)/geometry/BufferGeometry.o: $(SRC_DIR)/geometry/BufferGeometry.cpp \
  $(HEADERS)/geometry/BufferGeometry.h \
  $(HEADERS)/primitives/Vertex.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/math/Vector.o: $(SRC_DIR)/math/Vector.cpp \
  $(HEADERS)/math/Vector.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/texture/Texture.o: $(SRC_DIR)/texture/Texture.cpp \
  $(HEADERS)/texture/Texture.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
