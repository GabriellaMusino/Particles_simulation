#ifndef PARTICLETYPE_H
#define PARTICLETYPE_H

class ParticleType {
 public:
  ParticleType(const char* name, const double mass, const int charge);
  const char* GetName() const;
  double GetMass() const;
  int GetCharge() const;
  virtual double GetWidth() const;
  virtual void PrintData() const;

 private:  // attributi privati nome, massa e carica della particella
  const char* Name_;
  const double Mass_;
  const int Charge_;
};

#endif
