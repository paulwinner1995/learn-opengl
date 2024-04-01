#ifndef __TRIANGLE_H__
#define __TRIANGLE_H__

#include "primitives/Vertex.h"
#include "shapes/Shape.h"

class Triangle : public Shape {
private:
  const float  mVertices[9];
  unsigned int mVAO; // Vertex array object
  unsigned int mVBO; // Vertex buffer object

public:
  Triangle(const Vertex &a, const Vertex &b, const Vertex &c);
  ~Triangle();

  virtual void init() override;
  virtual void draw() override;
};

#endif
