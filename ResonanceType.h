#ifndef RESONANCETYPE_H
#define RESONANCETYPE_H
#include "ParticleType.h"
class ResonanceType : public ParticleType {
 public:
  ResonanceType(const char* name, const double mass, const int charge,
                const double width);

  double GetWidth() const;
  void PrintData() const;

 private:
  const double Width_;
};

#endif