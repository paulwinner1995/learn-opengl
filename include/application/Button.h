#ifndef __BUTTON_H__
#define __BUTTON_H__

class GLFWwindow;
class ICommand;

class Button {
private:
  const unsigned int mKeyCode;

  GLFWwindow *mpWindow;
  ICommand   *mpCommand;

public:
  Button(GLFWwindow *window, unsigned int keyCode, ICommand *command);
  ~Button();

  bool pressed() const;
  void execute();
};

#endif
