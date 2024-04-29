#include "SGE/Primitives/Vertex.h"

namespace sge {
  Vertex::Vertex(const Vector &position, const TexCoords &texCoords) :
      position {position},
      texCoords {texCoords} {};

  Vertex::~Vertex() { }
} // namespace sge
