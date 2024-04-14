#ifndef __SHADER_PROGRAM_H__
#define __SHADER_PROGRAM_H__

#include <initializer_list>

class Shader;

class ShaderProgram {
private:
  unsigned int mID;

public:
  ShaderProgram(const std::initializer_list<Shader> &shaders);
  ~ShaderProgram();

  void apply();
  void setUniformVariable(const char *name, float value);
  void setUniformVariable(const char *name, int value);
};

#endif
