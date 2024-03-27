#include "shaders/ShaderProgram.h"

#include <glad/glad.h>
#include <iostream>

ShaderProgram::ShaderProgram(const Shader &vertex, const Shader &fragment) {
  mID = glCreateProgram();

  glAttachShader(mID, vertex.get());
  glAttachShader(mID, fragment.get());

  glLinkProgram(mID);
  // Проверка на наличие ошибок связывания шейдеров
  int success;

  glGetProgramiv(mID, GL_LINK_STATUS, &success);
  if (!success) {
    const int bufSize = 512;
    char      errorDetail[bufSize];

    glGetProgramInfoLog(mID, bufSize, NULL, errorDetail);
    std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n"
              << errorDetail << std::endl;
  }
}

ShaderProgram::~ShaderProgram() {}

void ShaderProgram::use() { glUseProgram(mID); }
