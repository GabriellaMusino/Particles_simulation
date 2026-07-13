#include "ParticleType.h"

#include <iostream>

ParticleType::ParticleType(const char* name, const double mass,
                           const int charge)
    : Name_(name), Mass_(mass), Charge_(charge) {}
const char* ParticleType::GetName() const { return Name_; }
 double ParticleType::GetMass() const { return Mass_; }
 int ParticleType::GetCharge() const { return Charge_; }
 double ParticleType::GetWidth() const {return 0;}
void ParticleType::PrintData() const {
  std::cout << "Name:" << Name_ << std::endl
            << "Mass:" << Mass_ << std::endl
            << "Charge:" << Charge_ << std::endl;
}
