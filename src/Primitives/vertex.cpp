#include "primitives/Vertex.h"

Vertex::Vertex(const Vector &position, const TexCoords &texCoords) :
    position {position},
    texCoords {texCoords} {};

Vertex::~Vertex() { }
