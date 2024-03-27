#include "shapes/Triangle.h"

#include <glad/glad.h>
#include <iostream>

// clang-format off
Triangle::Triangle(const Vertex &a, const Vertex &b, const Vertex &c): mVertices{
    a.x, a.y, a.z, 
    b.x, b.y, b.z, 
    c.x, c.y, b.z
} {
  init();
}
// clang-format on

Triangle::~Triangle() {
  // Release resources
  glDeleteVertexArrays(1, &mVAO);
  glDeleteBuffers(1, &mVBO);
  std::cout << "Released VAO=" << mVAO << "; VBO=" << mVBO << std::endl;
}

void Triangle::init() {
  glGenVertexArrays(1, &mVAO);
  glGenBuffers(1, &mVBO);
  // Bind vertex array object
  glBindVertexArray(mVAO);
  // Bind vertex buffer and fill it with vertex data
  glBindBuffer(GL_ARRAY_BUFFER, mVBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(mVertices), mVertices, GL_STATIC_DRAW);
  // Configure vertex attribute pointer
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
  // Unbind vertex buffer & vertex array object
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);
}

void Triangle::draw() {
  glBindVertexArray(mVAO);
  glDrawArrays(GL_TRIANGLES, 0, 3);
  glBindVertexArray(0);
}
