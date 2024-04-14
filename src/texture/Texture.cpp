#include "texture/Texture.h"

#include "stb/stb_image.h"
#include <cassert>
#include <glad/glad.h>
#include <iostream>

Texture::Texture(const std::string &imagePath, bool alphaChanel) :
    mAlphaChanel{alphaChanel} {
  std::cout << "Texture::constructor::default" << std::endl;

  load(imagePath);
  init();
}

Texture::Texture(const Texture &src) :
    mID{src.mID}, mAlphaChanel{src.mAlphaChanel}, mWidth{src.mWidth},
    mHeight{src.mHeight}, mNrChanels{src.mNrChanels} {
  // TODO: Figure out what wrong here and implement it correctly
  mImageData  = new unsigned char;
  *mImageData = *src.mImageData;

  std::cout << "Texture::constructor::copy" << &src.mImageData << "->"
            << &mImageData << std::endl;
}

Texture::Texture(Texture &&src) noexcept :
    mID{src.mID}, mAlphaChanel{src.mAlphaChanel}, mWidth{src.mWidth},
    mHeight{src.mHeight}, mNrChanels{src.mNrChanels} {
  std::cout << "Texture::constructor::move->" << &src.mImageData << std::endl;

  mImageData     = src.mImageData;
  src.mImageData = nullptr;
}

Texture::~Texture() {
  std::cout << "Texture::release->" << &mImageData << std::endl;

  stbi_image_free(mImageData);

  std::cout << "Texture::released" << std::endl;
}

void Texture::init() {
  glGenTextures(1, &mID);
  glBindTexture(GL_TEXTURE_2D, mID);
  // Устанавливаем параметры наложения и фильтрации текстур (для текущего
  // связанного объекта текстуры)
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, convert(mSAxisWrapping));
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, convert(mTAxisWrapping));
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, convert(mMinFilter));
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, convert(mMagFilter));

  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, mWidth, mHeight, 0,
               mAlphaChanel ? GL_RGBA : GL_RGB, GL_UNSIGNED_BYTE, mImageData);
  glGenerateMipmap(GL_TEXTURE_2D);
  glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::apply(unsigned int unit) {
  assert((unit >= 0 && unit < 16) && "Texture unit out of range");

  glActiveTexture(GL_TEXTURE0 + unit);
  glBindTexture(GL_TEXTURE_2D, mID);
}

void Texture::setSAxisWrapping(const Wrapping &wrapping) {
  mSAxisWrapping = wrapping;
  glBindTexture(GL_TEXTURE_2D, mID);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, convert(mSAxisWrapping));
  glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::setTAxisWrapping(const Wrapping &wrapping) {
  mTAxisWrapping = wrapping;
  glBindTexture(GL_TEXTURE_2D, mID);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, convert(mTAxisWrapping));
  glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::setMinFilter(const Filter &filter) {
  mMinFilter = filter;
  glBindTexture(GL_TEXTURE_2D, mID);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, convert(filter));
  glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::setMagFilter(const Filter &filter) {
  assert((Filter::NEAREST == filter || Filter::LINEAR == filter) &&
         "Does not use mipmap textures.");

  mMagFilter = filter;
  glBindTexture(GL_TEXTURE_2D, mID);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, convert(filter));
  glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::load(const std::string &imagePath) {
  stbi_set_flip_vertically_on_load(true);

  mImageData = stbi_load(imagePath.c_str(), &mWidth, &mHeight, &mNrChanels, 0);
  if (!mImageData) {
    std::cerr << "ERROR::TEXTURE::FAILED_TO_IMAGE: " << imagePath << std::endl;
    // TODO: Throw an error
    return;
  }
}

int Texture::convert(const Wrapping &wrapping) const {
  switch (wrapping) {
    case Wrapping::REPEAT:
      return GL_REPEAT;
    case Wrapping::MIRRORED_REPEAT:
      return GL_MIRRORED_REPEAT;
    case Wrapping::CLAMP_TO_EDGE:
      return GL_CLAMP_TO_EDGE;
    case Wrapping::CLAMP_TO_BORDER:
      return GL_CLAMP_TO_BORDER;
    default:
      // Should be never reached
      return -1;
  }
}

int Texture::convert(const Filter &filter) const {
  switch (filter) {
    case Filter::NEAREST:
      return GL_NEAREST;
    case Filter::LINEAR:
      return GL_LINEAR;
    case Filter::NEAREST_MIPMAP_NEAREST:
      return GL_NEAREST_MIPMAP_NEAREST;
    case Filter::LINEAR_MIPMAP_NEAREST:
      return GL_LINEAR_MIPMAP_NEAREST;
    case Filter::NEAREST_MIPMAP_LINEAR:
      return GL_NEAREST_MIPMAP_LINEAR;
    case Filter::LINEAR_MIPMAP_LINEAR:
      return GL_LINEAR_MIPMAP_LINEAR;
    default:
      // Should be never reached
      return -1;
  }
}
