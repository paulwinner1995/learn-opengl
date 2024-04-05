#ifndef __TEXTURE_H__
#define __TEXTURE_H__

class Texture {
private:
  unsigned int mID;
  const char  *mFilePath;

  int mWidth;
  int mHeight;
  int mNrChanels;

public:
  Texture(const char *filePath);
  ~Texture();
  void init();
  void apply();
};

#endif
