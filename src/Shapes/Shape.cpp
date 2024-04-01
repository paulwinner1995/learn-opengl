#include "shapes/Shape.h"

#include <glad/glad.h>
#include <iostream>

Shape::~Shape() {
  // Release resources
  glDeleteVertexArrays(1, &mVAO);
  glDeleteBuffers(1, &mVBO);
  std::cout << "Released VAO=" << mVAO << "; VBO=" << mVBO << std::endl;
}
void Shape::init() {
  glGenVertexArrays(1, &mVAO);
  glGenBuffers(1, &mVBO);
}
