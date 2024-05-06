#pragma once

namespace sge {
  class TexCoords {
  private:
    const float s; // texture equivalent of Ox axis
    const float t; // texture equivalent of Oy axis
  public:
    explicit TexCoords(float s = 0.0f, float t = 0.0f) : s {s}, t {t} {};
    ~TexCoords() = default;
    float getS() const { return s; }
    float getT() const { return t; }
  };
} // namespace sge
