#pragma once

namespace sge {
  class Material {
  public:
    Material() {};
    virtual ~Material() {};

    virtual void init()  = 0;
    virtual void apply() = 0;
  };
} // namespace sge
