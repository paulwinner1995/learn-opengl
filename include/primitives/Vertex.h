#ifndef __VERTEX_H__
#define __VERTEX_H__

#include "math/Vector.h"

class Vertex {
private:
  const Vector mPosition;

public:
  Vertex(const Vector &position = Vector());
  ~Vertex();
  const Vector &getPosition() const { return mPosition; }
};

#endif
