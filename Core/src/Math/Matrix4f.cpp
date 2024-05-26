#include "SGE/Math/Matrix4f.h"

#include "SGE/Math/Vector3f.h"

namespace sge {
  Matrix4f::Matrix4f(float scalar) {
    for (int i = 0; i < M; i++) {
      data[i][i] = scalar;
    }
    //    data[0][0] = scalar;
    //    data[1][1] = scalar;
    //    data[2][2] = scalar;
    //    data[3][3] = scalar;
  }

  Matrix4f &Matrix4f::scale(const sge::Vector3f &vec) {
    unsigned int m = 0, n = 0;

    data[m][n]     = vec.getX();
    data[++m][++n] = vec.getY();
    data[++m][++n] = vec.getZ();
    data[++m][++n] = 1.0f;

    return *this;
  }

  Matrix4f &Matrix4f::trans(const sge::Vector3f &vec) {
    unsigned int m = 0, n = N - 1;

    data[m][n]   = vec.getX();
    data[++m][n] = vec.getY();
    data[++m][n] = vec.getZ();
    data[++m][n] = 1.0f;

    return *this;
  }

  const float *Matrix4f::getPointer() const { return &(data[0][0]); }

  std::ostream &operator<<(std::ostream &os, const Matrix4f &mat) {
    os << "Matrix:" << std::endl;

    for (auto row : mat.data) {
      for (unsigned int n = 0; n < Matrix4f::N; n++) {
        os << "\t" << row[n] << ";";
      }

      os << std::endl;
    }

    return os;
  }
} // namespace sge
