#pragma once

#include "SGE/Math/Vector.h"
#include "SGE/Texture/UVEntry.h"

namespace sge {
  class Vertex {
  private:
    const Vector4f  position;
    const UVEntry   uvEntry;

  public:
    explicit Vertex(Vector4f         position,
                    UVEntry uvEntry = UVEntry());
    ~Vertex() = default;

    const Vector4f  &getPosition() const { return position; }
    const UVEntry   &getUVEntry() const { return uvEntry; }
  };
} // namespace sge
