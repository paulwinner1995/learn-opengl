#pragma once

#include <iostream>

namespace sge {
  class Vector3f;

  class Matrix4f {
  private:
    /**
     * Number of rows
     */
    static const unsigned int M = 4;
    /**
     * Number of columns
     */
    static const unsigned int N = 4;

    float data[M][N];

  public:
    explicit Matrix4f(float scalar = 1.0f);
    ~Matrix4f() = default;

    Matrix4f    &operator*(const Matrix4f &mat);
    Matrix4f    &operator=(const Matrix4f &mat);
    Matrix4f    &operator*=(const Matrix4f &mat);

    const float *getPointer() const;

    static Matrix4f *scale(const Vector3f &vec);
    static Matrix4f *trans(const Vector3f &vec);

    friend std::ostream &operator<<(std::ostream &os, const Matrix4f &mat);
  };
} // namespace sge
