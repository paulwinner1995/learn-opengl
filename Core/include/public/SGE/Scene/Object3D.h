#pragma once

#include "SGE/Math/Matrix4f.h"
#include "SGE/Math/Vector3f.h"

namespace sge {
  class BufferGeometry;
  class Material;
  class Program;

  class Object3D {
  private:
    BufferGeometry *geometry;
    Material       *material;

    Matrix4f local;

  public:
    Object3D(BufferGeometry &geometry, Material &material);
    virtual ~Object3D();

    void init();
    void draw(Program &program) const;

    Object3D &scale(const Vector3f &vec);
    Object3D &trans(const Vector3f &vec);
  };
} // namespace sge
