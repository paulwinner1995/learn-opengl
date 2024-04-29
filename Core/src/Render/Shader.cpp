#include "SGE/Render/Shader.h"

#include "SGE/File/Utils.h"

#include <glad/glad.h>
#include <iostream>

namespace sge {
  Shader::Shader(const Shader::Type type, const std::string &sourcePath) :
      type {type} {
    init();
    load(sourcePath);
    compile();
  }

  void Shader::init() {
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
  }

  Shader::~Shader() { glDeleteShader(id); }

  void Shader::load(const std::string &sourcePath) {
    sourceCode = loadText(sourcePath);
  }

  void Shader::compile() {
    const char *sc = sourceCode.c_str();

    glShaderSource(id, 1, &sc, NULL);
    glCompileShader(id);

    // Если есть ошибки компиляции, то выводим информацию о них
    int success;

    glGetShaderiv(id, GL_COMPILE_STATUS, &success);

    if (!success) {
      const int bufSize = 512;
      char      errorDetail[bufSize];

      glGetShaderInfoLog(id, bufSize, NULL, errorDetail);

      std::cerr << "ERROR::SHADER::" << id << "::COMPILATION_FAILED\n"
                << errorDetail << std::endl;
      // TODO: Throw an error
    }
  }
} // namespace sge
