#pragma once

#include "SGE/Math/Vector.h"
#include "SGE/Primitives/TexCoords.h"

namespace sge {
  class Vertex {
  private:
    const Vector    position;
    const TexCoords texCoords;

  public:
    explicit Vertex(const Vector    &position  = Vector(),
                    const TexCoords &texCoords = TexCoords());
    ~Vertex() = default;

    const Vector    &getPosition() const { return position; }
    const TexCoords &getTexCoords() const { return texCoords; }
  };
} // namespace sge
