#include "SGE/Action/Command.h"
#include "SGE/Application.h"
#include "SGE/Geometry/BufferGeometry.h"
#include "SGE/Math/Vector.h"
#include "SGE/Primitives/TexCoords.h"
#include "SGE/Primitives/Vertex.h"
#include "SGE/Render/Renderer.h"
#include "SGE/Render/Shader.h"
#include "SGE/Texture/Texture.h"

#define KEY_DOWN 264
#define KEY_UP 265

using namespace sge;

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

  app.addKeyCommand(KEY_UP, &increaseMixParam);
  app.addKeyCommand(KEY_DOWN, &decreaseMixParam);
  app.setRenderer(&renderer);

  app.run();

  return 0;
}
