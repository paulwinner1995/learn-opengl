#include "SGE/Primitives/Vertex.h"
#include <utility>

namespace sge {
  Vertex::Vertex(Vector4f position, const TexCoords &texCoords) :
      position {std::move(position)},
      texCoords {texCoords} {};
} // namespace sge
