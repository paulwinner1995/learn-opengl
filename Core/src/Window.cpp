#include "SGE/Window.h"

// clang-format off
#include <glad/glad.h>
#include <GLFW/glfw3.h>
// clang-format on
#include <iostream>

namespace sge {
  Window::Window(const char *title, int width, int height) :
      title(title),
      width(width),
      height(height) {
    init();
  }

  Window::~Window() {
    glfwDestroyWindow(window);
    // Если будет несколько окон, то контекст будет убит для всех.
    // В идеале вынести из деструктора окна.
    glfwTerminate();
  }

  void Window::init() {
    if (glfwInit() != GLFW_TRUE) {
      throw std::runtime_error("Failed glfwInit");
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    window = glfwCreateWindow(width, height, title, nullptr, nullptr);

    if (window == nullptr) {
      glfwTerminate();
      throw std::runtime_error("Failed to create GLFW window");
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);   // Enable V-Sync
    glfwSetWindowUserPointer(window, this);
    glfwSetFramebufferSizeCallback(window, [](GLFWwindow *ref, int width,
                                              int height) {
      Window &window = *static_cast<Window *>(glfwGetWindowUserPointer(ref));
      window.onResize(width, height);
    });

    // glad: загрузка всех указателей на OpenGL-функции
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
      throw std::runtime_error("Failed to initialize GLAD");
    }
  }

  void Window::onResize(int w, int h) {
    if (h == 0) {
      // Когда окно свернуто, значение высоты может быть 0. 
      // При расчете перспективы может случиться деление на ноль и NaN в результате.
      h = 1;
    }
    this->width  = w;
    this->height = h;

    glViewport(0, 0, w, h);
  }

  void Window::onFrameChange() {
    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  void Window::close() { glfwSetWindowShouldClose(window, true); }

  bool Window::keyPressed(unsigned int code) const {
    return glfwGetKey(window, code) == GLFW_PRESS;
  }

  bool Window::isActive() const { return !glfwWindowShouldClose(window); }
} // namespace sge
