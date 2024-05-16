#pragma once

#include "SGE/Material/Material.h"
#include "SGE/Render/Program.h"
#include "SGE/Texture/Texture.h"

using namespace sge;

class MixTextureMaterial : public Material {
private:
  static const int TEX_UNIT_0 = 0;
  static const int TEX_UNIT_1 = 1;

  Texture tex0;
  Texture tex1;
  Program program;
  float   factor;

public:
  MixTextureMaterial(Texture &&tex0, Texture &&tex1, float factor);
  ~MixTextureMaterial() override;

  void init() override;
  void apply() override;

  float getFactor() const { return factor; }
  void  setFactor(float f) { factor = f; }
};
