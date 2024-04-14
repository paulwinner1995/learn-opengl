#include "render/Renderer.h"
#include "geometry/BufferGeometry.h"
#include "render/Shader.h"
#include "render/ShaderProgram.h"
#include "texture/Texture.h"

#include <string>

Renderer::Renderer(const std::initializer_list<Shader>         &shaders,
                   const std::initializer_list<Texture>        &textures,
                   const std::initializer_list<BufferGeometry> &geometries) {
  mpProgram = new ShaderProgram(shaders);

  for (const auto &texture : textures) {
    mTextures.push_back(texture);
  }

  for (const auto &geometry : geometries) {
    mGeometries.push_back(geometry);
  }
}

Renderer::~Renderer() { delete mpProgram; }

void Renderer::init() {
  mpProgram->apply();
  /* TODO: Move it to texture assignment loop and construct variable name
   * dynamically */
  mpProgram->setUniformVariable("tex0", 0);
  mpProgram->setUniformVariable("tex1", 1);

  for (auto &geometry : mGeometries) {
    geometry.init();
  }
}

void Renderer::render() {
  mpProgram->apply();

  unsigned int textureUnit = 0;
  for (auto &texture : mTextures) {
    texture.apply(textureUnit++);
  }

  for (auto &geometry : mGeometries) {
    geometry.draw();
  }
}
