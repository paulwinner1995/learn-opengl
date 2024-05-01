#pragma once

#include "SGE/Action/Command.h"
#include "SGE/Render/Renderer.h"

using namespace sge;

class UpdateMixParam final : public ICommand {
private:
  Renderer   *renderer;
  const float step;

public:
  UpdateMixParam(Renderer *renderer, float step) :
      renderer {renderer},
      step {step} { }

  ~UpdateMixParam() override { }

  void execute() override { renderer->updateMixParam(step); }
};
