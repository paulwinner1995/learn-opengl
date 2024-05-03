#include "SGE/Input/Button.h"

#include "SGE/Action/Command.h"
#include "SGE/Window.h"

#include <iostream>

namespace sge {
  Button::Button(Window &window, ICommand &command, unsigned int code) :
      window {&window},
      command {&command},
      code {code} {
    std::cout << "Button::" << code << "::create" << std::endl;
  }

  Button::Button(const Button &src) : code(src.code) {
    window  = src.window;
    command = src.command;
    std::cout << "Button::" << code << "::copy" << std::endl;
  }

  Button::~Button() {
    std::cout << "Button::" << code << "::released" << std::endl;
  }

  bool Button::pressed() const { return window->keyPressed(code); }

  void Button::execute() { command->execute(); }
} // namespace sge
