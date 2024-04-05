#ifndef __TEX_COORDS_H__
#define __TEX_COORDS_H__

class TexCoords {
private:
  const float mS; // texture equivalent of Ox axis
  const float mT; // texture equivalent of Oy axis
public:
  TexCoords(float s = 0.0f, float t = 0.0f) : mS{s}, mT{t} {};
  ~TexCoords() {}

  float getS() const { return mS; }
  float getT() const { return mT; }
};

#endif
