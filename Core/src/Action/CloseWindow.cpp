#include "SGE/Action/CloseWindow.h"

#include "SGE/Window.h"

namespace sge {
  CloseWindow::CloseWindow(Window *window) : window(window) { }

  void CloseWindow::execute() { window->close(); }
} // namespace sge
