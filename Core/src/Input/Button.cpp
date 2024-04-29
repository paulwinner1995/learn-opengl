#include "SGE/Input/Button.h"
#include "SGE/Action/Command.h"

#include <GLFW/glfw3.h>

namespace sge {
  Button::Button(GLFWwindow *window, unsigned int keyCode, ICommand *command) :
      window {window},
      keyCode {keyCode},
      command {command} { }

  Button::~Button() { }

  bool Button::pressed() const {
    // TODO: Add correct typecast here
    return glfwGetKey(window, keyCode) == GLFW_PRESS;
  }

  void Button::execute() { command->execute(); }
} // namespace sge
