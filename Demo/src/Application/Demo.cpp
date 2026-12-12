#include "Application/Demo.h"

#include "Action/UpdateMixFactor.h"
#include "SGE/Geometry/BufferGeometry.h"
#include "SGE/Geometry/Vertex.h"
#include "SGE/Input/Keys.h"
#include "SGE/Math/Vector3f.h"
#include "SGE/Render/Renderer.h"
#include "SGE/Texture/Texture.h"
#include "SGE/Texture/UVEntry.h"

Demo::Demo() :
    rectangle(BufferGeometry(
        {Vertex(Vector3f(-0.5f, 0.5f, 0.0f), UVEntry(0.0f, 1.0f)),
         Vertex(Vector3f(0.5f, 0.5f, 0.0f), UVEntry(1.0f, 1.0f)),
         Vertex(Vector3f(0.5f, -0.5f, 0.0f), UVEntry(1.0f, 0.0f)),
         Vertex(Vector3f(-0.5f, -0.5f, 0.0f))},
        {0, 1, 2, 2, 3, 0})),
    material(MixTextureMaterial(Texture("assets/textures/woodBox.jpg"),
                                Texture("assets/textures/smile.png", true),
                                0.2f)) {
  increaseFactor = new UpdateMixFactor(material, 0.01f);
  decreaseFactor = new UpdateMixFactor(material, -0.01f);

  object = new Object3D(rectangle, material);
}

Demo::~Demo() {
  delete increaseFactor;
  delete decreaseFactor;
  delete object;
}

void Demo::onInit(Application &app) {
  object->init();

  app.addKeyCommand(KEY_UP, *increaseFactor);
  app.addKeyCommand(KEY_DOWN, *decreaseFactor);
}

void Demo::onFrameChange(Renderer &renderer) {
  renderer.setClearColor(0.2f, 0.3f, 0.3f, 1.0f);
  renderer.clearColorBuffer();
  renderer.render(*object);
}
