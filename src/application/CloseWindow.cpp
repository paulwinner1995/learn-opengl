#include "application/CloseWindow.h"

#include <GLFW/glfw3.h>

CloseWindow::CloseWindow(GLFWwindow *window) : mpWindow{window} {}
CloseWindow::~CloseWindow(){};

void CloseWindow::execute() { glfwSetWindowShouldClose(mpWindow, true); }
