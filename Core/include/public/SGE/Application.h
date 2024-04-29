#pragma once

#include <vector>

class GLFWwindow;

namespace sge {
  class Renderer;
  class ICommand;
  class Button;

  void onWindowResize(GLFWwindow *window, int width, int height);

  class Application {
  private:
    unsigned int windowWidth;
    unsigned int windowHeight;

    GLFWwindow *window;
    Renderer   *renderer;
    ICommand   *closeWindow;

    std::vector<Button> buttons;

  public:
    Application(const char *title, unsigned int width, unsigned int height);
    ~Application();

    void run();

    void setRenderer(Renderer *render);
    void addKeyCommand(unsigned int keyCode, ICommand *command);

  private:
    void processInput();
    void render();
  };
} // namespace sge
