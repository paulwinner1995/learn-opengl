#pragma once

#include <initializer_list>

namespace sge {

  class Shader;

  using Shades = std::initializer_list<Shader>;

  class ShaderProgram {
  private:
    unsigned int id;

  public:
    ShaderProgram(const Shades &shaders);
    ~ShaderProgram();

    void apply();
    void setUniformVariable(const char *name, float value);
    void setUniformVariable(const char *name, int value);
  };
} // namespace sge
