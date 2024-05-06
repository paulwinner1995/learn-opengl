#pragma once

namespace sge {
  class Application;
  class Renderer;

  class IApplicationListener {
  public:
    IApplicationListener()          = default;
    virtual ~IApplicationListener() = default;

    virtual void onInit(Application &app)          = 0;
    virtual void onFrameChange(Renderer &renderer) = 0;
  };
} // namespace sge
