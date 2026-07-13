#ifndef PARTICLE_H
#define PARTICLE_H
#include "ResonanceType.h"
class Particle {
 public:
  Particle(const char* name, double px, double py, double pz);
  // Default constructor
  Particle();
  int GetIndex() const;
  static void AddParticleType(const char* name, const double mass,
                              const int charge, const double width = 0);
  // Setters
  void SetIndex(int index);
  void SetIndex(const char* name);
  void SetP(double px, double py, double pz);
  // Printers
  static void PrintArray();
  void PrintData() const;
  // Getters
  double GetPx() const;
  double GetPy() const;
  double GetPz() const;
  double GetMass() const;
  double GetCharge() const;
  double GetEnergy() const;

  double InvMass(Particle& p);  // massa invariante
  int Decay2body(Particle& dau1, Particle& dau2) const;

 private:
  static const int fMaxNumParticleType =
      10;  // hyp generare 10 tipi di particelle
  static ParticleType*
      ParticleType_[fMaxNumParticleType];  // array di puntatori a ParticleType
                                           // di tipo static

  static int
      fNParticleType;  // contatore del numero di elementi non nulli nell’array
  int fIndex;
  double Px_;
  double Py_;
  double Pz_;
  static int FindParticle(const char* name);
  void Boost(double bx, double by, double bz);
};

#endif