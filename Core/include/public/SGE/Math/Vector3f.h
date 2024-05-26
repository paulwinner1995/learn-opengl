#pragma once

namespace sge {
  class Vector3f {
  private:
    float x, y, z;

  public:
    explicit Vector3f(float x = 0.0f, float y = 0.0f, float z = 0.0f);
    Vector3f(const Vector3f &source) = default;
    ~Vector3f() = default;

    float getX() const { return x; }
    float getY() const { return y; }
    float getZ() const { return z; }
  };
} // namespace sge
