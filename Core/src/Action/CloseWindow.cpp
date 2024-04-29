#include "SGE/action/CloseWindow.h"

#include <GLFW/glfw3.h>

namespace sge {
  CloseWindow::CloseWindow(GLFWwindow *window) : window {window} { }
  CloseWindow::~CloseWindow() {};

  void CloseWindow::execute() { glfwSetWindowShouldClose(window, true); }
} // namespace sge
