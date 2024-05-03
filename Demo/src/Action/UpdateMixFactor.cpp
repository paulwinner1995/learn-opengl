#include "Action/UpdateMixFactor.h"

#include <iostream>

UpdateMixFactor::UpdateMixFactor(MixTextureMaterial &material, float step) :
    material {&material},
    step {step} {
  std::cout << "UpdateMixFactor::constructor" << std::endl;
}

UpdateMixFactor::~UpdateMixFactor() { 
  std::cout << "UpdateMixFactor::released" << std::endl;
}

void UpdateMixFactor::execute() {
  float factor = material->getFactor();

  factor += step;

  if (factor > 1.0f) {
    factor = 1.0f;
  }

  if (factor < 0.0f) {
    factor = 0.0f;
  }

  material->setFactor(factor);
}
