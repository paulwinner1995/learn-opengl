#include "Material/MixTextureMaterial.h"

#include <iostream>
#include <utility>

MixTextureMaterial::MixTextureMaterial(Texture &&tex0, Texture &&tex1,
                                       float factor) :
    tex0(std::move(tex0)),
    tex1(std::move(tex1)),
    factor(factor),
    ShaderMaterial("assets/shaders/default.vert",
                   "assets/shaders/mixTexture.frag") {
  std::cout << "MixTextureMaterial::constructor::default" << std::endl;
}

MixTextureMaterial::~MixTextureMaterial() {
  std::cout << "MixTextureMaterial::release" << std::endl;
}

void MixTextureMaterial::init() {
  ShaderMaterial::init();
  tex0.init();
  tex1.init();
  applyProgram();
  setUniformVariable("tex0", TEX_UNIT_0);
  setUniformVariable("tex1", TEX_UNIT_1);
}

void MixTextureMaterial::apply() {
  applyProgram();
  setUniformVariable("factor", factor);

  tex0.apply(TEX_UNIT_0);
  tex1.apply(TEX_UNIT_1);
}
