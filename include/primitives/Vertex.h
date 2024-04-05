#ifndef __VERTEX_H__
#define __VERTEX_H__

#include "math/Vector.h"
#include "primitives/TexCoords.h"

class Vertex {
private:
  const Vector    mPosition;
  const TexCoords mTexCoords;

public:
  Vertex(const Vector    &position  = Vector(),
         const TexCoords &texCoords = TexCoords());
  ~Vertex();
  const Vector    &getPosition() const { return mPosition; }
  const TexCoords &getTexCoords() const { return mTexCoords; }
};

#endif
