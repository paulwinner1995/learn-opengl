#include "render/Renderer.h"
#include "geometry/BufferGeometry.h"
#include "render/Shader.h"
#include "render/ShaderProgram.h"
#include "texture/Texture.h"

#include <string>

Renderer::Renderer(const std::initializer_list<Shader>         &shaders,
                   const std::initializer_list<Texture>        &textures,
                   const std::initializer_list<BufferGeometry> &geometries) {
  program = new ShaderProgram(shaders);

  for (const auto &texture : textures) {
    this->textures.push_back(texture);
  }

  for (const auto &geometry : geometries) {
    this->geometries.push_back(geometry);
  }
}

Renderer::~Renderer() { delete program; }

void Renderer::init() {
  program->apply();
  /* TODO: Move it to texture assignment loop and construct variable name
   * dynamically */
  program->setUniformVariable("tex0", 0);
  program->setUniformVariable("tex1", 1);

  for (auto &geometry : geometries) {
    geometry.init();
  }
}

void Renderer::render() {
  program->apply();

  unsigned int textureUnit = 0;
  for (auto &texture : textures) {
    texture.apply(textureUnit++);
  }

  for (auto &geometry : geometries) {
    geometry.draw();
  }
}
