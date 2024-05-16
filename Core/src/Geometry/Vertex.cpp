#include "SGE/Geometry/Vertex.h"

#include <utility>

namespace sge {
  Vertex::Vertex(Vector4f position, UVEntry uvEntry) :
      position {std::move(position)},
      uvEntry {std::move(uvEntry)} { }
} // namespace sge
