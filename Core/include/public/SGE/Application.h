#pragma once

#include <vector>

namespace sge {
  class Button;
  class IApplicationListener;
  class ICommand;
  class Renderer;
  class Window;

  class Application {
  private:
    Window               *window;
    Renderer             *renderer;
    IApplicationListener *listener;
    ICommand             *closeWindow;

    std::vector<Button> buttons;

  public:
    Application(IApplicationListener &listener, const char *title,
                unsigned int width, unsigned int height);
    Application(const Application &src) = delete;
    Application(Application &&src)      = delete;
    ~Application();

    int run();

    void addKeyCommand(unsigned int keyCode, ICommand &command);

  private:
    void processInput();
  };
} // namespace sge
