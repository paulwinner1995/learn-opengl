#pragma once

namespace sge {
  class BufferGeometry;
  class Material;

  class Object3D {
  private:
    BufferGeometry *geometry;
    Material       *material;

  public:
    Object3D(BufferGeometry &geometry, Material &material);
    virtual ~Object3D();

    void init();
    void draw() const;
  };
} // namespace sge
