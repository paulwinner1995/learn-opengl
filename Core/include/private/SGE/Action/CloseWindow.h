#pragma once

#include "SGE/Action/Command.h"

class GLFWwindow;

namespace sge {
  class CloseWindow final : public ICommand {
  private:
    GLFWwindow *window;

  public:
    CloseWindow(GLFWwindow *window);
    ~CloseWindow() override;

    void execute() override;
  };
} // namespace sge
