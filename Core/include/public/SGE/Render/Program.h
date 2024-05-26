#pragma once

#include "SGE/Render/Shader.h"
#include "SGE/Math/Matrix4f.h"

#include <string>

namespace sge {
  class Program {
  private:
    Shader *vert;
    Shader *frag;
    //    void  *uniforms;

    unsigned int id;

  public:
    Program(const std::string &vertShaderPath,
            const std::string &fragShaderPath);
    ~Program();

    void init();
    void apply() const;

    void setUniformVariable(const std::string &name, int value);
    void setUniformVariable(const std::string &name, float value);
    void setUniformVariable(const std::string &name, const Matrix4f &mat) const;

  private:
    int getUniformLocation(const std::string &name) const;
  };
} // namespace sge
