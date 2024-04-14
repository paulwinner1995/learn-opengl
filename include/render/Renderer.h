#ifndef __RENDERER_H__
#define __RENDERER_H__

#include <initializer_list>
#include <vector>

class BufferGeometry;
class Shader;
class ShaderProgram;
class Texture;

class Renderer {
private:
  ShaderProgram *mpProgram;

  std::vector<Texture>        mTextures;
  std::vector<BufferGeometry> mGeometries;

public:
  Renderer(const std::initializer_list<Shader>         &shaders,
           const std::initializer_list<Texture>        &textures,
           const std::initializer_list<BufferGeometry> &geometries);
  ~Renderer();

  void init();
  void render();
};

#endif
