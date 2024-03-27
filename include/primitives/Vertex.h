#ifndef __VERTEX_H__
#define __VERTEX_H__

class Vertex {
public:
  const float x;
  const float y;
  const float z;

  Vertex(const float x = 0.0f, const float y = 0.0f, const float z = 0.0f);
  ~Vertex();
};

#endif
