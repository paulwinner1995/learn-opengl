#include "SGE/Scene/Object3D.h"

#include "SGE/Geometry/BufferGeometry.h"
#include "SGE/Material/Material.h"
#include "SGE/Render/Program.h"

#include <iostream>

namespace sge {
  Object3D::Object3D(BufferGeometry &geometry, Material &material) :
      geometry(&geometry),
      material(&material),
      local(1.0f) {
    std::cout << "Object3D::constructor" << std::endl;
    std::cout << local << std::endl;
  }

  Object3D::~Object3D() { std::cout << "Object3D::release" << std::endl; }

  Object3D &Object3D::trans(const sge::Vector3f &vec) {
    auto trans = Matrix4f::trans(vec);

    local *= *trans;

    delete trans;
    return *this;
  }

  Object3D &Object3D::scale(const sge::Vector3f &vec) {
    auto scale = Matrix4f::scale(vec);

    local *= *scale;

    delete scale;
    return *this;
  }

  void Object3D::init() {
    material->init();
    geometry->init();
  }

  void Object3D::draw(Program &program) const {
    program.apply();
    program.setUniformVariable("model", local);
    material->apply(program);
    geometry->draw();
  }
} // namespace sge
