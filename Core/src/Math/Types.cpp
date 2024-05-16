#include "./Matrix.cpp"
#include "./Vector.cpp"
#include "SGE/Math/Matrix.h"
#include "SGE/Math/Vector.h"

namespace sge {
  template class Vector<4, float>;
  template class Matrix<4, 4, float>;
} // namespace sge
