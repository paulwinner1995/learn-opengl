#pragma once

#include "math/Vector.h"
#include "primitives/TexCoords.h"

class Vertex {
private:
  const Vector    position;
  const TexCoords texCoords;

public:
  Vertex(const Vector    &position  = Vector(),
         const TexCoords &texCoords = TexCoords());
  ~Vertex();
  const Vector    &getPosition() const { return position; }
  const TexCoords &getTexCoords() const { return texCoords; }
};
