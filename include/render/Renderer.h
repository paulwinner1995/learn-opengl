#pragma once

#include <initializer_list>
#include <vector>

class BufferGeometry;
class Shader;
class ShaderProgram;
class Texture;

class Renderer {
private:
  ShaderProgram              *program;
  std::vector<Texture>        textures;
  std::vector<BufferGeometry> geometries;

public:
  Renderer(const std::initializer_list<Shader>         &shaders,
           const std::initializer_list<Texture>        &textures,
           const std::initializer_list<BufferGeometry> &geometries);
  ~Renderer();

  void init();
  void render();
};
