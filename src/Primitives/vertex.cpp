#include "primitives/Vertex.h"

Vertex::Vertex(const Vector &position, const TexCoords &texCoords) :
    mPosition{position}, mTexCoords{texCoords} {};

Vertex::~Vertex() {}
