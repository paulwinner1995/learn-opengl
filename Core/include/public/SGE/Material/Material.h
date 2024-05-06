#pragma once

namespace sge {
  class Material {
  public:
    Material()          = default;
    virtual ~Material() = default;

    virtual void init()  = 0;
    virtual void apply() = 0;
  };
} // namespace sge
