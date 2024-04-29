#include "SGE/Texture/Texture.h"

#include "stb/stb_image.h"

#include <cassert>
#include <glad/glad.h>
#include <iostream>

namespace sge {

  Texture::Texture(const std::string &imagePath, bool alphaChanel) :
      alphaChanel {alphaChanel} {
    std::cout << "Texture::constructor::default" << std::endl;

    load(imagePath);
    init();
  }

  Texture::Texture(const Texture &src) :
      id {src.id},
      alphaChanel {src.alphaChanel},
      width {src.width},
      height {src.height},
      nrChanels {src.nrChanels} {
    // TODO: Figure out what wrong here and implement it correctly
    imageData  = new unsigned char;
    *imageData = *src.imageData;

    std::cout << "Texture::constructor::copy" << &src.imageData << "->"
              << &imageData << std::endl;
  }

  Texture::Texture(Texture &&src) noexcept :
      id {src.id},
      alphaChanel {src.alphaChanel},
      width {src.width},
      height {src.height},
      nrChanels {src.nrChanels} {
    std::cout << "Texture::constructor::move->" << &src.imageData << std::endl;

    imageData     = src.imageData;
    src.imageData = nullptr;
  }

  Texture::~Texture() {
    std::cout << "Texture::release->" << &imageData << std::endl;

    stbi_image_free(imageData);

    std::cout << "Texture::released" << std::endl;
  }

  void Texture::init() {
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    // Устанавливаем параметры наложения и фильтрации текстур (для текущего
    // связанного объекта текстуры)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, convert(sAxisWrapping));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, convert(tAxisWrapping));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, convert(minFilter));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, convert(magFilter));

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0,
                 alphaChanel ? GL_RGBA : GL_RGB, GL_UNSIGNED_BYTE, imageData);
    glGenerateMipmap(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, 0);
  }

  void Texture::apply(unsigned int unit) {
    assert((unit >= 0 && unit < 16) && "Texture unit out of range");

    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, id);
  }

  void Texture::setSAxisWrapping(const Wrapping &wrapping) {
    sAxisWrapping = wrapping;
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, convert(sAxisWrapping));
    glBindTexture(GL_TEXTURE_2D, 0);
  }

  void Texture::setTAxisWrapping(const Wrapping &wrapping) {
    tAxisWrapping = wrapping;
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, convert(tAxisWrapping));
    glBindTexture(GL_TEXTURE_2D, 0);
  }

  void Texture::setMinFilter(const Filter &filter) {
    minFilter = filter;
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, convert(filter));
    glBindTexture(GL_TEXTURE_2D, 0);
  }

  void Texture::setMagFilter(const Filter &filter) {
    assert((Filter::NEAREST == filter || Filter::LINEAR == filter) &&
           "Does not use mipmap textures.");

    magFilter = filter;
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, convert(filter));
    glBindTexture(GL_TEXTURE_2D, 0);
  }

  void Texture::load(const std::string &imagePath) {
    stbi_set_flip_vertically_on_load(true);

    imageData = stbi_load(imagePath.c_str(), &width, &height, &nrChanels, 0);
    if (!imageData) {
      std::cerr << "ERROR::TEXTURE::FAILED_TO_IMAGE: " << imagePath
                << std::endl;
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
} // namespace sge
