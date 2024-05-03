#pragma once

#include "SGE/Material/Material.h"

#include <array>
#include <string>

namespace sge {
  class Shader;

  class ShaderMaterial : public Material {
  private:
    Shader *vert;
    Shader *frag;

    unsigned int program;

  public:
    ShaderMaterial();
    ShaderMaterial(const std::string &vertShaderPath,
                   const std::string &fragShaderPath);
    virtual ~ShaderMaterial();

    void init() override;

  protected:
    void applyProgram();

    void setUniformVariable(const char *name, float value);
    void setUniformVariable(const char *name, int value);

  private:
    void initProgram();
  };

} // namespace sge
