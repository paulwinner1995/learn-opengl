// clang-format off
#include <glad/glad.h>
// clang-format on
#include <GLFW/glfw3.h>

#include "shaders/Shader.h"
#include "shaders/ShaderProgram.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

void framebufferSizeCallback(GLFWwindow *window, int width, int height);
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
  glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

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

  // Указывание вершин (и буферов) и настройка вершинных атрибутов
  float vertices[] = {
    // First triangle
    -0.8f, 0.8f, 0.0f, // A
    -0.6f, 0.4f, 0.0f, // B
    -0.1f, 0.7f, 0.0f, // C
    // Second triangle
    0.1f, -0.8f, 0.0f, // A1
    0.3f, 0.2,   0.0f, // B1
    0.8f, -0.5f, 0.0f, // C1
  };

  unsigned int VBO, VAO;
  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &VBO);

  // Сначала связываем объект вершинного массива, затем связываем и
  // устанавливаем вершинный буфер(ы), и затем конфигурируем вершинный
  // атрибут(ы)
  glBindVertexArray(VAO);

  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  // Обратите внимание, что данное действие разрешено, вызов
  // glVertexAttribPointer() зарегистрировал VBO как привязанный вершинный
  // буферный объект для вершинного атрибута, так что после этого мы можем
  // спокойно выполнить отвязку
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  // Вы можете отменить привязку VAO после этого, чтобы другие вызовы VAO
  // случайно не изменили этот VAO (но подобное довольно редко случается).
  // Модификация других VAO требует вызова glBindVertexArray(), поэтому мы
  // обычно не снимаем привязку VAO (или VBO), когда это не требуется напрямую
  glBindVertexArray(0);

  // Раскомментируйте следующую строку для отрисовки полигонов в режиме каркаса
  // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

  // Цикл рендеринга
  while (!glfwWindowShouldClose(window)) {
    // Обработка ввода
    processInput(window);

    // Выполнение рендеринга
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    program.use();
    /*
     поскольку у нас есть только один VAO, то нет необходимости связывать его
     каждый раз (но мы сделаем это, чтобы всё было немного организованнее)
     */
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    // glfw: обмен содержимым front- и back-буферов. Отслеживание событий
    // ввода/вывода (была ли нажата/отпущена кнопка, перемещен курсор мыши и
    // т.п.)
    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  // Опционально: освобождаем все ресурсы, как только они выполнили свое
  // предназначение
  glDeleteVertexArrays(1, &VAO);
  glDeleteBuffers(1, &VBO);
  // glfw: завершение, освобождение всех ранее задействованных GLFW-ресурсов
  glfwTerminate();
  return 0;
}

// Обработка всех событий ввода: запрос GLFW о нажатии/отпускании клавиш на
// клавиатуре в данном кадре и соответствующая обработка данных событий
void processInput(GLFWwindow *window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);
}

// glfw: всякий раз, когда изменяются размеры окна (пользователем или
// операционной системой), вызывается данная callback-функция
void framebufferSizeCallback(GLFWwindow *window, int width, int height) {
  // Убеждаемся, что окно просмотра соответствует новым размерам окна.
  // Обратите внимание, высота окна на Retina-дисплеях будет значительно больше,
  // чем указано в программе
  glViewport(0, 0, width, height);
  std::cout << "test";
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
    std::cout << "ERROR::FILE_NOT_SUCCESFULLY_READ:" << e.code() << std::endl;
  }
}
