#pragma once

#include "SGE/Action/Command.h"

namespace sge {
  class Window;
  
  class CloseWindow final : public ICommand {
  private:
    Window *window;

  public:
    explicit CloseWindow(Window *window);
    ~CloseWindow() override = default;

    void execute() override;
  };
} // namespace sge
