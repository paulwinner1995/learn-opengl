#include "application/Button.h"
#include "application/Command.h"

#include <GLFW/glfw3.h>

Button::Button(GLFWwindow *window, unsigned int keyCode, ICommand *command) :
    window{window}, keyCode{keyCode}, command{command} {
  // TODO: Add assert here
}

Button::~Button() {}

bool Button::pressed() const {
  // TODO: Add correct typecast here
  return glfwGetKey(window, keyCode) == GLFW_PRESS;
}

void Button::execute() { command->execute(); }
