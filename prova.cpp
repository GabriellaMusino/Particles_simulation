#include <iostream>

#include "ParticleType.h"
#include "ResonanceType.h"

int main() {
  // creo un'istanza di ParticleType
  const char* name1("pippo");
  const double mass1(2.5);
  const int charge1(6);

  ParticleType particle1(name1, mass1, charge1);
  std::cout << "Name1:" << particle1.GetName() << '\n';
  std::cout << "Mass1:" << particle1.GetMass() << '\n';
  std::cout << "Charge1:" << particle1.GetCharge() << '\n';
  // creo un'istanza di ResonanceType

  const char* name2("pluto");
  const double mass2(4.5);
  const int charge2(9);
  const double width(3.6);
  ResonanceType particle2(name2, mass2, charge2, width);
  std::cout << "Name2:" << particle2.GetName() << '\n';
  std::cout << "Mass2:" << particle2.GetMass() << '\n';
  std::cout << "Charge2:" << particle2.GetCharge() << '\n';
  std::cout << "Width:" << particle2.GetWidth() << '\n';
  std::cout << '\n';
  ParticleType* test[2];
  test[0] = new ParticleType("pippo", 1, 2);
  test[1] = new ResonanceType("pluto", 3, 4, 5);
  for (int i = 0; i < 2; i++) {
    test[i]->PrintData();
    std::cout << std::endl;
  }
}