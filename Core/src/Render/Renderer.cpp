#include "SGE/Render/Renderer.h"

#include "SGE/Geometry/BufferGeometry.h"
#include "SGE/Render/Shader.h"
#include "SGE/Render/ShaderProgram.h"
#include "SGE/Texture/Texture.h"

#include <glad/glad.h>
#include <string>

namespace sge {
  Renderer::Renderer(const Shades &shaders, const Textures &textures,
                     const Geometries &geometries) :
      mixParam {0.2f} {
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
    mixParam += step;

    if (mixParam > 1.0f) {
      mixParam = 1.0f;
    }

    if (mixParam < 0.0f) {
      mixParam = 0.0f;
    }
  }

  void Renderer::clearColorBuffer() { glClear(GL_COLOR_BUFFER_BIT); }

  void Renderer::setClearColor(float r, float g, float b, float a) {
    glClearColor(r, g, b, a);
  }
} // namespace sge
