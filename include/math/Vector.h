#ifndef __VECTOR_H__
#define __VECTOR_H__

class Vector {
private:
  float mX, mY, mZ;

public:
  Vector(float x = 0.0f, float y = 0.0f, float z = 0.0f);
  ~Vector(){};

  float getX() const { return mX; }
  float getY() const { return mY; }
  float getZ() const { return mZ; }
};

#endif
