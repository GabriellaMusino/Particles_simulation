#include <iostream>

#include "TCanvas.h"
#include "TF1.h"
#include "TFile.h"
#include "TH1F.h"
#include "TLegend.h"
#include "TROOT.h"
#include "TStyle.h"
#include "cmath"

void analysis() {
  gROOT->SetStyle("Plain");
  gStyle->SetCanvasColor(0);
  gStyle->SetStatBorderSize(1);
  gStyle->SetPalette(57);
  gStyle->SetOptTitle(1);
  gStyle->SetOptFit(1100);

  TFile *file = new TFile("Particle_Collision_Simulation.root");
  TH1F *h_p = (TH1F *)file->Get("h_p");
  TH1F *h_phi = (TH1F *)file->Get("h_phi");
  TH1F *h_theta = (TH1F *)file->Get("h_theta");
  TH1F *h_energy = (TH1F *)file->Get("h_energy");
  TH1F *h_ptrans = (TH1F *)file->Get("h_ptrans");
  TH1F *h_particle = (TH1F *)file->Get("h_particle");
  TH1F *h_imctot = (TH1F *)file->Get("h_imctot");
  TH1F *h_imdtot = (TH1F *)file->Get("h_imdtot");
  TH1F *h_imc = (TH1F *)file->Get("h_imc");
  TH1F *h_imd = (TH1F *)file->Get("h_imd");
  TH1F *h_imcontrol = (TH1F *)file->Get("h_imcontrol");

  /*--------------------------------------------------------------------------------------------*/

  std::cout << "Number of entries :" << std ::endl;
  std::cout << "h_p : " << h_p->GetEntries() << std ::endl;
  std::cout << "h_phi : " << h_phi->GetEntries() << std ::endl;
  std::cout << "h_theta : " << h_theta->GetEntries() << std ::endl;
  std::cout << "h_enery : " << h_energy->GetEntries() << std ::endl;
  std::cout << "h_ptrans : " << h_ptrans->GetEntries() << std ::endl;
  std::cout << "h_particle : " << h_particle->GetEntries() << std ::endl;
  std::cout << "h_imctot : " << h_imctot->GetEntries() << std ::endl;
  std::cout << "h_imdtot : " << h_imdtot->GetEntries() << std ::endl;
  std::cout << "h_imc : " << h_imc->GetEntries() << std ::endl;
  std::cout << "h_imd : " << h_imd->GetEntries() << std ::endl;
  std::cout << "h_imcontrol : " << h_imcontrol->GetEntries() << std ::endl;
  std::cout << std::endl;
  std::cout
      << "*--------------------------------------------------------------*"
      << std::endl;
  std::cout << std::endl;

  /*--------------------------------------------------------------------------------------------*/

  // testing particle generations

  std::cout << "Percentage of particles generated: " << std::endl;
  std::cout << "n° π+ : " << h_particle->GetBinContent(1) << " +/- "
            << h_particle->GetBinError(1) << std::endl;
  std::cout << "n° π- : " << h_particle->GetBinContent(2) << " +/- "
            << h_particle->GetBinError(2) << std::endl;
  std::cout << "n° k+ : " << h_particle->GetBinContent(3) << " +/- "
            << h_particle->GetBinError(3) << std::endl;
  std::cout << "n° k- : " << h_particle->GetBinContent(4) << " +/- "
            << h_particle->GetBinError(4) << std::endl;
  std::cout << "n° protons+ : " << h_particle->GetBinContent(5) << " +/- "
            << h_particle->GetBinError(5) << std::endl;
  std::cout << "n° protons- : " << h_particle->GetBinContent(6) << " +/- "
            << h_particle->GetBinError(6) << std::endl;
  std::cout << "n° k* : " << h_particle->GetBinContent(7) << " +/- "
            << h_particle->GetBinError(7) << std::endl;

  std::cout << std::endl;
  std::cout
      << "*--------------------------------------------------------------*"
      << std::endl;
  std::cout << std::endl;

  /*--------------------------------------------------------------------------------------------*/

  // Creo la canvas dove saranno disegnati tutti i miei istogrammi
  TCanvas *c_tot = new TCanvas("c", "Particle Collision Test");
  gStyle->SetCanvasColor(0);
  gStyle->SetStatBorderSize(1);
  c_tot->SetGrid(true);
  c_tot->Divide(6, 2);

  TH1F *h_tot[11] = {h_particle, h_p,   h_ptrans, h_phi, h_theta,    h_energy,
                     h_imctot,   h_imc, h_imdtot, h_imd, h_imcontrol};

  // disegno tutti gli istogrammi indistintamente
  for (int i = 0; i < 11; i++) {
    c_tot->cd(i + 1);
    h_tot[i]->Draw("HIST");
    h_tot[i]->GetYaxis()->SetTitleOffset(1.6);
    h_tot[i]->GetYaxis()->SetTitle("Occurrences");
    h_tot[i]->SetFillColor(kAzure + 6);
  }

  /*--------------------------------------------------------------------------------------------*/

  // creo la canvas con solamente le informazioni sulle particelle generate

  TCanvas *c_info = new TCanvas(
      "c_info", "Particle Collision Test | Generated particles' info");
  gStyle->SetCanvasColor(0);
  gStyle->SetStatBorderSize(1);
  c_info->SetGrid(true);
  c_info->Divide(2, 2);

  TH1F *h_info[4] = {h_particle, h_p, h_phi, h_theta};
  for (int i = 0; i < 4; i++) {
    c_info->cd(i + 1);

    // disegno ogni singolo istogramma
    h_info[i]->Draw("HIST");
    h_info[i]->GetYaxis()->SetTitleOffset(1.3);
    h_info[i]->GetYaxis()->SetTitle("Occurrences");
    h_info[i]->SetFillColor(kAzure + 6);

    /*--------------------------------------------------------------------------------------------*/

    // fit impulso
    if (i == 1) {
      std::cout << "Impulso: " << std::endl;
      TF1 *expo = new TF1("expo", "expo", 0, 10);
      expo->SetLineColor(kRed - 3);
      expo->SetLineStyle(2);
      expo->SetLineWidth(3);
      h_info[i]->Fit("expo",
                     "R");  // mettere l'opzione R permette di fittare nel
                            // range prestabilito e non su tutto il dominio
      h_info[i]->GetXaxis()->SetTitle("Momentum (GeV)");
      expo->Draw("SAME");
      std::cout << std::endl;
      std::cout << "Parameter 0: " << expo->GetParameter(0) << " +/- "
                << expo->GetParError(0) << std::endl;
      std::cout << "Parameter 1 (tau): " << expo->GetParameter(1) << " +/- "
                << expo->GetParError(1) << std::endl;
      std::cout << "Reduced Chisquare: "
                << expo->GetChisquare() / expo->GetNDF() << std::endl;
      std::cout << "Probability: " << expo->GetProb() << std::endl;

      std::cout << std::endl;
      std::cout
          << "*--------------------------------------------------------------*"
          << std::endl;
      std::cout << std::endl;

      TLegend *leg1 = new TLegend(.7, .3, .9, .5, "Momentum");
      leg1->AddEntry(h_p, "Generations");
      leg1->AddEntry(expo, "Fit");
      leg1->Draw("SAME");
    }

    /*--------------------------------------------------------------------------------------------*/

    // fit angolo azimutale
    else if (i == 2) {
      std::cout << "Azimuth angle: " << std::endl;
      TF1 *uniform_phi = new TF1("uniform_phi", "pol0", 0, 2 * M_PI);
      uniform_phi->SetLineColor(kRed - 3);
      uniform_phi->SetLineStyle(2);
      uniform_phi->SetLineWidth(3);
      h_info[i]->Fit("uniform_phi", "R");
      h_info[i]->GetXaxis()->SetTitle("phi(rad)");
      uniform_phi->Draw("SAME");

      std::cout << std::endl;
      std::cout << "Parameter 0: " << uniform_phi->GetParameter(0) << " +/- "
                << uniform_phi->GetParError(0) << std::endl;
      std::cout << "Reduced Chisquare: "
                << uniform_phi->GetChisquare() / uniform_phi->GetNDF()
                << std::endl;
      std::cout << "Probability: " << uniform_phi->GetProb() << std::endl;

      std::cout << std::endl;
      std::cout
          << "*--------------------------------------------------------------*"
          << std::endl;
      std::cout << std::endl;

      TLegend *leg2 = new TLegend(.7, .3, .9, .5, "Azimuth angle");
      leg2->AddEntry(h_phi, "Generations");
      leg2->AddEntry(uniform_phi, "Fit");
      leg2->Draw("SAME");
    }

    /*--------------------------------------------------------------------------------------------*/

    // fit angolo radiale
    else if (i == 3) {
      std::cout << "Polar angle: " << std::endl;
      TF1 *uniform_theta = new TF1("uniform_theta", "pol0", 0, M_PI - 0.1);
      uniform_theta->SetLineColor(kRed - 3);
      uniform_theta->SetLineStyle(2);
      uniform_theta->SetLineWidth(3);
      h_info[i]->Fit("uniform_theta", "R");
      h_info[i]->GetXaxis()->SetTitle("theta(rad)");
      uniform_theta->Draw("SAME");

      std::cout << std::endl;
      std::cout << "Parameter 0: " << uniform_theta->GetParameter(0) << " +/- "
                << uniform_theta->GetParError(0) << std::endl;
      std::cout << "Reduced Chisquare: "
                << uniform_theta->GetChisquare() / uniform_theta->GetNDF()
                << std::endl;
      std::cout << "Probability: " << uniform_theta->GetProb() << std::endl;

      std::cout << std::endl;
      std::cout
          << "*--------------------------------------------------------------*"
          << std::endl;
      std::cout << std::endl;
      TLegend *leg3 = new TLegend(.7, .3, .9, .5, "Polar angle");
      leg3->AddEntry(h_theta, "Generations");
      leg3->AddEntry(uniform_theta, "Fit");
      leg3->Draw("SAME");

    } else {
      h_info[i]->Draw("HIST");
    }
  }

  /*--------------------------------------------------------------------------------------------*/

  // Differenze tra gli istogrammi di massa invariante

  TH1F *im_subtract_dc_t =
      new TH1F("im_subtract_dc_t", "Disc. minus conc. particles", 100, 0, 4);
  TH1F *im_subtract_dc = new TH1F(
      "im_subtract_dc", "Disc. minus conc. pions and kaons ", 100, 0, 4);

  im_subtract_dc_t->Add(h_imdtot, h_imctot, 1, -1);
  im_subtract_dc->Add(h_imd, h_imc, 1, -1);

  /*--------------------------------------------------------------------------------------------*/

  // canvas con tutti gli invarianti di massa
  TCanvas *c_im =
      new TCanvas("c_im", "Particle Collision Test | Mass invariant");
  gStyle->SetCanvasColor(0);
  gStyle->SetStatBorderSize(1);
  c_im->SetGrid(true);
  c_im->Divide(4, 2);

  TH1F *h_im[7] = {h_imctot,         h_imc,          h_imdtot,   h_imd,
                   im_subtract_dc_t, im_subtract_dc, h_imcontrol};

  for (int i = 0; i < 7; i++) {
    c_im->cd(i + 1);
    h_im[i]->Draw("HIST");
    h_im[i]->GetYaxis()->SetTitleOffset(1.7);
    h_im[i]->GetYaxis()->SetTitle("Occurrences");
    h_im[i]->SetFillColor(kAzure + 6);
  }

  /*--------------------------------------------------------------------------------------------*/

  // canvas con gli invarianti di massa da confrontare
  TCanvas *c_im_analysis = new TCanvas(
      "c_im_analysis", "Particle Collision Test | Mass invariant analysis");
  gStyle->SetCanvasColor(0);
  gStyle->SetStatBorderSize(1);
  c_im_analysis->SetGrid(true);
  c_im_analysis->Divide(2, 2);

  TH1F *h_im_analysis[3] = {im_subtract_dc_t, im_subtract_dc, h_imcontrol};

  TF1 *gaus = new TF1("gaus", "gaus(0)", 0., 4.);
  gaus->SetLineColor(kRed - 3);
  gaus->SetLineStyle(2);
  gaus->SetLineWidth(3);
  TLegend *leg4 = new TLegend(.6, .4, .9, .6, "Disc. minus conc. particles");
  TLegend *leg5 = new TLegend(.6, .4, .9, .6, "Disc. minus conc. pi and k");
  TLegend *leg6 = new TLegend(.6, .4, .9, .6, "Invariant mass contriol");
  TLegend *leg[3] = {leg4, leg5, leg6};

  for (int i = 0; i < 3; i++) {
    c_im_analysis->cd(i + 1);

    std::cout << "Gaussian fit of " << h_im_analysis[i]->GetName() << ": "
              << std::endl;
    std::cout << std::endl;

    h_im_analysis[i]->Draw("HIST");
    h_im_analysis[i]->GetYaxis()->SetTitleOffset(1.3);
    h_im_analysis[i]->GetXaxis()->SetTitle("Mass (GeV/c^2)");
    h_im_analysis[i]->GetYaxis()->SetTitle("Occurrences");
    h_im_analysis[i]->SetFillColor(kAzure + 6);
    h_im_analysis[i]->Fit("gaus", "R");
    gaus->Draw("SAME");

    std::cout << std::endl;
    std::cout << "Mass K* (Mean): " << gaus->GetParameter(1) << " +/- "
              << gaus->GetParError(1) << std::endl;
    std::cout << "Width K* (RMS): " << gaus->GetParameter(2) << " +/- "
              << gaus->GetParError(2) << std::endl;
    std::cout << "Amplitude: " << gaus->GetParameter(0) << " +/- "
              << gaus->GetParError(0) << std::endl;
    std::cout << "Reduced Chisquare: " << gaus->GetChisquare() / gaus->GetNDF()
              << std::endl;
    std::cout << "Probability: " << gaus->GetProb() << std::endl;

    std::cout << std::endl;
    std::cout
        << "*--------------------------------------------------------------*"
        << std::endl;
    std::cout << std::endl;

    leg[i]->AddEntry(h_im_analysis[i]->GetName(), "Generations");
    leg[i]->AddEntry(gaus, "Fit");
    leg[i]->Draw("SAME");

    /*--------------------------------------------------------------------------------------------*/

    // Salvo tutte le canvas in formato .pdf .C e .root

    c_tot->Print("c_tot.pdf");
    c_tot->Print("c_tot.C");
    c_tot->Print("c_tot.root");

    c_info->Print("c_info.pdf");
    c_info->Print("c_info.C");
    c_info->Print("c_info.root");

    c_im->Print("c_im.pdf");
    c_im->Print("c_im.C");
    c_im->Print("c_im.root");

    c_im_analysis->Print("c_im_analysis.pdf");
    c_im_analysis->Print("c_im_analysis.C");
    c_im_analysis->Print("c_im_analysis.root");
  }
}
