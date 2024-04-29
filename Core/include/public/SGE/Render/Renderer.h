#pragma once

#include <initializer_list>
#include <vector>

namespace sge {
  class BufferGeometry;
  class Shader;
  class ShaderProgram;
  class Texture;

  using Shades     = std::initializer_list<Shader>;
  using Textures   = std::initializer_list<Texture>;
  using Geometries = std::initializer_list<BufferGeometry>;

  class Renderer {
  private:
    ShaderProgram              *program;
    std::vector<Texture>        textures;
    std::vector<BufferGeometry> geometries;
    float                       mixParam;

  public:
    Renderer(const Shades &shaders, const Textures &textures,
             const Geometries &geometries);
    ~Renderer();

    void init();
    void render();
    void updateMixParam(float step);
    void clearColorBuffer();

    void setClearColor(float r, float g, float b, float a);
  };
} // namespace sge
