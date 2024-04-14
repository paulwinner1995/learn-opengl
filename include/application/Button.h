#pragma once

class GLFWwindow;
class ICommand;

class Button {
private:
  const unsigned int keyCode;

  GLFWwindow *window;
  ICommand   *command;

public:
  Button(GLFWwindow *window, unsigned int keyCode, ICommand *command);
  ~Button();

  bool pressed() const;
  void execute();
};
