#pragma once

#include <string>

namespace sge {
  class Texture {
  public:
    enum class Wrapping {
      /**
       * Default behaviour. Repeat texture picture.
       */
      REPEAT,
      /**
       * Same that REPEAT, but picture is mirrored for each repeat.
       */
      MIRRORED_REPEAT,
      /**
       * Coords outside (0,1) range are casting to this range. Texture picture
       * edges are stretching.
       */
      CLAMP_TO_EDGE,
      /**
       * Coords outside the (0, 1) range fill out with user defined color of
       * border.
       */
      CLAMP_TO_BORDER
    };

    enum class Filter {
      /**
       * Selects color of nearest texel (nearest neighbour method).
       */
      NEAREST,
      /**
       * Accepts interpolated value of texture coords of neighbour texels, then
       * approximate color between texels. Nearest texel affects most.
       */
      LINEAR,
      /**
       * Accepts nearest mipmap texture corresponded to pixel size and uses
       * interpolation by nearest neighbour method for texture sampling.
       */
      NEAREST_MIPMAP_NEAREST,
      /**
       * Uses nearest mipmap-level and sampled with linear interpolation method.
       */
      LINEAR_MIPMAP_NEAREST,
      /**
       * Linear interpolation between two mipmap textures which correspond to
       * pixel size most accurate, then sampling of interpolated level by
       * nearest neighbour method.
       */
      NEAREST_MIPMAP_LINEAR,
      /**
       * Linear interpolation between two nearest mipmap textures, then sampling
       * of interpolated level by linear interpolation method.
       */
      LINEAR_MIPMAP_LINEAR
    };

  private:
    unsigned int   id;
    unsigned char *imageData;
    const bool     alphaChanel;

    Wrapping sAxisWrapping = Wrapping::REPEAT;
    Wrapping tAxisWrapping = Wrapping::REPEAT;

    Filter minFilter = Filter::LINEAR;
    Filter magFilter = Filter::LINEAR;

    int width;
    int height;
    int nrChannels;

  public:
    explicit Texture(const std::string &imagePath, bool alphaChanel = false);
    Texture(const Texture &src);
    Texture(Texture &&src) noexcept;
    ~Texture();

    void init();
    void apply(unsigned int unit = 0);

    void setSAxisWrapping(const Wrapping &wrapping);
    void setTAxisWrapping(const Wrapping &wrapping);

    void setMinFilter(const Filter &filter);
    void setMagFilter(const Filter &filter);

  private:
    void       load(const std::string &imagePath);
    static int convert(const Wrapping &wrapping);
    static int convert(const Filter &filter);
  };
} // namespace sge
