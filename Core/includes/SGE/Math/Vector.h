#pragma once

namespace sge {
  class Vector {
  private:
    float x, y, z;

  public:
    Vector(float x = 0.0f, float y = 0.0f, float z = 0.0f);
    ~Vector() {};

    float getX() const { return x; }
    float getY() const { return y; }
    float getZ() const { return z; }
  };
} // namespace sge
