#ifndef __CLOSE_WINDOW_H__
#define __CLOSE_WINDOW_H__

#include "application/Command.h"

class GLFWwindow;

class CloseWindow final : public ICommand {
private:
  GLFWwindow *mpWindow;

public:
  CloseWindow(GLFWwindow *window);
  virtual ~CloseWindow();

  virtual void execute() override;
};

#endif
