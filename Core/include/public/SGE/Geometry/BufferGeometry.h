#pragma once

#include "SGE/Primitives/Vertex.h"

#include <initializer_list>
#include <iostream>

namespace sge {
  using Vertices = std::initializer_list<Vertex>;
  using Indices  = std::initializer_list<unsigned int>;

  class BufferGeometry {
  private:
    /*
     * Vertex position block length
     */
    static const unsigned int POS_LENGTH = 3;
    /*
     * Texture coordinates block length
     */
    static const unsigned int TEX_LENGTH = 2;

    static const unsigned int ATTRIBUTES_LENGTH = POS_LENGTH + TEX_LENGTH;

    const unsigned int numOfVert;
    const unsigned int bufLength;
    const unsigned int idxLength;
    float             *buf;
    unsigned int      *idx;
    /*
     * Vertex array object
     */
    unsigned int vertArrObj;
    /*
     * Vertex buffer object
     */
    unsigned int vertBufObj;
    /*
     * Element buffer object
     */
    unsigned int elemBufObj;
    bool         initialized = false;

  private:
    BufferGeometry(int vertices, int indices);

    void printVertices();

  public:
    BufferGeometry(const Vertices &vertices, const Indices &indices);
    BufferGeometry(const BufferGeometry &src);
    BufferGeometry(BufferGeometry &&src) noexcept;
    ~BufferGeometry();

    void init();
    void draw() const;
  };
} // namespace sge
