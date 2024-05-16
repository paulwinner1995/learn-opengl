#pragma once

namespace sge {
  class UVEntry {
  private:
    const float u; // texture equivalent of Ox axis
    const float v; // texture equivalent of Oy axis
  public:
    explicit UVEntry(float u = 0.0f, float v = 0.0f);
    UVEntry(const UVEntry &source);
    UVEntry(UVEntry &&source) noexcept;

    ~UVEntry() = default;

    float getU() const { return u; }
    float getV() const { return v; }
  };
} // namespace sge
