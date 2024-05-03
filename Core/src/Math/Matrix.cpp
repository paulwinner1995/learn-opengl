#include "SGE/Math/Matrix.h"

namespace sge {
  template <unsigned int N, unsigned int M, class T>
  Matrix<N, M, T>::Matrix() {
    data = new T[N * M];
  }

  template <unsigned int N, unsigned int M, class T>
  Matrix<N, M, T>::Matrix(T value) : Matrix() {
    // Filling out main diagonal
    for (int i = 0; i < M; i++) {
      data[i * N + i] = value;
    }
  }

  template <unsigned int N, unsigned int M, class T>
  Matrix<N, M, T>::Matrix(const std::initializer_list<T> &values) : Matrix() {
    // TODO: Validate params
    unsigned int i = 0;

    for (auto &value : values) {
      data[i++] = value;
    }
  }

  template <unsigned int N, unsigned int M, class T>
  Matrix<N, M, T>::~Matrix() {
    delete[] data;
  }

  template <unsigned int N, unsigned int M, class T>
  T Matrix<N, M, T>::get(unsigned int m, unsigned int n) const {
    // TODO: Validate params
    return data[m * N + n];
  }

  template <unsigned int N, unsigned int M, class T>
  void Matrix<N, M, T>::set(unsigned int m, unsigned int n, T value) {
    // TODO: Validate params
    data[m * N + n] = value;
  }
} // namespace sge
