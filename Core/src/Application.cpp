#include "SGE/Application.h"

#include "SGE/Action/CloseWindow.h"
#include "SGE/Input/Button.h"
#include "SGE/Render/Renderer.h"
#include "SGE/Window.h"

#include <glad/glad.h>
#include <iostream>

#define KEY_ESCAPE 256

namespace sge {

  Application::Application(const char *title, unsigned int width,
                           unsigned int height) {
    window = new Window(title, width, height);
    CloseWindow command(window);
    // closeWindow = new CloseWindow(window);
    buttons.push_back(Button(window, KEY_ESCAPE, command));
  }

  Application::~Application() {
    // delete closeWindow;
    delete window;
  }

  void Application::run() {
    onInit();
    renderer->init();
    // Раскомментируйте следующую строку для отрисовки полигонов в режиме
    // каркаса glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); Цикл рендеринга
    while (window->isActive()) {
      // while (!glfwWindowShouldClose(window)) {
      // Обработка ввода
      processInput();
      render();
      onFrameChange();
      window->onFrameChange();
    }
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

  void Application::render() {
    // Выполнение рендеринга
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    renderer->render();
  }

  void Application::setRenderer(Renderer *renderer) {
    this->renderer = renderer;
  }

  void Application::addKeyCommand(unsigned int keyCode, ICommand &command) {
    buttons.push_back(Button(window, keyCode, command));
  }
} // namespace sge
