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
MODULES := application file geometry lib math primitives render texture
OBJECTS := $(OBJ_DIR)/lib/glad.o \
  $(OBJ_DIR)/lib/std_image.o \
  $(OBJ_DIR)/main.o \
  $(OBJ_DIR)/geometry/BufferGeometry.o \
  $(OBJ_DIR)/math/Vector.o \
  $(OBJ_DIR)/primitives/Vertex.o \
  $(OBJ_DIR)/render/Shader.o \
  $(OBJ_DIR)/render/ShaderProgram.o \
  $(OBJ_DIR)/render/Renderer.o \
  $(OBJ_DIR)/texture/Texture.o \
  $(OBJ_DIR)/application/Application.o \
  $(OBJ_DIR)/application/Button.o \
  $(OBJ_DIR)/application/CloseWindow.o \
  $(OBJ_DIR)/file/loader.o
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
  $(HEADERS)/application/Application.h \
  $(HEADERS)/geometry/BufferGeometry.h \
  $(HEADERS)/math/Vector.h \
  $(HEADERS)/primitives/Vertex.h \
  $(HEADERS)/primitives/TexCoords.h \
  $(HEADERS)/render/Shader.h \
  $(HEADERS)/render/Renderer.h \
  $(HEADERS)/texture/Texture.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/primitives/Vertex.o: $(SRC_DIR)/primitives/Vertex.cpp \
  $(HEADERS)/primitives/Vertex.h \
  $(HEADERS)/primitives/TexCoords.h \
  $(HEADERS)/math/Vector.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/render/Shader.o: $(SRC_DIR)/render/Shader.cpp \
  $(HEADERS)/render/Shader.h \
  $(HEADERS)/file/loader.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/render/ShaderProgram.o: $(SRC_DIR)/render/ShaderProgram.cpp \
  $(HEADERS)/render/ShaderProgram.h \
  $(HEADERS)/render/Shader.h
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
#
$(OBJ_DIR)/application/Application.o: $(SRC_DIR)/application/Application.cpp \
  $(HEADERS)/application/Application.h \
  $(HEADERS)/application/Button.h \
  $(HEADERS)/application/CloseWindow.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/application/Button.o: $(SRC_DIR)/application/Button.cpp \
  $(HEADERS)/application/Button.h \
  $(HEADERS)/application/Command.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/application/CloseWindow.o: $(SRC_DIR)/application/CloseWindow.cpp \
  $(HEADERS)/application/CloseWindow.h \
  $(HEADERS)/application/Command.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/file/loader.o: $(SRC_DIR)/file/loader.cpp \
  $(HEADERS)/file/loader.h
	$(CXX) $(CXX_FLAGS) -c $< -o $@
#
$(OBJ_DIR)/render/Renderer.o: $(SRC_DIR)/render/Renderer.cpp \
  $(HEADERS)/render/Renderer.h \
  $(HEADERS)/render/Shader.h \
  $(HEADERS)/render/ShaderProgram.h \
  $(HEADERS)/geometry/BufferGeometry.h \
  $(HEADERS)/texture/Texture.h 
	$(CXX) $(CXX_FLAGS) -c $< -o $@
