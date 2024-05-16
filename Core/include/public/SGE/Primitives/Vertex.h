#pragma once

#include "SGE/Math/Vector.h"
#include "SGE/Primitives/TexCoords.h"

namespace sge {
  class Vertex {
  private:
    const Vector4f  position;
    const TexCoords texCoords;

  public:
    explicit Vertex(Vector4f         position,
                    const TexCoords &texCoords = TexCoords());
    ~Vertex() = default;

    const Vector4f  &getPosition() const { return position; }
    const TexCoords &getTexCoords() const { return texCoords; }
  };
} // namespace sge
