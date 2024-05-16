#pragma once

#include <initializer_list>
#include <iostream>

namespace sge {
  template <unsigned int N, class T> class Vector;
  /*
   * M - rows
   * N - columns
   * T - data type
   */
  template <unsigned int M, unsigned int N, class T> class Matrix {
  private:
    T *data;

  public:
    Matrix();
    explicit Matrix(T value);
    Matrix(const std::initializer_list<T> &values);
    ~Matrix();

    T    get(unsigned int m, unsigned int n) const;
    void set(unsigned int m, unsigned int n, T value);

    const T *getRef() const;

    Matrix<M, N, T> &trans(const Vector<N, T> &vec);
    Matrix<M, N, T> &scale(const Vector<N, T> &vec);

    Matrix<M, N, T> &operator*(const T &value);
    Matrix<M, N, T> &operator*(const Vector<N, T> &vec);

    // TODO: Figure out how to move it to separate file
    friend std::ostream &operator<<(std::ostream          &os,
                                    const Matrix<M, N, T> &mat) {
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
