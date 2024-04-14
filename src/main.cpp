#include "application/Application.h"
#include "geometry/BufferGeometry.h"
#include "math/Vector.h"
#include "primitives/TexCoords.h"
#include "primitives/Vertex.h"
#include "render/Renderer.h"
#include "render/Shader.h"
#include "texture/Texture.h"

int main() {
  Application app("Learn OpenGL", 800, 600);

  // clang-format off
  Renderer renderer({
    Shader(Shader::Type::VERT, "assets/shaders/shader.vert"),
    Shader(Shader::Type::FRAG, "assets/shaders/shader.frag")
  }, {
    Texture("assets/textures/woodBox.jpg"),
    Texture("assets/textures/smile.png", true)
  }, {
    BufferGeometry({
      Vertex(Vector(-0.5f, 0.5f), TexCoords(0.0f, 1.0f)),
      Vertex(Vector(0.5f, 0.5f), TexCoords(1.0f, 1.0f)),
      Vertex(Vector(0.5f, -0.5f), TexCoords(1.0f)),
      Vertex(Vector(-0.5f, -0.5f))
    }, { 
      0, 1, 2, 
      0, 3, 2
    })
  });
  // clang-format on

  // BufferGeometry triangle({Vertex(Vector(-0.5f, -0.5f)),
  //                          Vertex(Vector(0.0f, 0.5f), TexCoords(0.5f, 1.0f)),
  //                          Vertex(Vector(0.5f, -0.5f), TexCoords(1.0f))},
  //                         {0, 1, 2});
  app.setRenderer(&renderer);
  app.run();

  return 0;
}
