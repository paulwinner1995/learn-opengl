#include "shapes/Rectangle.h"

// clang-format off
Rectangle::Rectangle(const Vertex &position, float width, float height): mVertices{
    position.x - width / 2, position.y + height / 2, position.z, // 0
    position.x + width / 2, position.y + height / 2, position.z, // 1
    position.x + width / 2, position.y - height / 2, position.z, // 2
    position.x - width / 2, position.y - height / 2, position.z  // 3
}, mIndices{
    0, 1, 2,
    0, 3, 2
} {}
// clang-format on
Rectangle::~Rectangle() {
  glDeleteBuffers(1, &mEBO);
  std::cout << "Released rectangle" << std::endl;
}

void Rectangle::init() {
  Shape::init();
  glGenBuffers(1, &mEBO);
  // Bind vertex array object
  glBindVertexArray(mVAO);
  // Bind vertex buffer and fill it with vertex data
  glBindBuffer(GL_ARRAY_BUFFER, mVBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(mVertices), mVertices, GL_STATIC_DRAW);
  // Bind element buffer object
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mEBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(mIndices), mIndices,
               GL_STATIC_DRAW);
  // Configure vertex attribute pointer
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
  // Unbind vertex buffer object
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  // Unbind vertex array object
  glBindVertexArray(0);
  // Unbind element buffer object
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void Rectangle::draw() {
  glBindVertexArray(mVAO);
  glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
  glBindVertexArray(0);
}
