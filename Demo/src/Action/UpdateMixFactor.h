#pragma once

#include "Material/MixTextureMaterial.h"
#include "SGE/Action/Command.h"

using namespace sge;

class UpdateMixFactor final : public ICommand {
private:
  MixTextureMaterial *material;
  const float         step;

public:
  UpdateMixFactor(MixTextureMaterial &material, float step);
  ~UpdateMixFactor() override;

  void execute() override;
};
