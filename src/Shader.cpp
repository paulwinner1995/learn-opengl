#include "Shader.h"

#include <glad/glad.h>

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

Shader::Shader(const Shader::Type type, const char* shaderPath) {
    std::string   shaderCode;
    std::ifstream shaderFile;

    shaderFile.exceptions (std::ifstream::failbit | std::ifstream::badbit);

    try {
        shaderFile.open(shaderPath);

        std::stringstream shaderStream;

        // Считываем содержимое файловых буферов в потоки
        shaderStream << shaderFile.rdbuf();
        
        shaderFile.close();

        // Конвертируем данные из потока в строковые переменные
        shaderCode = shaderStream.str();
    } catch(std::ifstream::failure e) {
        std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ" << std::endl;
    }

    mSourceCode = shaderCode.c_str();

    switch (type) {
    case Type::VERTEX:
        mID = glCreateShader(GL_VERTEX_SHADER);
        break;
    case Type::FRAGMENT:
        mID = glCreateShader(GL_FRAGMENT_SHADER);
    default:
        std::cout << "ERROR::SHADED::UNSUPPORTED_SHADED_TYPE" << std::endl;
        break;
    }
   
    mType = type;
}

Shader::~Shader() {
    glDeleteShader(mID);
    std::cout << "Shader released: " << mID << std::endl; 
}

bool Shader::compile() const {
    glShaderSource(mID, 1, &mSourceCode, NULL);
    glCompileShader(mID);

    // Если есть ошибки компиляции, то выводим информацию о них
    int success;

    glGetShaderiv(mID, GL_COMPILE_STATUS, &success);

    if (!success) {
        const int bufSize = 512;
        char      errorDetail[bufSize];

        glGetShaderInfoLog(mID, bufSize, NULL, errorDetail);

        std::cout << "ERROR::SHADER::" << mID << "::COMPILATION_FAILED\n" << errorDetail << std::endl;

        return false;
    }

    return true;
}