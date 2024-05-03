#include "SGE/Material/ShaderMaterial.h"

#include "SGE/Render/Shader.h"

#include <cassert>
#include <array>
#include <glad/glad.h>
#include <iostream>

namespace sge {
  ShaderMaterial::ShaderMaterial() :
      ShaderMaterial("assets/shaders/default.vert",
                     "assets/shaders/default.frag") { }

  ShaderMaterial::ShaderMaterial(const std::string &vertShaderPath,
                                 const std::string &fragShaderPath) :
      vert(new Shader(Shader::Type::VERT, vertShaderPath)),
      frag(new Shader(Shader::Type::FRAG, fragShaderPath)) {
    std::cout << "ShaderMaterial::constructor" << std::endl;
  }

  ShaderMaterial::~ShaderMaterial() {
    std::cout << "ShaderMaterial::release" << std::endl;
    delete vert;
    delete frag;
    std::cout << "ShaderMaterial::released" << std::endl;
  };

  void ShaderMaterial::init() {
    // TODO: Figure out why it works
    for (auto &shader : {vert, frag}) {
      shader->init();
      shader->compile();
    }

    initProgram();
  }

  void ShaderMaterial::applyProgram() { glUseProgram(program); }

  void ShaderMaterial::initProgram() {
    program = glCreateProgram();

    glAttachShader(program, vert->get());
    glAttachShader(program, frag->get());

    glLinkProgram(program);
    // Проверка на наличие ошибок связывания шейдеров
    int success;

    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
      const int bufSize = 512;
      char      errorDetail[bufSize];

      glGetProgramInfoLog(program, bufSize, nullptr, errorDetail);
      std::cerr << "ERROR::SHADER::MATERIAL::LINKING_FAILED" << std::endl
                << errorDetail << std::endl;
    }
  }

  void ShaderMaterial::setUniformVariable(const char *name, float value) {
    int uniformLocation = glGetUniformLocation(program, name);

    // TODO: Replace assert with exception
    assert((uniformLocation != -1) &&
           "ERROR::SHADER::PROGRAM::UNIFORM_VARIABLE_NOT_FOUND");

    glUniform1f(uniformLocation, value);
  }

  void ShaderMaterial::setUniformVariable(const char *name, int value) {
    int uniformLocation = glGetUniformLocation(program, name);

    // TODO: Replace assert with exception
    assert((uniformLocation != -1) &&
           "ERROR::SHADER::PROGRAM::UNIFORM_VARIABLE_NOT_FOUND");

    glUniform1i(uniformLocation, value);
  }
} // namespace sge
