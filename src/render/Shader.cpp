#include "render/Shader.h"
#include "file/loader.h"

#include <glad/glad.h>
#include <iostream>

Shader::Shader(const Shader::Type type, const std::string &sourcePath) :
    mType{type} {
  init();
  load(sourcePath);
  compile();
}

void Shader::init() {
  switch (mType) {
    case Type::VERT:
      mID = glCreateShader(GL_VERTEX_SHADER);
      break;
    case Type::FRAG:
      mID = glCreateShader(GL_FRAGMENT_SHADER);
      break;
    default:
      std::cerr << "ERROR::SHADER::UNSUPPORTED_SHADER_TYPE" << std::endl;
      break;
  }
}

Shader::~Shader() { glDeleteShader(mID); }

void Shader::load(const std::string &sourcePath) {
  mSourceCode = loadText(sourcePath);
}

void Shader::compile() {
  const char *sourceCode = mSourceCode.c_str();

  glShaderSource(mID, 1, &sourceCode, NULL);
  glCompileShader(mID);

  // Если есть ошибки компиляции, то выводим информацию о них
  int success;

  glGetShaderiv(mID, GL_COMPILE_STATUS, &success);

  if (!success) {
    const int bufSize = 512;
    char      errorDetail[bufSize];

    glGetShaderInfoLog(mID, bufSize, NULL, errorDetail);

    std::cerr << "ERROR::SHADER::" << mID << "::COMPILATION_FAILED\n"
              << errorDetail << std::endl;
    // TODO: Throw an error
  }
}
