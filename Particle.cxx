#include "Particle.h"

#include <cmath>
#include <cstdlib>  //for RAND_MAX
#include <iostream>

Particle::Particle(const char* name, double px = 0, double py = 0,
                   double pz = 0)
    : fIndex(FindParticle(name)), Px_(px), Py_(py), Pz_(pz) {
  if (fIndex == -1) {
    std::cout << "There's no correspondence" << std::endl;
  }
};  

Particle::Particle() : fIndex(-1), Px_(0), Py_(0), Pz_(0) {}

ParticleType*
    Particle::ParticleType_[Particle::fMaxNumParticleType];  // array a
//  ParticleType
int Particle::fNParticleType = 0;  // contatore
int Particle::FindParticle(const char* name) {
  int correspondence = -1;  
  for (int i = 0; i < fNParticleType; i++) {
    if (ParticleType_[i]->GetName() == name) {
      correspondence = i;
    }
  }
  return correspondence;
}
int Particle::GetIndex() const { return fIndex; };

void Particle::AddParticleType(const char* name, const double mass,
                               const int charge, const double width) {
  if (FindParticle(name) != -1) {
    std::cout << "Particle is already inside the array" << std::endl;
  } else if (fNParticleType == fMaxNumParticleType) {
    std::cout << "Array is full" << std::endl;
  } else {
    if (width > 0) {
      ParticleType_[fNParticleType] =
          new ResonanceType(name, mass, charge, width);
      fNParticleType++;
    } else {
      ParticleType_[fNParticleType] = new ParticleType(name, mass, charge);
      fNParticleType++;
    }
  }
}
void Particle::SetIndex(int index) {
  if (index > fNParticleType) {
    std::cout
        << "There's no ParticleType set inside the array in the given index"
        << std::endl;
  } else {
    fIndex = index;
  }
}

void Particle::SetIndex(const char* name) {
  if (FindParticle(name) != -1) {
    fIndex = FindParticle(name);
  } else {
    std::cout << "There's no correspondence between the given name and the "
                 "ones inside the array"
              << std::endl;
  }
}

void Particle::PrintArray() {
  std::cout << "Particle type list :" << std::endl;
  for (int i = 0; i < fNParticleType; i++) {
    ParticleType_[i]->PrintData();
  }
}
void Particle ::PrintData() const {
  ParticleType_[fIndex]->PrintData();
  std::cout << "Index :" << GetIndex() << std::endl;
  std::cout << "Px:" << Px_ << std::endl;
  std::cout << "Py:" << Py_ << std::endl;
  std::cout << "Pz:" << Pz_ << std::endl;
}
double Particle::GetPx() const { return Px_; }
double Particle::GetPy() const { return Py_; }
double Particle::GetPz() const { return Pz_; }
double Particle::GetMass() const { return ParticleType_[fIndex]->GetMass(); }
double Particle::GetCharge() const {
  return ParticleType_[fIndex]->GetCharge();
}
double Particle::GetEnergy() const {
  return sqrt(pow(GetMass(), 2) + pow(Px_, 2) + pow(Py_, 2) +
              pow(Pz_, 2));  // c=1
}

void Particle::SetP(double px, double py, double pz) {
  Px_ = px;
  Py_ = py;
  Pz_ = pz;
}
double Particle::InvMass(Particle& p) {
  return sqrt(pow(GetEnergy() + p.GetEnergy(), 2) -
              (pow(Px_ + p.GetPx(), 2) + pow(Py_ + p.GetPy(), 2) +
               pow(Pz_ + p.GetPz(), 2)));
}
// Decay in two particles
int Particle::Decay2body(Particle& dau1, Particle& dau2) const {
  if (GetMass() == 0.0) {
    printf("Decayment cannot be preformed if mass is zero\n");
    return 1;
  }

  double massMot = GetMass();
  double massDau1 = dau1.GetMass();
  double massDau2 = dau2.GetMass();

  if (fIndex > -1) {  // add width effect

    // gaussian random numbers

    float x1, x2, w, y1;

    double invnum = 1. / RAND_MAX;
    do {
      x1 = 2.0 * rand() * invnum - 1.0;
      x2 = 2.0 * rand() * invnum - 1.0;
      w = x1 * x1 + x2 * x2;
    } while (w >= 1.0);

    w = sqrt((-2.0 * log(w)) / w);
    y1 = x1 * w;

    massMot += ParticleType_[fIndex]->GetWidth() * y1;
  }

  if (massMot < massDau1 + massDau2) {
    printf(
        "Decayment cannot be preformed because mass is too low in this "
        "channel\n");
    return 2;
  }

  double pout =
      sqrt(
          (massMot * massMot - (massDau1 + massDau2) * (massDau1 + massDau2)) *
          (massMot * massMot - (massDau1 - massDau2) * (massDau1 - massDau2))) /
      massMot * 0.5;

  double norm = 2 * M_PI / RAND_MAX;

  double phi = rand() * norm;
  double theta = rand() * norm * 0.5 - M_PI / 2.;
  dau1.SetP(pout * sin(theta) * cos(phi), pout * sin(theta) * sin(phi),
            pout * cos(theta));
  dau2.SetP(-pout * sin(theta) * cos(phi), -pout * sin(theta) * sin(phi),
            -pout * cos(theta));

  double energy = sqrt(Px_ * Px_ + Py_ * Py_ + Pz_ * Pz_ + massMot * massMot);

  double bx = Px_ / energy;
  double by = Py_ / energy;
  double bz = Pz_ / energy;

  dau1.Boost(bx, by, bz);
  dau2.Boost(bx, by, bz);

  return 0;
}
void Particle::Boost(double bx, double by, double bz)

{
  double energy = GetEnergy();

  // Boost this Lorentz vector
  double b2 = bx * bx + by * by + bz * bz;
  double gamma = 1.0 / sqrt(1.0 - b2);
  double bp = bx * Px_ + by * Py_ + bz * Pz_;
  double gamma2 = b2 > 0 ? (gamma - 1.0) / b2 : 0.0;

  Px_ += gamma2 * bp * bx + gamma * bx * energy;
  Py_ += gamma2 * bp * by + gamma * by * energy;
  Pz_ += gamma2 * bp * bz + gamma * bz * energy;
}
