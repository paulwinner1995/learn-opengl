#include "render/Renderer.h"
#include "geometry/BufferGeometry.h"
#include "render/Shader.h"
#include "render/ShaderProgram.h"
#include "texture/Texture.h"

#include <string>

Renderer::Renderer(const Shades &shaders, const Textures &textures,
                   const Geometries &geometries) : mixParam{0.2f} {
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
  program->setUniformVariable("mixParam", mixParam);

  unsigned int textureUnit = 0;
  for (auto &texture : textures) {
    texture.apply(textureUnit++);
  }

  for (auto &geometry : geometries) {
    geometry.draw();
  }
}

void Renderer::updateMixParam(float step) {
  mixParam +=step;

  if (mixParam > 1.0f) mixParam = 1.0f;
  if (mixParam < 0.0f) mixParam = 0.0f;
}
