#include "render/ShaderProgram.h"
#include "render/Shader.h"

#include <cassert>
#include <glad/glad.h>
#include <iostream>

ShaderProgram::ShaderProgram(const std::initializer_list<Shader> &shaders) {
  id = glCreateProgram();

  for (const auto &shader : shaders) {
    glAttachShader(id, shader.get());
  }

  glLinkProgram(id);
  // Проверка на наличие ошибок связывания шейдеров
  int success;

  glGetProgramiv(id, GL_LINK_STATUS, &success);
  if (!success) {
    const int bufSize = 512;
    char      errorDetail[bufSize];

    glGetProgramInfoLog(id, bufSize, NULL, errorDetail);
    std::cerr << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n"
              << errorDetail << std::endl;
  }
}

ShaderProgram::~ShaderProgram() {}

void ShaderProgram::apply() { glUseProgram(id); }

void ShaderProgram::setUniformVariable(const char *name, float value) {
  int uniformLocation = glGetUniformLocation(id, name);

  assert((uniformLocation != -1) &&
         "ERROR::SHADER::PROGRAM::UNIFORM_VARIABLE_NOT_FOUND");

  glUniform1f(uniformLocation, value);
}

void ShaderProgram::setUniformVariable(const char *name, int value) {
  int uniformLocation = glGetUniformLocation(id, name);

  assert((uniformLocation != -1) &&
         "ERROR::SHADER::PROGRAM::UNIFORM_VARIABLE_NOT_FOUND");

  glUniform1i(uniformLocation, value);
}
