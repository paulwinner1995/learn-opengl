#pragma once

namespace sge {
  class Object3D;

  class Renderer {
  public:
    Renderer();
    Renderer(const Renderer &src) = delete;
    Renderer(Renderer &&src)      = delete;
    ~Renderer();

    void render(const Object3D &object);
    void clearColorBuffer();

    void setClearColor(float r, float g, float b, float a);
  };
} // namespace sge
