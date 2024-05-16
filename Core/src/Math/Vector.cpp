#include "SGE/Math/Vector.h"

#include <iostream>

namespace sge {
  template <unsigned int N, class T> Vector<N, T>::Vector() { data = new T[N]; }

  template <unsigned int N, class T>
  Vector<N, T>::Vector(const std::initializer_list<T> &values) : Vector() {
    // TODO: Validate params
    unsigned int i = 0;
    for (auto &value : values) {
      data[i++] = value;
    }
  }

  template <unsigned int N, class T>
  Vector<N, T>::Vector(Vector<N, T> &&src) noexcept {
    std::cout << "Vector::move" << std::endl;
    data     = src.data;
    src.data = nullptr;
  }

  template <unsigned int N, class T> Vector<N, T>::~Vector() {
    std::cout << "Vector::release" << std::endl;
    delete[] data;
  }

  template <unsigned int N, class T> T Vector<N, T>::get(unsigned int n) const {
    // TODO: Validate params
    return data[n];
  }
} // namespace sge
