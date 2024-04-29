#pragma once

#include "SGE/Action/Command.h"

namespace sge {
  class Window;
  
  class CloseWindow final : public ICommand {
  private:
    Window *window;

  public:
    CloseWindow(Window *window);
    ~CloseWindow() override;

    void execute() override;
  };
} // namespace sge
