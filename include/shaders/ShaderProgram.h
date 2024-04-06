#ifndef __SHADER_PROGRAM_H__
#define __SHADER_PROGRAM_H__

#include "shaders/Shader.h"

class ShaderProgram {
private:
  unsigned int mID;

public:
  ShaderProgram(const Shader &vertex, const Shader &fragment);
  ~ShaderProgram();

  void apply();
  void setUniformVariable(const char *name, float value);
  void setUniformVariable(const char *name, int value);
};

#endif
