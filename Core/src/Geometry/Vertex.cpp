#include "SGE/Geometry/Vertex.h"

namespace sge {
  Vertex::Vertex(const Vector3f &position, const UVEntry &uvEntry) :
      position {position},
      uvEntry {uvEntry} { }
} // namespace sge
