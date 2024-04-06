// clang-format off
#include <glad/glad.h>
// clang-format on
#include <GLFW/glfw3.h>

#include "geometry/BufferGeometry.h"
#include "math/Vector.h"
#include "primitives/TexCoords.h"
#include "primitives/Vertex.h"
#include "shaders/Shader.h"
#include "shaders/ShaderProgram.h"
#include "texture/Texture.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

void frameBufferSizeCallback(GLFWwindow *window, int width, int height);
void processInput(GLFWwindow *window);

void loadSourceCode(const char *filePath, std::string &sourceCode);

// Константы
const unsigned int SCR_WIDTH  = 800;
const unsigned int SCR_HEIGHT = 600;

int main() {
  // glfw: инициализация и конфигурирование
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

// Раскомментируйте данную часть кода, если используете macOS
#ifdef __APPLE__
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

  // glfw: создание окна
  GLFWwindow *window =
      glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Learn OpenGL", NULL, NULL);
  if (window == NULL) {
    std::cout << "Failed to create GLFW window" << std::endl;
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);
  glfwSetFramebufferSizeCallback(window, frameBufferSizeCallback);

  // glad: загрузка всех указателей на OpenGL-функции
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cout << "Failed to initialize GLAD" << std::endl;
    return -1;
  }

  std::string vertShader;
  std::string fragShader;

  loadSourceCode("assets/shaders/shader.vert", vertShader);
  loadSourceCode("assets/shaders/shader.frag", fragShader);

  ShaderProgram program(Shader(Shader::Type::VERTEX, vertShader.c_str()),
                        Shader(Shader::Type::FRAGMENT, fragShader.c_str()));

  // BufferGeometry triangle({Vertex(Vector(-0.5f, -0.5f)),
  //                          Vertex(Vector(0.0f, 0.5f), TexCoords(0.5f, 1.0f)),
  //                          Vertex(Vector(0.5f, -0.5f), TexCoords(1.0f))},
  //                         {0, 1, 2});
  // triangle.init();
  BufferGeometry rectangle(
      {Vertex(Vector(-0.5f, 0.5f), TexCoords(0.4f, 0.6f)),
       Vertex(Vector(0.5f, 0.5f), TexCoords(0.6f, 0.6f)),
       Vertex(Vector(0.5f, -0.5f), TexCoords(0.6f, 0.4f)),
       Vertex(Vector(-0.5f, -0.5f), TexCoords(0.4f, 0.4f))},
      {0, 1, 2, 0, 3, 2});
  rectangle.init();

  Texture woodBox("assets/textures/woodBox.jpg");
  woodBox.init();
  woodBox.setMinFilter(Texture::Filter::NEAREST);
  woodBox.setMagFilter(Texture::Filter::NEAREST);

  Texture smile("assets/textures/smile.png", true, 1);
  smile.init();
  smile.setMinFilter(Texture::Filter::NEAREST);
  smile.setMagFilter(Texture::Filter::NEAREST);

  program.apply();
  program.setUniformVariable("woodBox", woodBox.getUnit());
  program.setUniformVariable("smile", smile.getUnit());

  // Раскомментируйте следующую строку для отрисовки полигонов в режиме каркаса
  // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

  // Цикл рендеринга
  while (!glfwWindowShouldClose(window)) {
    // Обработка ввода
    processInput(window);

    // Выполнение рендеринга
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    woodBox.apply();
    smile.apply();
    rectangle.draw();
    // glfw: обмен содержимым front- и back-буферов. Отслеживание событий
    // ввода/вывода (была ли нажата/отпущена кнопка, перемещен курсор мыши и
    // т.п.)
    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  // glfw: завершение, освобождение всех ранее задействованных GLFW-ресурсов
  glfwTerminate();
  return 0;
}

// Обработка всех событий ввода: запрос GLFW о нажатии/отпускании клавиш на
// клавиатуре в данном кадре и соответствующая обработка данных событий
void processInput(GLFWwindow *window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, true);
  }
}

// glfw: всякий раз, когда изменяются размеры окна (пользователем или
// операционной системой), вызывается данная callback-функция
void frameBufferSizeCallback(GLFWwindow *window, int width, int height) {
  // Убеждаемся, что окно просмотра соответствует новым размерам окна.
  // Обратите внимание, высота окна на Retina-дисплеях будет значительно больше,
  // чем указано в программе
  glViewport(0, 0, width, height);
}

void loadSourceCode(const char *filePath, std::string &sourceCode) {
  std::ifstream sourceFile;

  sourceFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

  try {
    sourceFile.open(filePath);

    std::stringstream strStream;

    // Считываем содержимое файловых буферов в потоки
    strStream << sourceFile.rdbuf();
    sourceFile.close();

    // Конвертируем данные из потока в строковые переменные
    sourceCode = strStream.str();
  } catch (std::ifstream::failure e) {
    std::cout << "ERROR::FILE_NOT_SUCCESSFULLY_READ:" << e.code() << std::endl;
  }
}
