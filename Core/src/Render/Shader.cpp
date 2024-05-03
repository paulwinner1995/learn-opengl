#include "SGE/Render/Shader.h"

#include "SGE/File/Utils.h"

#include <glad/glad.h>
#include <iostream>

namespace sge {
  Shader::Shader(const Shader::Type type, const std::string &sourcePath) :
      type {type} {
    load(sourcePath);
    std::cout << "Shader::constructor" << std::endl;
  }

  void Shader::init() {
    if (initialized) {
      // TODO: Throw an error to prevent double initialization
    }

    switch (type) {
      case Type::VERT:
        id = glCreateShader(GL_VERTEX_SHADER);
        break;
      case Type::FRAG:
        id = glCreateShader(GL_FRAGMENT_SHADER);
        break;
      default:
        std::cerr << "ERROR::SHADER::UNSUPPORTED_SHADER_TYPE" << std::endl;
        break;
    }

    initialized = true;
  }

  Shader::~Shader() {
    if (initialized) {
      glDeleteShader(id);
    }

    std::cout << "Shader::released" << std::endl;
  }

  void Shader::load(const std::string &sourcePath) {
    sourceCode = loadText(sourcePath);
  }

  void Shader::compile() {
    if (!initialized) {
      // TODO: Throw an error to prevent compilation if not initialized
    }

    if (compiled) {
      // TODO: Throw an error to prevent double compilation
    }

    const char *sc = sourceCode.c_str();

    glShaderSource(id, 1, &sc, nullptr);
    glCompileShader(id);

    // Если есть ошибки компиляции, то выводим информацию о них
    int success;

    glGetShaderiv(id, GL_COMPILE_STATUS, &success);

    if (!success) {
      const int bufSize = 512;
      char      errorDetail[bufSize];

      glGetShaderInfoLog(id, bufSize, nullptr, errorDetail);
      // TODO: Replace id with type
      std::cerr << "ERROR::SHADER::" << id << "::COMPILATION_FAILED\n"
                << errorDetail << std::endl;
      // TODO: Throw an error
    }

    compiled = true;
  }
} // namespace sge
