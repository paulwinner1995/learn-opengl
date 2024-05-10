#pragma once

#include "Material/MixTextureMaterial.h"
#include "SGE/Action/Command.h"
#include "SGE/Application.h"
#include "SGE/ApplicationListener.h"
#include "SGE/Geometry/BufferGeometry.h"
#include "SGE/Render/Renderer.h"
#include "SGE/Scene/Object3D.h"

using namespace sge;

class Demo : public IApplicationListener {
  Object3D *object;
  ICommand *increaseFactor;
  ICommand *decreaseFactor;

  BufferGeometry     rectangle;
  MixTextureMaterial material;
public:
  Demo();
  Demo(const Demo &src) = delete;
  Demo(Demo &&src)      = delete;
  ~Demo() override;

  void onInit(Application &app) override;
  void onFrameChange(Renderer &renderer) override;
};
