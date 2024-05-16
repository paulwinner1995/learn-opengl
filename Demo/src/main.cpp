#include "Application/Demo.h"
#include "SGE/Application.h"

using namespace sge;

int main() {
  Demo        demo;
  Application app(demo, "Learn OpenGL", 800, 600);

  return app.run();
}
