#include "geometry/BufferGeometry.h"

BufferGeometry::BufferGeometry(int vertices, int indices)
    : mNumOfVertices(vertices), mBufLength(vertices * VERTEX_SIZE),
      mIndicesLength(indices) {
  mBuf     = new float[mBufLength];
  mIndices = new unsigned int[mIndicesLength];
}

BufferGeometry::BufferGeometry(
    const std::initializer_list<Vertex>       &vertices,
    const std::initializer_list<unsigned int> &indices)
    : BufferGeometry(vertices.size(), indices.size()) {
  // Populate buffer with vertex attributes
  const unsigned int step = VERTEX_SIZE;
  unsigned int       x = 0, y = 1, z = 2;

  for (const auto &vertex : vertices) {
    const auto &position = vertex.getPosition();

    mBuf[x] = position.getX();
    mBuf[y] = position.getY();
    mBuf[z] = position.getZ();

    x += step, y += step, z += step;
  }
  // Populate indexes
  unsigned int i = 0;
  for (const auto &index : indices)
    mIndices[i++] = index;
}

BufferGeometry::~BufferGeometry() {
  // Release resources
  glDeleteVertexArrays(1, &mVAO);
  glDeleteBuffers(1, &mVBO);
  glDeleteBuffers(1, &mEBO);
  delete[] mBuf;
  delete[] mIndices;
}

void BufferGeometry::init() {
  // Generate gl objects
  glGenBuffers(1, &mVBO);
  glGenBuffers(1, &mEBO);
  glGenVertexArrays(1, &mVAO);
  // Bind vertex array object
  glBindVertexArray(mVAO);
  // Bind vertex buffer and fill it with vertex data
  glBindBuffer(GL_ARRAY_BUFFER, mVBO);
  glBufferData(GL_ARRAY_BUFFER, mBufLength * sizeof(float), mBuf,
               GL_STATIC_DRAW);
  // Bind element buffer object
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mEBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, mIndicesLength * sizeof(int), mIndices,
               GL_STATIC_DRAW);
  // Configure vertex attribute pointer
  glVertexAttribPointer(0, VERTEX_SIZE, GL_FLOAT, GL_FALSE,
                        VERTEX_SIZE * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
  // Unbind vertex buffer object
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  // Unbind vertex array object
  glBindVertexArray(0);
  // Unbind element buffer object
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}
void BufferGeometry::draw() {
  glBindVertexArray(mVAO);
  glDrawElements(GL_TRIANGLES, mIndicesLength, GL_UNSIGNED_INT, 0);
  glBindVertexArray(0);
}

void BufferGeometry::printVertices() {
  const unsigned int step = VERTEX_SIZE;
  unsigned int       x = 0, y = 1, z = 2;

  for (int i = 0; i < mNumOfVertices; i++) {
    std::cout << "(" << mBuf[x] << ";" << mBuf[y] << ";" << mBuf[z] << ")"
              << std::endl;

    x += step, y += step, z += step;
  }
}
