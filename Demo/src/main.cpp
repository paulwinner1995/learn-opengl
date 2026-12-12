#include "Application/Demo.h"
#include "SGE/Application.h"

using namespace sge;

int main() {
  try {
    Demo        demo;
    Application app(demo, "Learn OpenGL", 800, 600);

    return app.run();
  } catch (const std::exception &err) {
    std::cerr << "Fatal: " << err.what() << std::endl;
    return EXIT_FAILURE;
  }
}
