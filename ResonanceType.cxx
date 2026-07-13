#include "ResonanceType.h"

#include <iostream>
ResonanceType::ResonanceType(const char* name, const double mass,
                             const int charge, const double width)
    : ParticleType(name, mass, charge), Width_(width){};
double ResonanceType::GetWidth() const { return Width_; }
void ResonanceType::PrintData() const {
  ParticleType::PrintData();
  std::cout << "Width:" << Width_ << std::endl;
}
