#pragma once

class GLFWwindow;

namespace sge {
  class Window {
  private:
    GLFWwindow  *window;
    const char  *title;
    unsigned int width;
    unsigned int height;

  public:
    Window(const char *title, unsigned int width, unsigned int height);
    ~Window();

    void onFrameChange();
    void close();

    bool keyPressed(unsigned int code) const;
    bool isActive() const;

  private:
    void init();
    void onResize(int width, int height);
  };
} // namespace sge
