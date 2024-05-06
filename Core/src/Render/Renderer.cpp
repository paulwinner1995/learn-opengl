#include "SGE/Render/Renderer.h"

#include "SGE/Scene/Object3D.h"

#include <glad/glad.h>

namespace sge {
  Renderer::Renderer() = default;

  Renderer::~Renderer() = default;

  void Renderer::render(const Object3D &object) { object.draw(); }

  void Renderer::clearColorBuffer() { glClear(GL_COLOR_BUFFER_BIT); }

  void Renderer::setClearColor(float r, float g, float b, float a) {
    glClearColor(r, g, b, a);
  }
} // namespace sge
