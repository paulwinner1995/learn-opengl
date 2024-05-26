#pragma once

#include "SGE/Math/Vector3f.h"
#include "SGE/Texture/UVEntry.h"

namespace sge {
  class Vertex {
  private:
    const Vector3f position;
    const UVEntry  uvEntry;

  public:
    explicit Vertex(const Vector3f &position,
                    const UVEntry  &uvEntry = UVEntry());
    ~Vertex() = default;

    const Vector3f &getPosition() const { return position; }
    const UVEntry  &getUVEntry() const { return uvEntry; }
  };
} // namespace sge
