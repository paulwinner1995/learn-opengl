#include "SGE/Scene/Object3D.h"

#include "SGE/Geometry/BufferGeometry.h"
#include "SGE/Material/Material.h"

#include <iostream>

namespace sge {
  Object3D::Object3D(BufferGeometry &geometry, Material &material) :
      geometry(&geometry),
      material(&material) {
    std::cout << "Object3D::constructor" << std::endl;
  }

  Object3D::~Object3D() {
    std::cout << "Object3D::release" << std::endl;
  }

  void Object3D::init() {
    material->init();
    geometry->init();
  }

  void Object3D::draw() const {
    material->apply();
    geometry->draw();
  }
} // namespace sge
