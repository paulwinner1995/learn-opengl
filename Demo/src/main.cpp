#include "Application/Demo.h"
#include "SGE/Application.h"

#define KEY_DOWN 264
#define KEY_UP 265

using namespace sge;

int main() {
  Demo        demo;
  Application app(demo, "Learn OpenGL", 800, 600);

  return app.run();
}
