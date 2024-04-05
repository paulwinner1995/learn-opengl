#include "texture/Texture.h"

#include "stb/stb_image.h"
#include <glad/glad.h>
#include <iostream>

Texture::Texture(const char *filePath) : mFilePath{filePath} {}

Texture::~Texture() {}

void Texture::init() {
  unsigned char *data = stbi_load(mFilePath, &mWidth, &mHeight, &mNrChanels, 0);

  if (!data) {
    // TODO: Throw an error
    std::cout << "ERROR::TEXTURE::FAILED_TO_IMAGE: " << mFilePath << std::endl;
    return;
  }

  glGenTextures(1, &mID);
  glBindTexture(GL_TEXTURE_2D, mID);
  // Устанавливаем параметры наложения и фильтрации текстур (для текущего
  // связанного объекта текстуры)
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, mWidth, mHeight, 0, GL_RGB,
               GL_UNSIGNED_BYTE, data);
  glGenerateMipmap(GL_TEXTURE_2D);
  glBindTexture(GL_TEXTURE_2D, 0);

  stbi_image_free(data);
}

void Texture::apply() { glBindTexture(GL_TEXTURE_2D, mID); }
