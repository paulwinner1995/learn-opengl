#ifndef __BUFFER_GEOMETRY_H__
#define __BUFFER_GEOMETRY_H__

#include "primitives/Vertex.h"
#include <glad/glad.h>
#include <initializer_list>
#include <iostream>

class BufferGeometry {
private:
  static const unsigned int POS_LENGTH = 3; // Vertex position block length
  static const unsigned int TEX_LENGTH = 2; // Texture coordinates block length
  static const unsigned int ATTRIBUTES_LENGTH = POS_LENGTH + TEX_LENGTH;

  const unsigned int mNumOfVertices;
  const unsigned int mBufLength;
  const unsigned int mIndicesLength;
  float             *mBuf;
  unsigned int      *mIndices;
  unsigned int       mVAO; // Vertex array object
  unsigned int       mVBO; // Vertex buffer object
  unsigned int       mEBO; // Element buffer object
  bool               mInitialized = false;

private:
  BufferGeometry(int vertices, int indices);

  void printVertices();

public:
  BufferGeometry(const std::initializer_list<Vertex>       &vertices,
                 const std::initializer_list<unsigned int> &indices);
  BufferGeometry(const BufferGeometry &src);
  BufferGeometry(BufferGeometry &&src) noexcept;
  ~BufferGeometry();

  void init();
  void draw();
};

#endif
