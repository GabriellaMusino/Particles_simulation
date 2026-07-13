#include "Particle.h"
#include <iostream>
int main() {
  // aggiungo nell'array di tipi di particelle 5 particelle con nomi e
  Particle::AddParticleType("a", 1, 2, 3);
  Particle::AddParticleType("b", 3, 4, 5);
  Particle::AddParticleType("c", 6, 7);
  Particle::AddParticleType("d", 9, 10, 11);
  Particle::AddParticleType("e", 12, 13);
  // mi dovrebbe dire che esiste già la particellanenll'array e non fare nulla
  Particle::AddParticleType("e", 12, 13);

  Particle::AddParticleType("f", 12, 13);
  Particle::AddParticleType("g", 12, 13);
  Particle::AddParticleType("h", 12, 13);
  Particle::AddParticleType("i", 12, 13);
  Particle::AddParticleType("j", 12, 13);
  // siccome ho raggiunto il massimo di particelle all'interno del mio array mi
  // dovrebbe dire che ce ne sono troppe e non aggiungere nulla
  Particle::AddParticleType("k", 12, 13);

  // Provo il metodo PrintArray per vedere se mi printa bene
  Particle::PrintArray();

  Particle p1("a", 1, 2, 3);
  Particle p2("b", 0, 0, 0);
  Particle p3("t", 0, 0, 0);

  p1.PrintData();
  p2.PrintData();
  
}