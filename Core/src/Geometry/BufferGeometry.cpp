#include "SGE/Geometry/BufferGeometry.h"

#include <cassert>
#include <glad/glad.h>

namespace sge {
  BufferGeometry::BufferGeometry(int vertices, int indices) :
      numOfVert(vertices),
      bufLength(vertices * ATTRIBUTES_LENGTH),
      idxLength(indices) {
    std::cout << "BufferGeometry::constructor::default" << std::endl;

    buf = new float[bufLength];
    idx = new unsigned int[idxLength];
  }

  BufferGeometry::BufferGeometry(const Vertices &vertices,
                                 const Indices  &indices) :
      BufferGeometry(vertices.size(), indices.size()) {
    // Populate buffer with vertex attributes
    const unsigned int step      = ATTRIBUTES_LENGTH;
    const unsigned int texOffset = POS_LENGTH;

    unsigned int x = 0, y = x + 1, z = y + 1;
    unsigned int s = texOffset, t = s + 1;

    for (const auto &vert : vertices) {
      // Populate vertex position data
      const auto &pos = vert.getPosition();

      buf[x] = pos.getX();
      buf[y] = pos.getY();
      buf[z] = pos.getZ();

      x += step, y += step, z += step;
      // Populate texture coordinates data
      const auto &tex = vert.getTexCoords();

      buf[s] = tex.getS();
      buf[t] = tex.getT();

      s += step, t += step;
    }
    // Populate indices
    unsigned int i = 0;
    for (const auto &index : indices) {
      idx[i++] = index;
    }
  }

  BufferGeometry::BufferGeometry(const BufferGeometry &src) :
      numOfVert {src.numOfVert},
      bufLength {src.bufLength},
      idxLength {src.idxLength} {
    std::cout << "BufferGeometry::constructor::copy" << std::endl;

    buf = new float[bufLength];

    for (int i = 0; i < bufLength; i++) {
      buf[i] = src.buf[i];
    }

    idx = new unsigned int[idxLength];

    for (int i = 0; i < idxLength; i++) {
      idx[i] = src.idx[i];
    }
  }

  BufferGeometry::BufferGeometry(BufferGeometry &&src) noexcept :
      numOfVert {src.numOfVert},
      bufLength {src.bufLength},
      idxLength {src.idxLength} {
    std::cout << "BufferGeometry::constructor::move" << std::endl;

    buf = src.buf;
    idx = src.idx;

    src.buf = nullptr;
    src.idx = nullptr;
  }

  BufferGeometry::~BufferGeometry() {
    std::cout << "BufferGeometry::release" << std::endl;

    // Release resources
    if (initialized) {
      glDeleteVertexArrays(1, &vertArrObj);
      glDeleteBuffers(1, &vertBufObj);
      glDeleteBuffers(1, &elemBufObj);
    }

    delete[] buf;
    delete[] idx;

    std::cout << "BufferGeometry::released" << std::endl;
  }

  void BufferGeometry::init() {
    assert(!initialized && "BufferGeometry already initialized!");

    // Generate gl objects
    glGenBuffers(1, &vertBufObj);
    glGenBuffers(1, &elemBufObj);
    glGenVertexArrays(1, &vertArrObj);
    // Bind vertex array object
    glBindVertexArray(vertArrObj);
    // Bind vertex buffer and fill it with vertex data
    glBindBuffer(GL_ARRAY_BUFFER, vertBufObj);
    glBufferData(GL_ARRAY_BUFFER, bufLength * sizeof(float), buf,
                 GL_STATIC_DRAW);
    // Bind element buffer object
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, elemBufObj);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, idxLength * sizeof(int), idx,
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
    initialized = true;
  }

  void BufferGeometry::draw() {
    assert(initialized && "BufferGeometry not initialized yet!");

    glBindVertexArray(vertArrObj);
    glDrawElements(GL_TRIANGLES, idxLength, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
  }

  void BufferGeometry::printVertices() {
    const unsigned int step = ATTRIBUTES_LENGTH;
    unsigned int       x = 0, y = 1, z = 2;

    for (int i = 0; i < numOfVert; i++) {
      std::cout << "(" << buf[x] << ";" << buf[y] << ";" << buf[z] << ")"
                << std::endl;

      x += step, y += step, z += step;
    }
  }
} // namespace sge
