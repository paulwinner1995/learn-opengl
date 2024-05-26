#include "SGE/Math/Matrix4f.h"

#include "SGE/Math/Vector3f.h"

namespace sge {
  Matrix4f::Matrix4f(float scalar) :
      data {{scalar, 0.0f, 0.0f, 0.0f},
            {0.0f, scalar, 0.0f, 0.0f},
            {0.0f, 0.0f, scalar, 0.0f},
            {0.0f, 0.0f, 0.0f, scalar}} { }

  Matrix4f &Matrix4f::operator*(const sge::Matrix4f &mat) {
    auto A = data;
    auto B = mat.data;

    float temp;

    for (int m = 0; m < M; m++) {
      for (int n = 0; n < N; n++) {

        temp = 0.0f;

        for (int i = 0; i < 4; i++) {
          temp += A[m][i] * B[i][n];
        }

        A[m][n] = temp;
      }
    }

    return *this;
  }

  Matrix4f &Matrix4f::operator=(const sge::Matrix4f &mat) {
    // Self assignment check
    if (this == &mat) {
      return *this;
    }

    auto A = data;
    auto B = mat.data;

    for (int m = 0; m < M; m++) {
      for (int n = 0; n < N; n++) {
        A[m][n] = B[m][n];
      }
    }

    return *this;
  }

  Matrix4f &Matrix4f::operator*=(const sge::Matrix4f &mat) {
    return operator*(mat);
  }

  Matrix4f *Matrix4f::scale(const sge::Vector3f &vec) {
    auto mat = new Matrix4f(1.0f);

    mat->data[0][0] = vec.getX();
    mat->data[1][1] = vec.getY();
    mat->data[2][2] = vec.getZ();
    mat->data[3][3] = 1.0f;

    return mat;
  }

  Matrix4f *Matrix4f::trans(const sge::Vector3f &vec) {
    auto mat = new Matrix4f(1.0f);
    int  col = N - 1;

    mat->data[0][col] = vec.getX();
    mat->data[1][col] = vec.getY();
    mat->data[2][col] = vec.getZ();
    mat->data[3][col] = 1.0f;

    return mat;
  }

  const float *Matrix4f::getPointer() const { return &(data[0][0]); }

  std::ostream &operator<<(std::ostream &os, const Matrix4f &mat) {
    os << "Matrix:" << std::endl;

    for (auto row : mat.data) {
      os << "\t";

      for (unsigned int n = 0; n < Matrix4f::N; n++) {
        os << row[n] << "; ";
      }

      os << std::endl;
    }

    return os;
  }
} // namespace sge
