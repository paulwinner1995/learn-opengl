#pragma once

#include <initializer_list>

namespace sge {
  template <unsigned int N, class T>
  class Vector {
  private:
    T *data;
    Vector();
  public:
    Vector(const std::initializer_list<T> &values);
    Vector(Vector<N, T> && src) noexcept;
    ~Vector();

    T get(unsigned int n) const;
  };

  using Vector4f = Vector<4, float>;
} // namespace sge
