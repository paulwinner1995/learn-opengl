#include "SGE/Math/Matrix.h"

#include "SGE/Math/Vector.h"

namespace sge {
  template <unsigned int M, unsigned int N, class T> Matrix<M, N, T>::Matrix() {
    data = new T[M * N];
  }

  template <unsigned int M, unsigned int N, class T>
  Matrix<M, N, T>::Matrix(T value) : Matrix() {
    // Filling out main diagonal
    for (int i = 0; i < M; i++) {
      data[i * N + i] = value;
    }
  }

  template <unsigned int M, unsigned int N, class T>
  Matrix<M, N, T>::Matrix(const std::initializer_list<T> &values) : Matrix() {
    // TODO: Validate params
    unsigned int i = 0;

    for (auto &value : values) {
      data[i++] = value;
    }
  }

  template <unsigned int M, unsigned int N, class T>
  Matrix<M, N, T>::~Matrix() {
    delete[] data;
  }

  template <unsigned int M, unsigned int N, class T>
  T Matrix<M, N, T>::get(unsigned int m, unsigned int n) const {
    // TODO: Validate params
    return data[m * N + n];
  }

  template <unsigned int M, unsigned int N, class T>
  void Matrix<M, N, T>::set(unsigned int m, unsigned int n, T value) {
    // TODO: Validate params
    data[m * N + n] = value;
  }

  template <unsigned int M, unsigned int N, class T>
  const T *Matrix<M, N, T>::getRef() const {
    return data;
  }

  template <unsigned int M, unsigned int N, class T>
  Matrix<M, N, T> &Matrix<M, N, T>::trans(const Vector<N, T> &vec) {
    for (unsigned int n = 0; n < N; n++) {
      data[N * n + (N - 1)] = vec.get(n);
    }

    return *this;
  }

  template <unsigned int M, unsigned int N, class T>
  Matrix<M, N, T> &Matrix<M, N, T>::scale(const Vector<N, T> &vec) {
    for (unsigned int n = 0; n < N; n++) {
      data[N * n + n] = vec.get(n);
    }

    return *this;
  }

  template <unsigned int M, unsigned int N, class T>
  Matrix<M, N, T> &Matrix<M, N, T>::operator*(const T &value) {
    for (unsigned int i = 0; i < (M * N); i++) {
      data[i] *= value;
    }
    return *this;
  }

  template <unsigned int M, unsigned int N, class T>
  Matrix<M, N, T> &Matrix<M, N, T>::operator*(const Vector<N, T> &vec) {
    return *this;
  }
} // namespace sge
