#ifndef __RECTANGLE_H__
#define __RECTANGLE_H__

// clang-format off
#include <glad/glad.h>
#include <iostream>
// clang-format on
#include "primitives/Vertex.h"
#include "shapes/Shape.h"

class Rectangle : public Shape {
private:
  const float        mVertices[12];
  const unsigned int mIndices[6];
  unsigned int       mEBO; // Element buffer object

public:
  Rectangle(const Vertex &position, float width, float height);
  ~Rectangle();

  virtual void init() override;
  virtual void draw() override;
};

#endif
