#pragma once

namespace sge {
  class Program;

  class Material {
  public:
    Material()          = default;
    virtual ~Material() = default;

    virtual void init()  = 0;
    virtual void apply(Program &program) = 0;
  };
} // namespace sge
