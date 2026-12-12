#include "SGE/Render/Shader.h"

#include "SGE/File/Utils.h"

#include <glad/glad.h>
#include <iostream>
#include <stdexcept>

namespace sge {
  Shader::Shader(Shader::Type type, const std::string &sourcePath) :
      type {type},
      sourcePath {sourcePath} {
    std::cout << "Shader::constructor::" << sourcePath << std::endl;
  }

  Shader::Shader(Shader &&src) noexcept :
      id {src.id},
      type {src.type},
      sourcePath {std::move(src.sourcePath)} {
    // Обнуляем, чтобы исходный объект больше не владел GL-ресурсом
    src.id = 0; 
    std::cout << "Shader::moved::" << sourcePath << std::endl;
  }

  Shader &Shader::operator=(Shader &&src) noexcept {
    if (this != &src) {
      if (id != 0) {
        glDeleteShader(id);
      }
      id         = src.id;
      type       = src.type;
      sourcePath = std::move(src.sourcePath);
      // Обнуляем, чтобы исходный объект больше не владел GL-ресурсом
      src.id     = 0;
    }
    return *this;
  }

  Shader::~Shader() {
    if (id != 0) {
      glDeleteShader(id);
    }

    std::cout << "Shader::released::" << sourcePath << std::endl;
  }

  void Shader::compile() {
    if (id != 0) {
      throw std::runtime_error("ERROR::SHADER::ALREADY_COMPILED::" +
                               sourcePath);
    }

    switch (type) {
      case Type::VERT:
        id = glCreateShader(GL_VERTEX_SHADER);
        break;
      case Type::FRAG:
        id = glCreateShader(GL_FRAGMENT_SHADER);
        break;
      default:
        throw std::runtime_error("ERROR::SHADER::UNSUPPORTED_SHADER_TYPE");
    }

    if (id == 0) {
      throw std::runtime_error("ERROR::SHADER::CREATION_FAILED::" + sourcePath);
    }

    const std::string sourceCode = loadText(sourcePath);
    const char       *rawCString = sourceCode.c_str();

    glShaderSource(id, 1, &rawCString, nullptr);
    glCompileShader(id);

    // Если есть ошибки компиляции, то выводим информацию о них
    int   success;
    GLint logLength = 0;

    glGetShaderiv(id, GL_COMPILE_STATUS, &success);
    glGetShaderiv(id, GL_INFO_LOG_LENGTH, &logLength);

    if (!success) {
      std::string log(logLength, '\0');

      glGetShaderInfoLog(id, logLength, nullptr, log.data());
      std::cerr << "ERROR::SHADER::COMPILATION_FAILED::" << sourcePath
                << std::endl;
      throw std::runtime_error(log);
    }
  }
} // namespace sge
