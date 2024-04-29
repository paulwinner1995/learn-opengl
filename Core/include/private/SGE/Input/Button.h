#pragma once

namespace sge {
  class ICommand;
  class Window;

  class Button {
  private:
    const unsigned int keyCode;

    Window   *window;
    ICommand *command;

  public:
    Button(Window *window, unsigned int keyCode, ICommand &command);
    ~Button();

    bool pressed() const;
    void execute();
  };
} // namespace sge
