#include "SGE/Render/Program.h"

#include <cassert>
#include <glad/glad.h>
#include <iostream>

namespace sge {
  Program::Program(const std::string &vertShaderPath,
                   const std::string &fragShaderPath) :
      vert(new Shader(Shader::Type::VERT, vertShaderPath)),
      frag(new Shader(Shader::Type::FRAG, fragShaderPath)) { }

  Program::~Program() {
    delete vert;
    delete frag;
  }

  void Program::init() {
    id = glCreateProgram();

    for (auto &shader : {vert, frag}) {
      shader->init();
      shader->compile();

      glAttachShader(id, shader->get());
    }

    glLinkProgram(id);
    // Проверка на наличие ошибок связывания шейдеров
    int success;

    glGetProgramiv(id, GL_LINK_STATUS, &success);
    if (!success) {
      const int bufSize = 512;
      char      errorDetail[bufSize];

      glGetProgramInfoLog(id, bufSize, nullptr, errorDetail);
      std::cerr << "ERROR::SHADER::PROGRAM::LINKING_FAILED" << std::endl
                << errorDetail << std::endl;
    }
  }

  void Program::apply() const { glUseProgram(id); }

  void Program::setUniformVariable(const std::string &name, int value) {
    glUniform1i(getUniformLocation(name), value);
  }

  void Program::setUniformVariable(const std::string &name, float value) {
    glUniform1f(getUniformLocation(name), value);
  }

  void Program::setUniformVariable(const std::string &name, const Matrix4f &mat) const {
    glUniformMatrix4fv(getUniformLocation(name), 1, true,mat.getPointer());
    std::cout << "ERROR: " << glGetError() << std::endl;
  }

  int Program::getUniformLocation(const std::string &name) const {
    int uniformLocation = glGetUniformLocation(id, name.c_str());

    // TODO: Replace assert with exception
    assert((uniformLocation != -1) &&
           "ERROR::SHADER::PROGRAM::UNIFORM_VARIABLE_NOT_FOUND");

    return uniformLocation;
  }
} // namespace sge
