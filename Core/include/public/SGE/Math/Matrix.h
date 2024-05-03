#pragma once

#include <initializer_list>
#include <iostream>

namespace sge {
  /*
   * N - columns
   * M - rows
   * T - data type
   */
  template <unsigned int N, unsigned int M, class T> class Matrix {
  private:
    T *data;

  public:
    Matrix();
    Matrix(T value);
    Matrix(const std::initializer_list<T> &values);
    ~Matrix();

    T    get(unsigned int m, unsigned int n) const;
    void set(unsigned int m, unsigned int n, T value);

    // TODO: Figure out how to move it to separate file
    friend std::ostream &operator<<(std::ostream          &os,
                                    const Matrix<N, M, T> &mat) {
      os << "Matrix:" << std::endl;

      for (int m = 0; m < M; ++m) {
        os << "\t";

        for (int n = 0; n < N; ++n) {
          os << mat.data[m * N + n] << "; ";
        }

        os << std::endl;
      }

      return os;
    }
  };

  using Matrix4f = Matrix<4, 4, float>;
} // namespace sge
