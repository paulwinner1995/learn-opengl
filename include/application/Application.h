#ifndef __WINDOW_H__
#define __WINDOW_H__

#include <vector>

class Renderer;
class GLFWwindow;
class ICommand;
class Button;

void onWindowResize(GLFWwindow *window, int width, int height);

class Application {
private:
  const char  *mTitle;
  GLFWwindow  *mpWindow;
  Renderer    *mpRenderer;
  ICommand    *mpCloseWindow;
  unsigned int mWindowWidth;
  unsigned int mWindowHeight;

  std::vector<Button> mKeyboard;

  void processInput();
  void render();

public:
  Application(const char *title, unsigned int width, unsigned int height);
  ~Application();

  void run();

  void setRenderer(Renderer *render);
  void addKeyCommand(unsigned int keyCode, ICommand *command);
};

#endif
