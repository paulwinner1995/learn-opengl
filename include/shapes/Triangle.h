#ifndef __TRIANGLE_H__
#define __TRIANGLE_H__

#include "primitives/Vertex.h"

class Triangle {
private:
  const float  mVertices[9];
  unsigned int mVAO; // Vertex array object
  unsigned int mVBO; // Vertex buffer object

public:
  Triangle(const Vertex &a, const Vertex &b, const Vertex &c);
  ~Triangle();

  void draw();

private:
  void init();
};

#endif
