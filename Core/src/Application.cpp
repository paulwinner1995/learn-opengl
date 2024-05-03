#include "SGE/Application.h"

#include "SGE/Action/CloseWindow.h"
#include "SGE/ApplicationListener.h"
#include "SGE/Input/Button.h"
#include "SGE/Input/Keys.h"
#include "SGE/Render/Renderer.h"
#include "SGE/Window.h"

#include <glad/glad.h>
#include <iostream>

namespace sge {

  Application::Application(IApplicationListener &listener, const char *title,
                           unsigned int width, unsigned int height) :
      listener(&listener) {
    window      = new Window(title, width, height);
    renderer    = new Renderer();
    closeWindow = new CloseWindow(window);

    addKeyCommand(KEY_ESC, *closeWindow);
  }

  Application::~Application() {
    delete closeWindow;
    delete window;
    delete renderer;
  }

  int Application::run() {
    listener->onInit(*this);
    // Раскомментируйте следующую строку для отрисовки полигонов в режиме
    // каркаса glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); Цикл рендеринга
    while (window->isActive()) {
      // Обработка ввода
      processInput();
      listener->onFrameChange(*renderer);
      window->onFrameChange();
    }

    return 0;
  }

  // Обработка всех событий ввода: запрос GLFW о нажатии/отпускании клавиш на
  // клавиатуре в данном кадре и соответствующая обработка данных событий
  void Application::processInput() {
    for (auto &button : buttons) {
      if (button.pressed()) {
        button.execute();
      }
    }
  }

  void Application::addKeyCommand(unsigned int keyCode, ICommand &command) {
    buttons.push_back(Button(*window, command, keyCode));
  }
} // namespace sge
