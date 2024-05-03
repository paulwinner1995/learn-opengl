#pragma once

namespace sge {
  class ICommand;
  class Window;

  class Button {
  private:
    const unsigned int code;

    Window   *window;
    ICommand *command;

  public:
    Button(Window &window, ICommand &command, unsigned int code);
    Button(const Button &src);
    ~Button();

    bool pressed() const;
    void execute();
  };
} // namespace sge
