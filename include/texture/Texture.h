#ifndef __TEXTURE_H__
#define __TEXTURE_H__

#include <string>

class Texture {
public:
  enum class Wrapping {
    REPEAT,          // Default behaviour. Repeat texture picture.
    MIRRORED_REPEAT, // Same that REPEAT, but picture is mirrored for each
                     // repeat.
    CLAMP_TO_EDGE,   // Coords outside (0,1) range are casting to this range.
                     // Texture picture edges are stretching.
    CLAMP_TO_BORDER  // Coords outside the (0, 1) range fill out with user
                     // defined color of border.
  };

  enum class Filter {
    NEAREST, // Selects color of nearest texel (nearest neighbour method).
    LINEAR, // Accepts interpolated value of texture coords of neighbour texels,
            // then approximate color between texels. Nearest texel affects
            // most.
    NEAREST_MIPMAP_NEAREST, // Accepts nearest mipmap texture corresponded to
                            // pixel size and uses interpolation by nearest
                            // neighbour method for texture sampling.
    LINEAR_MIPMAP_NEAREST,  // Uses nearest mipmap-level and sampled with linear
                            // interpolation method.
    NEAREST_MIPMAP_LINEAR,  // Linear interpolation between two mipmap textures
                           // which correspond to pixel size most accurate, then
                           // sampling of interpolated level by nearest
                           // neighbour method.
    LINEAR_MIPMAP_LINEAR // Linear interpolation between two nearest mipmap
                         // textures, then sampling of interpolated level by
                         // linear interpolation method.
  };

private:
  unsigned int   mID;
  unsigned char *mImageData;
  const bool     mAlphaChanel;

  Wrapping mSAxisWrapping = Wrapping::REPEAT;
  Wrapping mTAxisWrapping = Wrapping::REPEAT;

  Filter mMinFilter = Filter::LINEAR;
  Filter mMagFilter = Filter::LINEAR;

  int mWidth;
  int mHeight;
  int mNrChanels;

public:
  Texture(const std::string &imagePath, bool alphaChanel = false);
  Texture(const Texture &src);
  Texture(Texture &&src) noexcept;
  ~Texture();

  void apply(unsigned int unit = 0);

  void setSAxisWrapping(const Wrapping &wrapping);
  void setTAxisWrapping(const Wrapping &wrapping);

  void setMinFilter(const Filter &filter);
  void setMagFilter(const Filter &filter);

private:
  void init();
  void load(const std::string &imagePath);
  int  convert(const Wrapping &wrapping) const;
  int  convert(const Filter &filter) const;
};

#endif
