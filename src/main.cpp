#include "application/Application.h"
#include "application/Command.h"
#include "geometry/BufferGeometry.h"
#include "math/Vector.h"
#include "primitives/TexCoords.h"
#include "primitives/Vertex.h"
#include "render/Renderer.h"
#include "render/Shader.h"
#include "texture/Texture.h"

#include <GLFW/glfw3.h>

class UpdateMixParam final : public ICommand {
private:
  Renderer   *renderer;
  const float step;

public:
  UpdateMixParam(Renderer *renderer, float step) :
      renderer {renderer},
      step {step} { }

  ~UpdateMixParam() override { }

  void execute() override { renderer->updateMixParam(step); }
};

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

  UpdateMixParam increaseMixParam(&renderer, 0.01f);
  UpdateMixParam decreaseMixParam(&renderer, -0.01f);

  app.addKeyCommand(GLFW_KEY_UP, &increaseMixParam);
  app.addKeyCommand(GLFW_KEY_DOWN, &decreaseMixParam);
  app.setRenderer(&renderer);

  app.run();

  return 0;
}
