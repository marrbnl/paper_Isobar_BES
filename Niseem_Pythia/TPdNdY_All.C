#include "TCanvas.h"
#include "TChain.h"
#include "TComplex.h"
#include "TFile.h"
#include "TGraph.h"
#include "TGraphAsymmErrors.h"
#include "TGraphErrors.h"
#include "TH1.h"
#include "TH2.h"
#include "TH3.h"
#include "TLatex.h"
#include "TLegend.h"
#include "TLine.h"
#include "TMath.h"
#include "TProfile.h"
#include "TProfile2D.h"
#include "TRandom1.h"
#include "TRandom3.h"
#include "TStopwatch.h"
#include "TStyle.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <sstream>
#include <string>
#include <vector>

TProfile *dNdYp[10][20];
TH1D *Multx[10];
TProfile *TNpart[10];

char hname[50];
char hname0[50];
char hname1[50];

double calculateBeamRapidity(double sqrt_sNN, int A) {
  const double protonMass = 0.938; // Proton mass in GeV/c²
  double beamRapidity = std::acosh(sqrt_sNN / (2.0 * protonMass));
  return beamRapidity;
}

int Ncent = 7;

double  Centrality[7]={ 5.0, 15.0, 25.0, 35.0, 50.0, 70.0, 90.0};
int Cint0[7] = {10, 9, 8, 6,  5,  3,  1};
int Cint1[7] = {11, 10, 9, 8, 7, 5, 3};


void TPdNdY_All() {
  int BJ = 1;
  // std::cout << "Enter the BJ OFF or ON: (0, 1): " << "\n";
  // std::cin >> BJ;

  int enn;
  std::cout << "Enter the energy: (200, 62, 39, 27, 19): " << "\n";
  std::cin >> enn;

  int Cent = 0;
  // std::cout << "Enter the centrality bins: 0 for [0--20] and 1 for [60--80]:
  // "
  //           << "\n";
  // std::cin >> Cent;

  double etaB = 0.0;

  if (enn == 200)
    etaB = calculateBeamRapidity(200.0, 197);
  else if (enn == 62)
    etaB = calculateBeamRapidity(62.2, 197);
  else if (enn == 39)
    etaB = calculateBeamRapidity(39.0, 197);
  else if (enn == 27)
    etaB = calculateBeamRapidity(27.0, 197);
  else if (enn == 19)
    etaB = calculateBeamRapidity(19.6, 197);
  else {
    std::cout << "Incorrect energy" << "\n";
    return;
  }
  //-------------------------------------------------
  if (BJ == 0) {
    if (enn == 200) {
      sprintf(hname0, "Zr_Zr_PYHIA8_200_set_0_0.root");
    } else if (enn == 62) {
      sprintf(hname0, "Zr_Zr_PYHIA8_062_set_0_0.root");
    } else if (enn == 39) {
      sprintf(hname0, "Zr_Zr_PYHIA8_039_set_0_0.root");
    } else if (enn == 27) {
      sprintf(hname0, "Zr_Zr_PYHIA8_027_set_0_0.root");
    } else if (enn == 19) {
      sprintf(hname0, "Zr_Zr_PYHIA8_019_set_0_0.root");
    } else {
      std::cout << "Incorrect energy" << "\n";
      return;
    }
  } else if (BJ == 1) {
    if (enn == 200) {
      sprintf(hname0, "Zr_Zr_PYHIA8_200_set_1_1.root");
    } else if (enn == 62) {
      sprintf(hname0, "Zr_Zr_PYHIA8_062_set_1_1.root");
    } else if (enn == 39) {
      sprintf(hname0, "Zr_Zr_PYHIA8_039_set_1_1.root");
    } else if (enn == 27) {
      sprintf(hname0, "Zr_Zr_PYHIA8_027_set_1_1.root");
    } else if (enn == 19) {
      sprintf(hname0, "Zr_Zr_PYHIA8_019_set_1_1.root");
    } else {
      std::cout << "Incorrect energy" << "\n";
      return;
    }
  } else {
    std::cout << "Incorrect BJ" << "\n";
    return;
  }

  TFile weightFile1(hname0, "READ");
  //-------------------------------------------------
  for (int i = 0; i < 10; i += 1) { // centralityloop
    sprintf(hname, "TPdNdeta_%d", i);
    TProfile *htmp1s = (TProfile *)weightFile1.Get(hname);
    dNdYp[0][i] = (TProfile *)htmp1s->Clone(hname);
    dNdYp[0][i]->SetDirectory(0);
  }

  sprintf(hname, "Multa");
  TH1D *htmp1x = (TH1D *)weightFile1.Get(hname);
  Multx[0] = (TH1D *)htmp1x->Clone(hname);
  Multx[0]->SetDirectory(0);

  sprintf(hname, "TPNpart");
  TProfile *htmp1y = (TProfile *)weightFile1.Get(hname);
  TNpart[0] = (TProfile *)htmp1y->Clone(hname);
  TNpart[0]->SetDirectory(0);
  //-------------------------------------------------
  //-------------------------------------------------
  weightFile1.Close();
  //-------------------------------------------------

  if (BJ == 0) {
    if (enn == 200) {
      sprintf(hname1, "Ru_Ru_PYHIA8_200_set_0_0.root");
    } else if (enn == 62) {
      sprintf(hname1, "Ru_Ru_PYHIA8_062_set_0_0.root");
    } else if (enn == 39) {
      sprintf(hname1, "Ru_Ru_PYHIA8_039_set_0_0.root");
    } else if (enn == 27) {
      sprintf(hname1, "Ru_Ru_PYHIA8_027_set_0_0.root");
    } else if (enn == 19) {
      sprintf(hname1, "Ru_Ru_PYHIA8_019_set_0_0.root");
    } else {
      std::cout << "Incorrect energy" << "\n";
      return;
    }
  } else if (BJ == 1) {
    if (enn == 200) {
      sprintf(hname1, "Ru_Ru_PYHIA8_200_set_1_1.root");
    } else if (enn == 62) {
      sprintf(hname1, "Ru_Ru_PYHIA8_062_set_1_1.root");
    } else if (enn == 39) {
      sprintf(hname1, "Ru_Ru_PYHIA8_039_set_1_1.root");
    } else if (enn == 27) {
      sprintf(hname1, "Ru_Ru_PYHIA8_027_set_1_1.root");
    } else if (enn == 19) {
      sprintf(hname1, "Ru_Ru_PYHIA8_019_set_1_1.root");
    } else {
      std::cout << "Incorrect energy" << "\n";
      return;
    }
  } else {
    std::cout << "Incorrect BJ" << "\n";
    return;
  }
  //-------------------------------------------------
  TFile weightFile2(hname1, "READ");
  //-------------------------------------------------
  for (int i = 0; i < 10; i += 1) { // centralityloop
    sprintf(hname, "TPdNdeta_%d", i);
    TProfile *htmp2s = (TProfile *)weightFile2.Get(hname);
    dNdYp[1][i] = (TProfile *)htmp2s->Clone(hname);
    dNdYp[1][i]->SetDirectory(0);
  }
  sprintf(hname, "Multa");
  TH1D *htmp2x = (TH1D *)weightFile2.Get(hname);
  Multx[1] = (TH1D *)htmp2x->Clone(hname);
  Multx[1]->SetDirectory(0);

  sprintf(hname, "TPNpart");
  TProfile *htmp2y = (TProfile *)weightFile2.Get(hname);
  TNpart[1] = (TProfile *)htmp2y->Clone(hname);
  TNpart[1]->SetDirectory(0);
  //-------------------------------------------------
  //-------------------------------------------------
  weightFile2.Close();
  //-------------------------------------------------
  //-------------------------------------------------
  int Nbins1 = dNdYp[0][0]->GetNbinsX();
  //-------------------------------------------------
  for (int i = 0; i < Ncent; i++) {
    //-------------------------------------------------
    double N0_pi_p = 0.0;
    double N0_pi_m = 0.0;
    double N0_kk_p = 0.0;
    double N0_kk_m = 0.0;
    double N0_pp_p = 0.0;
    double N0_pp_m = 0.0;
    double N0_nn_p = 0.0;
    double N0_nn_m = 0.0;
    //-------------------------------------------------
    double E0_pi_p = 0.0;
    double E0_pi_m = 0.0;
    double E0_kk_p = 0.0;
    double E0_kk_m = 0.0;
    double E0_pp_p = 0.0;
    double E0_pp_m = 0.0;
    double E0_nn_p = 0.0;
    double E0_nn_m = 0.0;
    //-------------------------------------------------
    double N1_pi_p = 0.0;
    double N1_pi_m = 0.0;
    double N1_kk_p = 0.0;
    double N1_kk_m = 0.0;
    double N1_pp_p = 0.0;
    double N1_pp_m = 0.0;
    double N1_nn_p = 0.0;
    double N1_nn_m = 0.0;
    //-------------------------------------------------
    double E1_pi_p = 0.0;
    double E1_pi_m = 0.0;
    double E1_kk_p = 0.0;
    double E1_kk_m = 0.0;
    double E1_pp_p = 0.0;
    double E1_pp_m = 0.0;
    double E1_nn_p = 0.0;
    double E1_nn_m = 0.0;
    //-------------------------------------------------
    double W0_00_0 = 0.0;
    double W1_00_0 = 0.0;
    //-------------------------------------------------
    for (int biny = Cint0[i]; biny < Cint1[i]; biny++) {
      //-------------------------------------------------
      double Ntot0 = 0., Ntot1 = 0.;
      Ntot0 = dNdYp[0][0]->GetBinEntries(biny);
      Ntot1 = dNdYp[1][0]->GetBinEntries(biny);
      if (Ntot0 < 1.0 || Ntot1 < 1.0)
        continue;
      //-------------------------------------------------
      N0_pi_p += dNdYp[0][0]->GetBinContent(biny) * Ntot0;
      N0_pi_m += dNdYp[0][1]->GetBinContent(biny) * Ntot0;
      N0_kk_p += dNdYp[0][2]->GetBinContent(biny) * Ntot0;
      N0_kk_m += dNdYp[0][3]->GetBinContent(biny) * Ntot0;
      N0_pp_p += dNdYp[0][4]->GetBinContent(biny) * Ntot0;
      N0_pp_m += dNdYp[0][5]->GetBinContent(biny) * Ntot0;
      N0_nn_p += dNdYp[0][6]->GetBinContent(biny) * Ntot0;
      N0_nn_m += dNdYp[0][7]->GetBinContent(biny) * Ntot0;

      E0_pi_p += pow(dNdYp[0][0]->GetBinError(biny) * Ntot0, 2);
      E0_pi_m += pow(dNdYp[0][1]->GetBinError(biny) * Ntot0, 2);
      E0_kk_p += pow(dNdYp[0][2]->GetBinError(biny) * Ntot0, 2);
      E0_kk_m += pow(dNdYp[0][3]->GetBinError(biny) * Ntot0, 2);
      E0_pp_p += pow(dNdYp[0][4]->GetBinError(biny) * Ntot0, 2);
      E0_pp_m += pow(dNdYp[0][5]->GetBinError(biny) * Ntot0, 2);
      E0_nn_p += pow(dNdYp[0][6]->GetBinError(biny) * Ntot0, 2);
      E0_nn_m += pow(dNdYp[0][7]->GetBinError(biny) * Ntot0, 2);

      N1_pi_p += dNdYp[1][0]->GetBinContent(biny) * Ntot1;
      N1_pi_m += dNdYp[1][1]->GetBinContent(biny) * Ntot1;
      N1_kk_p += dNdYp[1][2]->GetBinContent(biny) * Ntot1;
      N1_kk_m += dNdYp[1][3]->GetBinContent(biny) * Ntot1;
      N1_pp_p += dNdYp[1][4]->GetBinContent(biny) * Ntot1;
      N1_pp_m += dNdYp[1][5]->GetBinContent(biny) * Ntot1;
      N1_nn_p += dNdYp[1][6]->GetBinContent(biny) * Ntot1;
      N1_nn_m += dNdYp[1][7]->GetBinContent(biny) * Ntot1;

      E1_pi_p += pow(dNdYp[1][0]->GetBinError(biny) * Ntot1, 2);
      E1_pi_m += pow(dNdYp[1][1]->GetBinError(biny) * Ntot1, 2);
      E1_kk_p += pow(dNdYp[1][2]->GetBinError(biny) * Ntot1, 2);
      E1_kk_m += pow(dNdYp[1][3]->GetBinError(biny) * Ntot1, 2);
      E1_pp_p += pow(dNdYp[1][4]->GetBinError(biny) * Ntot1, 2);
      E1_pp_m += pow(dNdYp[1][5]->GetBinError(biny) * Ntot1, 2);
      E1_nn_p += pow(dNdYp[1][6]->GetBinError(biny) * Ntot1, 2);
      E1_nn_m += pow(dNdYp[1][7]->GetBinError(biny) * Ntot1, 2);

      W0_00_0 += Ntot0;
      W1_00_0 += Ntot1;
    }

    if (W0_00_0 == 0.0 || W1_00_0 == 0.0) {
      std::cout << "Error: W0_00_0 or W1_00_0 is 0.0" << "\n";
    } else {

      double NS0_pi_p = N0_pi_p / W0_00_0;
      double NS0_pi_m = N0_pi_m / W0_00_0;
      double NS0_kk_p = N0_kk_p / W0_00_0;
      double NS0_kk_m = N0_kk_m / W0_00_0;
      double NS0_pp_p = N0_pp_p / W0_00_0;
      double NS0_pp_m = N0_pp_m / W0_00_0;
      double NS0_nn_p = N0_nn_p / W0_00_0;
      double NS0_nn_m = N0_nn_m / W0_00_0;

      double ES0_pi_p = sqrt(E0_pi_p) / W0_00_0;
      double ES0_pi_m = sqrt(E0_pi_m) / W0_00_0;
      double ES0_kk_p = sqrt(E0_kk_p) / W0_00_0;
      double ES0_kk_m = sqrt(E0_kk_m) / W0_00_0;
      double ES0_pp_p = sqrt(E0_pp_p) / W0_00_0;
      double ES0_pp_m = sqrt(E0_pp_m) / W0_00_0;
      double ES0_nn_p = sqrt(E0_nn_p) / W0_00_0;
      double ES0_nn_m = sqrt(E0_nn_m) / W0_00_0;

      double NS1_pi_p = N1_pi_p / W1_00_0;
      double NS1_pi_m = N1_pi_m / W1_00_0;
      double NS1_kk_p = N1_kk_p / W1_00_0;
      double NS1_kk_m = N1_kk_m / W1_00_0;
      double NS1_pp_p = N1_pp_p / W1_00_0;
      double NS1_pp_m = N1_pp_m / W1_00_0;
      double NS1_nn_p = N1_nn_p / W1_00_0;
      double NS1_nn_m = N1_nn_m / W1_00_0;

      double ES1_pi_p = sqrt(E1_pi_p) / W1_00_0;
      double ES1_pi_m = sqrt(E1_pi_m) / W1_00_0;
      double ES1_kk_p = sqrt(E1_kk_p) / W1_00_0;
      double ES1_kk_m = sqrt(E1_kk_m) / W1_00_0;
      double ES1_pp_p = sqrt(E1_pp_p) / W1_00_0;
      double ES1_pp_m = sqrt(E1_pp_m) / W1_00_0;
      double ES1_nn_p = sqrt(E1_nn_p) / W1_00_0;
      double ES1_nn_m = sqrt(E1_nn_m) / W1_00_0;

      double NQZr =
          (NS0_pi_p + NS0_kk_p + NS0_pp_p) - (NS0_pi_m + NS0_kk_m + NS0_pp_m);
      double EQZr =
          sqrt((pow(ES0_pi_p, 2) + pow(ES0_kk_p, 2) + pow(ES0_pp_p, 2)) +
               (pow(ES0_pi_m, 2) + pow(ES0_kk_m, 2) + pow(ES0_pp_m, 2)));

      double NQRu =
          (NS1_pi_p + NS1_kk_p + NS1_pp_p) - (NS1_pi_m + NS1_kk_m + NS1_pp_m);
      double EQRu =
          sqrt((pow(ES1_pi_p, 2) + pow(ES1_kk_p, 2) + pow(ES1_pp_p, 2)) +
               (pow(ES1_pi_m, 2) + pow(ES1_kk_m, 2) + pow(ES1_pp_m, 2)));

      double NBZr = (NS0_pp_p + NS0_nn_p) - (NS0_pp_m + NS0_nn_m);
      double EBZr = sqrt((pow(ES0_pp_p, 2) + pow(ES0_nn_p, 2)) +
                         (pow(ES0_pp_m, 2) + pow(ES0_nn_m, 2)));

      double NBRu = (NS1_pp_p + NS1_nn_p) - (NS1_pp_m + NS1_nn_m);
      double EBRu = sqrt((pow(ES1_pp_p, 2) + pow(ES1_nn_p, 2)) +
                         (pow(ES1_pp_m, 2) + pow(ES1_nn_m, 2)));

      double NDQ = NQRu - NQZr;
      double EDQ = sqrt(pow(EQRu, 2) + pow(EQZr, 2));

      double NAB = (NBRu + NBZr) / 2.0;
      double EAB = 0.5 * sqrt(pow(EBRu, 2) + pow(EBZr, 2));

      double NDZ = 4.00;
      double NA = 96.0;

      double NRr = (NAB / NDQ) * (NDZ / NA);
      double ERr = NRr * sqrt(pow((EAB / NAB), 2.) + pow((EDQ / NDQ), 2.));

      //double Npart_0 = TNpart[0]->GetBinContent(i);

      printf("%.0f "
             " %.01s  %.4f  %.01s  %.4f "
             " %.01s  %.4f  %.01s  %.4f "
             " %.01s  %.4f  %.01s  %.4f "
             " %.01s  %.4f  %.01s  %.4f "
             " %.01s  %.4f  %.01s  %.4f "
             " %.01s  %.4f  %.01s  %.4f "
             " %.01s  %.4f  %.01s  %.4f  \n ",
             Centrality[i], " ", NQRu, " ", EQRu, " ", NQZr, " ", EQZr, " ", NBRu,
             " ", EBRu, " ", NBZr, " ", EBZr, " ", NDQ, " ", EDQ, " ", NAB, " ",
             EAB, " ", NRr, " ", ERr);
    }
  }
}