#include "geometry/BufferGeometry.h"
#include <cassert>

BufferGeometry::BufferGeometry(int vertices, int indices) :
    mNumOfVertices(vertices), mBufLength(vertices * ATTRIBUTES_LENGTH),
    mIndicesLength(indices) {
  std::cout << "BufferGeometry::constructor::default" << std::endl;

  mBuf     = new float[mBufLength];
  mIndices = new unsigned int[mIndicesLength];
}

BufferGeometry::BufferGeometry(
    const std::initializer_list<Vertex>       &vertices,
    const std::initializer_list<unsigned int> &indices) :
    BufferGeometry(vertices.size(), indices.size()) {
  // Populate buffer with vertex attributes
  const unsigned int step      = ATTRIBUTES_LENGTH;
  const unsigned int texOffset = POS_LENGTH;

  unsigned int x = 0, y = x + 1, z = y + 1;
  unsigned int s = texOffset, t = s + 1;

  for (const auto &vertex : vertices) {
    // Populate vertex position data
    const auto &position = vertex.getPosition();

    mBuf[x] = position.getX();
    mBuf[y] = position.getY();
    mBuf[z] = position.getZ();

    x += step, y += step, z += step;
    // Populate texture coordinates data
    const auto &texCoords = vertex.getTexCoords();

    mBuf[s] = texCoords.getS();
    mBuf[t] = texCoords.getT();

    s += step, t += step;
  }
  // Populate indexes
  unsigned int i = 0;
  for (const auto &index : indices) {
    mIndices[i++] = index;
  }
}

BufferGeometry::BufferGeometry(const BufferGeometry &src) :
    mNumOfVertices{src.mNumOfVertices}, mBufLength{src.mBufLength},
    mIndicesLength{src.mIndicesLength} {
  std::cout << "BufferGeometry::constructor::copy" << std::endl;

  mBuf = new float[mBufLength];

  for (int i = 0; i < mBufLength; i++) {
    mBuf[i] = src.mBuf[i];
  }

  mIndices = new unsigned int[mIndicesLength];

  for (int i = 0; i < mIndicesLength; i++) {
    mIndices[i] = src.mIndices[i];
  }
}

BufferGeometry::BufferGeometry(BufferGeometry &&src) noexcept :
    mNumOfVertices{src.mNumOfVertices}, mBufLength{src.mBufLength},
    mIndicesLength{src.mIndicesLength} {
  std::cout << "BufferGeometry::constructor::move" << std::endl;

  mBuf     = src.mBuf;
  mIndices = src.mIndices;

  src.mBuf     = nullptr;
  src.mIndices = nullptr;
}

BufferGeometry::~BufferGeometry() {
  std::cout << "BufferGeometry::release" << std::endl;
  // Release resources
  if (mInitialized) {
    glDeleteVertexArrays(1, &mVAO);
    glDeleteBuffers(1, &mVBO);
    glDeleteBuffers(1, &mEBO);
  }

  delete[] mBuf;
  delete[] mIndices;
  std::cout << "BufferGeometry::released" << std::endl;
}

void BufferGeometry::init() {
  assert(!mInitialized && "BufferGeometry already initialized!");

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
  const auto step = ATTRIBUTES_LENGTH * sizeof(float);
  // Configure vertex position pointer
  glVertexAttribPointer(0, POS_LENGTH, GL_FLOAT, GL_FALSE, step, (void *)0);
  glEnableVertexAttribArray(0);
  // Configure texture coordinates pointer
  glVertexAttribPointer(1, TEX_LENGTH, GL_FLOAT, GL_FALSE, step,
                        (void *)(POS_LENGTH * sizeof(float)));
  glEnableVertexAttribArray(1);
  // Unbind vertex buffer object
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  // Unbind vertex array object
  glBindVertexArray(0);
  // Unbind element buffer object
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
  mInitialized = true;
}

void BufferGeometry::draw() {
  assert(mInitialized && "BufferGeometry not initialized yet!");

  glBindVertexArray(mVAO);
  glDrawElements(GL_TRIANGLES, mIndicesLength, GL_UNSIGNED_INT, 0);
  glBindVertexArray(0);
}

void BufferGeometry::printVertices() {
  const unsigned int step = ATTRIBUTES_LENGTH;
  unsigned int       x = 0, y = 1, z = 2;

  for (int i = 0; i < mNumOfVertices; i++) {
    std::cout << "(" << mBuf[x] << ";" << mBuf[y] << ";" << mBuf[z] << ")"
              << std::endl;

    x += step, y += step, z += step;
  }
}
