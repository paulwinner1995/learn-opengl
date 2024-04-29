#pragma once

#include <vector>

namespace sge {
  class Button;
  class ICommand;
  class Renderer;
  class Window;

  class Application {
  private:
    Window   *window;
    Renderer *renderer;

    std::vector<Button> buttons;

  public:
    Application(const char *title, unsigned int width, unsigned int height);
    ~Application();

    void run();

    void setRenderer(Renderer *render);
    void addKeyCommand(unsigned int keyCode, ICommand &command);

  protected:
    virtual void onInit() {};
    virtual void onFrameChange() {};

  private:
    void processInput();
    void render();
  };
} // namespace sge
