#ifndef __TEXTURE_H__
#define __TEXTURE_H__

class Texture {
private:
  unsigned int mID;
  const char  *mFilePath;
  const char   mUnit;
  const bool   mAlphaChanel;

  int mWidth;
  int mHeight;
  int mNrChanels;

public:
  Texture(const char *filePath, bool alphaChanel = false, char unit = 0);
  ~Texture();

  void init();
  void apply();

  const char getUnit() const { return mUnit; }
};

#endif
