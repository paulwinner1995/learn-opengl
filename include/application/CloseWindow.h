#pragma once

#include "application/Command.h"

class GLFWwindow;

class CloseWindow final : public ICommand {
private:
  GLFWwindow *mpWindow;

public:
  CloseWindow(GLFWwindow *window);
  ~CloseWindow() override;

  void execute() override;
};
