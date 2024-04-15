#include "application/CloseWindow.h"

#include <GLFW/glfw3.h>

CloseWindow::CloseWindow(GLFWwindow *window) : window {window} { }
CloseWindow::~CloseWindow() {};

void CloseWindow::execute() { glfwSetWindowShouldClose(window, true); }
