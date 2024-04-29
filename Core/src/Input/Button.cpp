#include "SGE/Input/Button.h"

#include "SGE/Action/Command.h"
#include "SGE/Window.h"

namespace sge {
  Button::Button(Window *window, unsigned int keyCode, ICommand &command) :
      window {window},
      keyCode {keyCode},
      command {&command} { }

  Button::~Button() { }

  bool Button::pressed() const { return window->keyPressed(keyCode); }

  void Button::execute() { command->execute(); }
} // namespace sge
