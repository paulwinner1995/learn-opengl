#pragma once

class GLFWwindow;

namespace sge {
  class Window {
  private:
    GLFWwindow  *window;
    const char  *title;
    int width;
    int height;

  public:
    Window(const char *title, int width, int height);
    ~Window();

    void onFrameChange();
    void close();

    bool keyPressed(unsigned int code) const;
    bool isActive() const;

  private:
    void init();
    void onResize(int w, int h);
  };
} // namespace sge
