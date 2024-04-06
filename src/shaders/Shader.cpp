#include "shaders/Shader.h"

#include <glad/glad.h>
#include <iostream>

Shader::Shader(const Shader::Type type, const char *sourceCode) : mType{type} {
  init();
  compile(sourceCode);
}

void Shader::init() {
  switch (mType) {
    case Type::VERTEX:
      mID = glCreateShader(GL_VERTEX_SHADER);
      break;
    case Type::FRAGMENT:
      mID = glCreateShader(GL_FRAGMENT_SHADER);
      break;
    default:
      std::cout << "ERROR::SHADED::UNSUPPORTED_SHADED_TYPE" << std::endl;
      break;
  }
}

Shader::~Shader() {
  glDeleteShader(mID);
  std::cout << "Shader released: " << mID << std::endl;
}

void Shader::compile(const char *sourceCode) {
  glShaderSource(mID, 1, &sourceCode, NULL);
  glCompileShader(mID);

  // Если есть ошибки компиляции, то выводим информацию о них
  int success;

  glGetShaderiv(mID, GL_COMPILE_STATUS, &success);

  if (!success) {
    const int bufSize = 512;
    char      errorDetail[bufSize];

    glGetShaderInfoLog(mID, bufSize, NULL, errorDetail);

    std::cout << "ERROR::SHADER::" << mID << "::COMPILATION_FAILED\n"
              << errorDetail << std::endl;
    // TODO: Throw an error
  }
}
