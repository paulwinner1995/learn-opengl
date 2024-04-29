#include "SGE/Application.h"

#include "SGE/input/Button.h"
#include "SGE/action/CloseWindow.h"
#include "SGE/Render/Renderer.h"

// clang-format off
#include <glad/glad.h>
// clang-format on
#include <GLFW/glfw3.h>
#include <iostream>

namespace sge {

  Application::Application(const char *title, unsigned int width,
                           unsigned int height) :
      windowWidth {width},
      windowHeight {height} {
    // glfw: инициализация и конфигурирование
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // glfw: создание окна
    window = glfwCreateWindow(windowWidth, windowHeight, title, NULL, NULL);

    if (window == NULL) {
      std::cerr << "Failed to create GLFW window" << std::endl;
      glfwTerminate();
      // TODO: Throw and error
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, onWindowResize);

    // glad: загрузка всех указателей на OpenGL-функции
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
      std::cerr << "Failed to initialize GLAD" << std::endl;
      // TODO: Throw and error
    }

    closeWindow = new CloseWindow(window);
    buttons.push_back(Button(window, GLFW_KEY_ESCAPE, closeWindow));
  }

  Application::~Application() {
    delete closeWindow;
    // glfw: завершение, освобождение всех ранее задействованных GLFW-ресурсов
    glfwTerminate();
  }

  void Application::run() {
    renderer->init();
    // Раскомментируйте следующую строку для отрисовки полигонов в режиме
    // каркаса glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); Цикл рендеринга
    while (!glfwWindowShouldClose(window)) {
      // Обработка ввода
      processInput();
      render();
      // glfw: обмен содержимым front- и back-буферов. Отслеживание событий
      // ввода/вывода (была ли нажата/отпущена кнопка, перемещен курсор мыши и
      // т.п.)
      glfwSwapBuffers(window);
      glfwPollEvents();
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

  void Application::addKeyCommand(unsigned int keyCode, ICommand *command) {
    buttons.push_back(Button(window, keyCode, command));
  }

  // glfw: всякий раз, когда изменяются размеры окна (пользователем или
  // операционной системой), вызывается данная callback-функция
  void onWindowResize(GLFWwindow *window, int width, int height) {
    // Убеждаемся, что окно просмотра соответствует новым размерам окна.
    // Обратите внимание, высота окна на Retina-дисплеях будет значительно
    // больше, чем указано в программе
    // TODO: Обновить width и height окна в полях класса Application
    glViewport(0, 0, width, height);
  }
} // namespace sge
