#include <cmath>

#include "Particle.h"
#include "TFile.h"
#include "TH1F.h"
#include "TROOT.h"
#include "TRandom.h"
// includere gli elementi di root
void Main() {
  Particle::AddParticleType("pione +", 0.13957, +1, 0);
  Particle::AddParticleType("pione -", 0.13957, -1, 0);
  Particle::AddParticleType("kaone +", 0.49367, +1, 0);
  Particle::AddParticleType("kaone -", 0.49367, -1, 0);
  Particle::AddParticleType("protone +", 0.93827, +1, 0);
  Particle::AddParticleType("protone -", 0.93827, -1, 0);
  Particle::AddParticleType("k*", 0.89166, 0, 0.050);
  // cariche espresse in unità di carica (valore assoluto) dell’elettrone
  // masse/larghezze sonoin unità GeV/c2
  gRandom->SetSeed();

  int n_events = 1E5;
  Particle EventParticles[120];
  double phi = 0;
  double theta = 0;
  double p = 0;
  double x = 0;
  double y = 0;
  int KStarCounter = 0;

  TFile *file = new TFile("Particle_Collision_Simulation.root", "RECREATE");
  // istogrammi delle proprietà delle particelle
  TH1F *h_p = new TH1F("h_p", "Momentum", 1000, 0, 10);
  TH1F *h_phi = new TH1F("h_phi", "Azimuth angle", 100, 0, 2 * M_PI + 1);
  TH1F *h_theta = new TH1F("h_theta", "Polar angle", 50, 0, M_PI + 1);
  TH1F *h_energy = new TH1F("h_energy", "Energy", 1000, 0, 10);
  TH1F *h_ptrans = new TH1F("h_ptrans", "Momentum Transversal", 1000, 0, 10);
  TH1F *h_particle = new TH1F("h_particle", "Particle Type", 7, 1, 8);
  TH1F *h_imctot =
      new TH1F("h_imctot", "Invariant Mass of all Particles(concordant charge)",
               100, 0, 4);
  h_imctot->Sumw2();
  TH1F *h_imdtot = new TH1F(
      "h_imdtot", "Invariant Mass of all Particles(discordant charge )", 100, 0,
      4);
  h_imdtot->Sumw2();
  TH1F *h_imc = new TH1F("h_imc", "Invariant Mass pi and k (concordant charge)",
                         100, 0, 4);
  h_imc->Sumw2();
  TH1F *h_imd = new TH1F("h_imd", "Invariant Mass pi and k (discordant  charge)",
                         100, 0, 4);
  h_imd->Sumw2();
  TH1F *h_imcontrol =
      new TH1F("h_imcontrol", "Invariant Mass Control ", 100, 0, 4);
  h_imcontrol->Sumw2();  

  for (int i = 0; i < n_events; i++) {
    KStarCounter = 0;
    for (int j = 0; j < 100;
         j++) {  // generazione di 100 particelle per ogni ciclo
      phi = gRandom->Uniform(0., 2 * M_PI);  // angolo azimutale
      h_phi->Fill(phi);
      theta = gRandom->Uniform(0., M_PI);  // angolo polare
      h_theta->Fill(theta);
      p = gRandom->Exp(1);  // modulo dell'impulso
      h_p->Fill(p);
      EventParticles[j].SetP(p * sin(theta) * cos(phi),
                             p * sin(theta) * sin(phi), p * cos(theta));
      x = gRandom->Rndm();
      y = gRandom->Rndm();
      if (x < 0.4) {
        EventParticles[j].SetIndex("pione +");
        h_particle->Fill(1);
      }
      // 40% pione +
      else if (x < 0.8) {
        EventParticles[j].SetIndex("pione -");
        h_particle->Fill(2);
      }
      // 40% pione -
      else if (x < 0.85) {
        EventParticles[j].SetIndex("kaone +");
        h_particle->Fill(3);
      }
      // 5% kaone +
      else if (x < 0.90) {
        EventParticles[j].SetIndex("kaone -");
        h_particle->Fill(4);
      }
      // 5% kaone -
      else if (x < 0.945) {
        EventParticles[j].SetIndex("protone +");
        h_particle->Fill(5);
      }
      // 4,5% protone+
      else if (x < 0.99) {
        EventParticles[j].SetIndex("protone -");
        h_particle->Fill(6);
      }
      // 4,5% protone-
      else {
        EventParticles[j].SetIndex("k*");  // 1% rimanente k*
        h_particle->Fill(7);

        if (y < 0.5) {
          EventParticles[100 + KStarCounter * 2].SetIndex("pione +");
          EventParticles[101 + KStarCounter * 2].SetIndex(
              "kaone -");  // decadimento pione+ kaone -
        } else {
          EventParticles[100 + KStarCounter * 2].SetIndex("pione -");
          EventParticles[101 + KStarCounter * 2].SetIndex("kaone +");
          // decadimento pione- kaone +
        }
        EventParticles[j].Decay2body(EventParticles[100 + KStarCounter * 2],
                                     EventParticles[101 + KStarCounter * 2]);
        h_imcontrol->Fill(EventParticles[100 + KStarCounter * 2].InvMass(
            EventParticles[101 + KStarCounter * 2]));
        KStarCounter++;
      }
      h_energy->Fill(EventParticles[j].GetEnergy());
      h_ptrans->Fill(sqrt(pow(EventParticles[j].GetPx(), 2) +
                          pow(EventParticles[j].GetPy(), 2)));
    }
    for (int m = 0; m < 99 + KStarCounter * 2;
         m++) {  // due loop con un indice fisso e uno che scorre
                 // non può andare oltre 100 + le figlie di k*
      for (int n = m + 1; n < 100 + KStarCounter * 2; n++) {

        // cariche concordi
        if (EventParticles[m].GetCharge() * EventParticles[n].GetCharge() >
            0) {  // inveriante di massa con carica concorde
          h_imctot->Fill(EventParticles[m].InvMass(EventParticles[n]));
          if ((EventParticles[m].GetIndex() == 0 &&  // pione+
               EventParticles[n].GetIndex() == 2)    //kaone +
              || (EventParticles[m].GetIndex() == 1 &&   // pione-
               EventParticles[n].GetIndex() == 3)) {  // kaone -
            h_imc->Fill(EventParticles[m].InvMass(EventParticles[n]));
          }
        }

        //cariche discordi
        else if (EventParticles[m].GetCharge() * EventParticles[n].GetCharge() <
                 0) {  // inveriante di massa con carica discorde
          h_imdtot->Fill(EventParticles[m].InvMass(EventParticles[n]));
          if ((EventParticles[m].GetIndex() == 0 &&  // pione+
               EventParticles[n].GetIndex() == 3)    //kaone -
              || (EventParticles[m].GetIndex() == 1 &&   // pione-
               EventParticles[n].GetIndex() == 2)) {  // kaone +
            h_imd->Fill(EventParticles[m].InvMass(EventParticles[n]));
          }
        } 
      }
    }
  }
  file->cd();
  file->Write();
  file->Close();
}
