#include "application/Application.h"
#include "application/Button.h"
#include "application/CloseWindow.h"
#include "render/Renderer.h"

// clang-format off
#include <glad/glad.h>
// clang-format on
#include <GLFW/glfw3.h>
#include <iostream>

Application::Application(const char *title, unsigned int width,
                         unsigned int height) :
    mTitle{title}, mWindowWidth{width}, mWindowHeight{height} {
  // glfw: инициализация и конфигурирование
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

  // glfw: создание окна
  mpWindow = glfwCreateWindow(mWindowWidth, mWindowHeight, mTitle, NULL, NULL);

  if (mpWindow == NULL) {
    std::cerr << "Failed to create GLFW window" << std::endl;
    glfwTerminate();
    // TODO: Throw and error
  }

  glfwMakeContextCurrent(mpWindow);
  glfwSetFramebufferSizeCallback(mpWindow, onWindowResize);

  // glad: загрузка всех указателей на OpenGL-функции
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cerr << "Failed to initialize GLAD" << std::endl;
    // TODO: Throw and error
  }

  mpCloseWindow = new CloseWindow(mpWindow);
  mKeyboard.push_back(Button(mpWindow, GLFW_KEY_ESCAPE, mpCloseWindow));
}

Application::~Application() {
  delete mpCloseWindow;
  // glfw: завершение, освобождение всех ранее задействованных GLFW-ресурсов
  glfwTerminate();
}

void Application::run() {
  mpRenderer->init();
  // Раскомментируйте следующую строку для отрисовки полигонов в режиме каркаса
  // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
  // Цикл рендеринга
  while (!glfwWindowShouldClose(mpWindow)) {
    // Обработка ввода
    processInput();
    render();
    // glfw: обмен содержимым front- и back-буферов. Отслеживание событий
    // ввода/вывода (была ли нажата/отпущена кнопка, перемещен курсор мыши и
    // т.п.)
    glfwSwapBuffers(mpWindow);
    glfwPollEvents();
  }
}

// Обработка всех событий ввода: запрос GLFW о нажатии/отпускании клавиш на
// клавиатуре в данном кадре и соответствующая обработка данных событий
void Application::processInput() {
  for (auto &button : mKeyboard) {
    if (button.pressed()) {
      button.execute();
    }
  }
}

void Application::render() {
  // Выполнение рендеринга
  glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);

  mpRenderer->render();
}

void Application::setRenderer(Renderer *renderer) { mpRenderer = renderer; }

void Application::addKeyCommand(unsigned int keyCode, ICommand *command) {
  mKeyboard.push_back(Button(mpWindow, keyCode, command));
}

// glfw: всякий раз, когда изменяются размеры окна (пользователем или
// операционной системой), вызывается данная callback-функция
void onWindowResize(GLFWwindow *window, int width, int height) {
  // Убеждаемся, что окно просмотра соответствует новым размерам окна.
  // Обратите внимание, высота окна на Retina-дисплеях будет значительно больше,
  // чем указано в программе
  // TODO: Обновить width и height окна в полях класса Application
  glViewport(0, 0, width, height);
}
