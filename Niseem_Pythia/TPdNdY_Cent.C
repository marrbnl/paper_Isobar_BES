#include "TCanvas.h"
#include "TChain.h"
#include "TComplex.h"
#include "TF1.h"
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

TProfile *dNdYp[10][10][20];
TH1D *Multx[10][10];
TProfile *TNpart[10][10];

char hname[50];
char hname0[50];
char hname1[50];

double calculateBeamRapidity(double sqrt_sNN, int A) {
  const double protonMass = 0.938; // Proton mass in GeV/c²
  double beamRapidity = std::acosh(sqrt_sNN / (2.0 * protonMass));
  return beamRapidity;
}

double SNN[5] = {200.0, 62.2, 39.0, 27.0, 19.6};
int SNNI[5] = {200, 62, 39, 27, 19};

void DrawMultxHistograms() {
  // Draw Multx[en][0] for en from 0 to 4
  TCanvas *cMult = new TCanvas("cMult", "Multx histograms", 800, 600);
  cMult->cd();
  gPad->SetLogy(); // Optional: set log scale on y-axis

  bool firstDraw = true;
  TLegend *leg = new TLegend(0.7, 0.7, 0.9, 0.9);

  int colors[] = {kBlack, kRed, kBlue, kGreen + 2, kMagenta};

  for (int en = 0; en < 5; en++) {
    if (Multx[en][0] != nullptr) {
      // Scale by number of entries
      double nEntries = Multx[en][0]->GetEntries();
      if (nEntries > 0) {
        Multx[en][0]->Scale(1.0 / nEntries);
      }

      Multx[en][0]->SetLineColor(colors[en]);
      Multx[en][0]->SetLineWidth(2);
      Multx[en][0]->SetTitle("Multa for different energies");
      Multx[en][0]->GetXaxis()->SetTitle("Multiplicity");
      Multx[en][0]->GetYaxis()->SetTitle("Normalized Entries");

      if (firstDraw) {
        Multx[en][0]->Draw();
        firstDraw = false;
      } else {
        Multx[en][0]->Draw("same");
      }

      char legEntry[50];
      sprintf(legEntry, "#sqrt{s_{NN}} = %.1f GeV", SNN[en]);
      leg->AddEntry(Multx[en][0], legEntry, "l");
    }
  }

  leg->Draw();
  cMult->Update();
}

//----------------------------------------------------
void TPdNdY_Cent() {
  int BJ = 1;

  double etaB[10] = {0};
  double ANQRu[10][10] = {0};
  double AEQRu[10][10] = {0};
  double ANQZr[10][10] = {0};
  double AEQZr[10][10] = {0};
  double ANBRu[10][10] = {0};
  double AEBRu[10][10] = {0};
  double ANBZr[10][10] = {0};
  double AEBZr[10][10] = {0};
  double ANDQ[10][10] = {0};
  double AEDQ[10][10] = {0};
  double ANAB[10][10] = {0};
  double AEAB[10][10] = {0};
  double ANRr[10][10] = {0};
  double AERr[10][10] = {0};
  //-------------------------------------------------
  for (int en = 0; en < 5; en++) {
    //-----------------------------------------------
    etaB[en] = calculateBeamRapidity(SNN[en], 197);
    if (en == 0) {
      sprintf(hname0, "Zr_Zr_PYHIA8_%d_set_%d_%d.root", SNNI[en], BJ, BJ);
      sprintf(hname1, "Ru_Ru_PYHIA8_%d_set_%d_%d.root", SNNI[en], BJ, BJ);
    } else {
      sprintf(hname0, "Zr_Zr_PYHIA8_0%d_set_%d_%d.root", SNNI[en], BJ, BJ);
      sprintf(hname1, "Ru_Ru_PYHIA8_0%d_set_%d_%d.root", SNNI[en], BJ, BJ);
    }
    //-----------------------------------------------
    TFile weightFile1(hname0, "READ");
    for (int i = 0; i < 10; i += 1) { // centralityloop
      sprintf(hname, "TPdNdeta_%d", i);
      TProfile *htmp1s = (TProfile *)weightFile1.Get(hname);
      dNdYp[en][0][i] = (TProfile *)htmp1s->Clone(hname);
      dNdYp[en][0][i]->SetDirectory(0);
    }

    sprintf(hname, "Multa");
    TH1D *htmp1x = (TH1D *)weightFile1.Get(hname);
    Multx[en][0] = (TH1D *)htmp1x->Clone(hname);
    Multx[en][0]->SetDirectory(0);

    sprintf(hname, "TPNpart");
    TProfile *htmp1y = (TProfile *)weightFile1.Get(hname);
    TNpart[en][0] = (TProfile *)htmp1y->Clone(hname);
    TNpart[en][0]->SetDirectory(0);

    weightFile1.Close();
    //-----------------------------------------------
    //-----------------------------------------------
    TFile weightFile2(hname1, "READ");
    for (int i = 0; i < 10; i += 1) { // centralityloop
      sprintf(hname, "TPdNdeta_%d", i);
      TProfile *htmp2s = (TProfile *)weightFile2.Get(hname);
      dNdYp[en][1][i] = (TProfile *)htmp2s->Clone(hname);
      dNdYp[en][1][i]->SetDirectory(0);
    }
    sprintf(hname, "Multa");
    TH1D *htmp2x = (TH1D *)weightFile2.Get(hname);
    Multx[en][1] = (TH1D *)htmp2x->Clone(hname);
    Multx[en][1]->SetDirectory(0);

    sprintf(hname, "TPNpart");
    TProfile *htmp2y = (TProfile *)weightFile2.Get(hname);
    TNpart[en][1] = (TProfile *)htmp2y->Clone(hname);
    TNpart[en][1]->SetDirectory(0);
    weightFile2.Close();
    //-----------------------------------------------
  }
  //-------------------------------------------------
  //DrawMultxHistograms();

  int cent0;
  cout<<"Enter Cent0"<<"\n";
  cin>>cent0;
  
  int cent1;
  cout<<"Enter Cent1"<<"\n";
  cin>>cent1;

  int count[10]={0};
  //-------------------------------------------------
  for (int en = 0; en < 5; en++) {

    count[en]=0;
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
    for (int biny = cent0; biny < cent1; ++biny) {
      //-------------------------------------------------
      double Ntot0 = 0., Ntot1 = 0.;
      Ntot0 = dNdYp[en][0][0]->GetBinEntries(biny);
      Ntot1 = dNdYp[en][1][0]->GetBinEntries(biny);
      if (Ntot0 == 0.0 || Ntot1 == 0.0)
        continue;
      //-------------------------------------------------
      N0_pi_p += dNdYp[en][0][0]->GetBinContent(biny) * Ntot0;
      N0_pi_m += dNdYp[en][0][1]->GetBinContent(biny) * Ntot0;
      N0_kk_p += dNdYp[en][0][2]->GetBinContent(biny) * Ntot0;
      N0_kk_m += dNdYp[en][0][3]->GetBinContent(biny) * Ntot0;
      N0_pp_p += dNdYp[en][0][4]->GetBinContent(biny) * Ntot0;
      N0_pp_m += dNdYp[en][0][5]->GetBinContent(biny) * Ntot0;
      N0_nn_p += dNdYp[en][0][6]->GetBinContent(biny) * Ntot0;
      N0_nn_m += dNdYp[en][0][7]->GetBinContent(biny) * Ntot0;

      E0_pi_p += pow(dNdYp[en][0][0]->GetBinError(biny) * Ntot0, 2);
      E0_pi_m += pow(dNdYp[en][0][1]->GetBinError(biny) * Ntot0, 2);
      E0_kk_p += pow(dNdYp[en][0][2]->GetBinError(biny) * Ntot0, 2);
      E0_kk_m += pow(dNdYp[en][0][3]->GetBinError(biny) * Ntot0, 2);
      E0_pp_p += pow(dNdYp[en][0][4]->GetBinError(biny) * Ntot0, 2);
      E0_pp_m += pow(dNdYp[en][0][5]->GetBinError(biny) * Ntot0, 2);
      E0_nn_p += pow(dNdYp[en][0][6]->GetBinError(biny) * Ntot0, 2);
      E0_nn_m += pow(dNdYp[en][0][7]->GetBinError(biny) * Ntot0, 2);

      N1_pi_p += dNdYp[en][1][0]->GetBinContent(biny) * Ntot1;
      N1_pi_m += dNdYp[en][1][1]->GetBinContent(biny) * Ntot1;
      N1_kk_p += dNdYp[en][1][2]->GetBinContent(biny) * Ntot1;
      N1_kk_m += dNdYp[en][1][3]->GetBinContent(biny) * Ntot1;
      N1_pp_p += dNdYp[en][1][4]->GetBinContent(biny) * Ntot1;
      N1_pp_m += dNdYp[en][1][5]->GetBinContent(biny) * Ntot1;
      N1_nn_p += dNdYp[en][1][6]->GetBinContent(biny) * Ntot1;
      N1_nn_m += dNdYp[en][1][7]->GetBinContent(biny) * Ntot1;

      E1_pi_p += pow(dNdYp[en][1][0]->GetBinError(biny) * Ntot1, 2);
      E1_pi_m += pow(dNdYp[en][1][1]->GetBinError(biny) * Ntot1, 2);
      E1_kk_p += pow(dNdYp[en][1][2]->GetBinError(biny) * Ntot1, 2);
      E1_kk_m += pow(dNdYp[en][1][3]->GetBinError(biny) * Ntot1, 2);
      E1_pp_p += pow(dNdYp[en][1][4]->GetBinError(biny) * Ntot1, 2);
      E1_pp_m += pow(dNdYp[en][1][5]->GetBinError(biny) * Ntot1, 2);
      E1_nn_p += pow(dNdYp[en][1][6]->GetBinError(biny) * Ntot1, 2);
      E1_nn_m += pow(dNdYp[en][1][7]->GetBinError(biny) * Ntot1, 2);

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

      double Npart_0 = TNpart[en][0]->GetBinContent(cent0);

      printf("%.2f "
             " %.01s  %.4f  %.01s  %.4f "
             " %.01s  %.4f  %.01s  %.4f "
             " %.01s  %.4f  %.01s  %.4f "
             " %.01s  %.4f  %.01s  %.4f "
             " %.01s  %.4f  %.01s  %.4f "
             " %.01s  %.4f  %.01s  %.4f "
             " %.01s  %.4f  %.01s  %.4f  \n ",
             etaB[en], " ", NQRu, " ", EQRu, " ", NQZr, " ", EQZr, " ", NBRu,
             " ", EBRu, " ", NBZr, " ", EBZr, " ", NDQ, " ", EDQ, " ", NAB, " ",
             EAB, " ", NRr, " ", ERr);



             ANQRu[0][count[0]] = NQRu; AEQRu[0][count[0]] = EQRu;
             ANQZr[0][count[0]] = NQZr; AEQZr[0][count[0]] = EQZr;
             ANBRu[0][count[0]] = NBRu; AEBRu[0][count[0]] = EBRu;
             ANBZr[0][count[0]] = NBZr; AEBZr[0][count[0]] = EBZr;
             ANDQ[0][count[0]]  = NDQ ; AEDQ[0][count[0]]  = EDQ ;
             ANAB[0][count[0]]  = NAB ; AEAB[0][count[0]]  = EAB ;
             ANRr[0][count[0]]  = NRr ; AERr[0][count[0]]  = ERr ;
             count[0] ++;

    }
  }




   // Prepare x-axis values (beam rapidity for each energy)
   double xvals[5];
   for (int i = 0; i < 5; i++) {
     xvals[i] = etaB[i];
   }
   
   // 1. NQRu (Net Charge Ru)
   TCanvas *cNQRu = new TCanvas("cNQRu", "Net Charge Ru", 800, 600);
   TGraphErrors *gNQRu = new TGraphErrors(count[0], xvals, ANQRu[0], nullptr, AEQRu[0]);
   gNQRu->SetTitle("Net Charge Ru;Beam Rapidity;Value");
   gNQRu->SetMarkerStyle(20);
   gNQRu->SetMarkerColor(kRed);
   gNQRu->SetLineColor(kRed);
   gNQRu->SetLineWidth(2);
   gNQRu->Draw("AP");
   TF1 *fNQRu = new TF1("fNQRu", "[0]*exp(-[1]*x)", 2.5, 5.5);
   //fNQRu->SetParameter(0, 0.0);
   //fNQRu->SetParameter(1, 0.05);
   fNQRu->SetLineColor(kRed);
   fNQRu->SetLineWidth(2);
   gNQRu->Fit(fNQRu, "R");
   printf("NQRu: Slope [1] = %.6f, Error = %.6f\n", fNQRu->GetParameter(1), fNQRu->GetParError(1));
   cNQRu->Update();
   
   // 2. NQZr (Net Charge Zr)
   TCanvas *cNQZr = new TCanvas("cNQZr", "Net Charge Zr", 800, 600);
   TGraphErrors *gNQZr = new TGraphErrors(count[0], xvals, ANQZr[0], nullptr, AEQZr[0]);
   gNQZr->SetTitle("Net Charge Zr;Beam Rapidity;Value");
   gNQZr->SetMarkerStyle(20);
   gNQZr->SetMarkerColor(kBlue);
   gNQZr->SetLineColor(kBlue);
   gNQZr->SetLineWidth(2);
   gNQZr->Draw("AP");
   TF1 *fNQZr = new TF1("fNQZr", "[0]*exp(-[1]*x)", 2.5, 5.5);
   //fNQZr->SetParameter(0, 1.0);
   //fNQZr->SetParameter(1, 0.5);
   fNQZr->SetLineColor(kBlue);
   fNQZr->SetLineWidth(2);
   gNQZr->Fit(fNQZr, "R");
   printf("NQZr: Slope [1] = %.6f, Error = %.6f\n", fNQZr->GetParameter(1), fNQZr->GetParError(1));
   cNQZr->Update();
   
  
   // 3. NBRu (Net Baryon Ru)
   TCanvas *cNBRu = new TCanvas("cNBRu", "Net Baryon Ru", 800, 600);
   TGraphErrors *gNBRu = new TGraphErrors(count[0], xvals, ANBRu[0], nullptr, AEBRu[0]);
   gNBRu->SetTitle("Net Baryon Ru;Beam Rapidity;Value");
   gNBRu->SetMarkerStyle(20);
   gNBRu->SetMarkerColor(kRed);
   gNBRu->SetLineColor(kRed);
   gNBRu->SetLineWidth(2);
   gNBRu->Draw("AP");
   TF1 *fNBRu = new TF1("fNBRu", "[0]*exp(-[1]*x)", 2.5, 5.5);
   //fNBRu->SetParameter(0, 1.0);
   //fNBRu->SetParameter(1, 0.5);
   fNBRu->SetLineColor(kRed);
   fNBRu->SetLineWidth(2);
   gNBRu->Fit(fNBRu, "R");
   printf("NBRu: Slope [1] = %.6f, Error = %.6f\n", fNBRu->GetParameter(1), fNBRu->GetParError(1));
   cNBRu->Update();
   
   // 4. NBZr (Net Baryon Zr)
   TCanvas *cNBZr = new TCanvas("cNBZr", "Net Baryon Zr", 800, 600);
   TGraphErrors *gNBZr = new TGraphErrors(count[0], xvals, ANBZr[0], nullptr, AEBZr[0]);
   gNBZr->SetTitle("Net Baryon Zr;Beam Rapidity;Value");
   gNBZr->SetMarkerStyle(20);
   gNBZr->SetMarkerColor(kBlue);
   gNBZr->SetLineColor(kBlue);
   gNBZr->SetLineWidth(2);
   gNBZr->Draw("AP");
   TF1 *fNBZr = new TF1("fNBZr", "[0]*exp(-[1]*x)", 2.5, 5.5);
   //fNBZr->SetParameter(0, 1.0);
   //fNBZr->SetParameter(1, 0.5);
   fNBZr->SetLineColor(kBlue);
   fNBZr->SetLineWidth(2);
   gNBZr->Fit(fNBZr, "R");
   printf("NBZr: Slope [1] = %.6f, Error = %.6f\n", fNBZr->GetParameter(1), fNBZr->GetParError(1));
   cNBZr->Update();
   
   // 5. NDQ (Delta Q)
   TCanvas *cNDQ = new TCanvas("cNDQ", "Delta Q", 800, 600);
   TGraphErrors *gNDQ = new TGraphErrors(count[0], xvals, ANDQ[0], nullptr, AEDQ[0]);
   gNDQ->SetTitle("Delta Q (Ru - Zr);Beam Rapidity;Value");
   gNDQ->SetMarkerStyle(20);
   gNDQ->SetMarkerColor(kGreen+2);
   gNDQ->SetLineColor(kGreen+2);
   gNDQ->SetLineWidth(2);
   gNDQ->Draw("AP");
   TF1 *fNDQ = new TF1("fNDQ", "[0]*exp(-[1]*x)", 2.5, 5.5);
   //fNDQ->SetParameter(0, 1.0);
   //fNDQ->SetParameter(1, 0.5);
   fNDQ->SetLineColor(kGreen+2);
   fNDQ->SetLineWidth(2);
   gNDQ->Fit(fNDQ, "R");
   printf("NDQ: Slope [1] = %.6f, Error = %.6f\n", fNDQ->GetParameter(1), fNDQ->GetParError(1));
   cNDQ->Update();
   
   // 6. NAB (Average Baryon)
   TCanvas *cNAB = new TCanvas("cNAB", "Average Baryon", 800, 600);
   TGraphErrors *gNAB = new TGraphErrors(count[0], xvals, ANAB[0], nullptr, AEAB[0]);
   gNAB->SetTitle("Average Baryon;Beam Rapidity;Value");
   gNAB->SetMarkerStyle(20);
   gNAB->SetMarkerColor(kMagenta);
   gNAB->SetLineColor(kMagenta);
   gNAB->SetLineWidth(2);
   gNAB->Draw("AP");
   TF1 *fNAB = new TF1("fNAB", "[0]*exp(-[1]*x)", 2.5, 5.5);
   //fNAB->SetParameter(0, 1.0);
   //fNAB->SetParameter(1, 0.5);
   fNAB->SetLineColor(kMagenta);
   fNAB->SetLineWidth(2);
   gNAB->Fit(fNAB, "R");
   printf("NAB: Slope [1] = %.6f, Error = %.6f\n", fNAB->GetParameter(1), fNAB->GetParError(1));
   cNAB->Update();
   
   // 7. NRr (R Ratio)
   TCanvas *cNRr = new TCanvas("cNRr", "R Ratio", 800, 600);
   TGraphErrors *gNRr = new TGraphErrors(count[0], xvals, ANRr[0], nullptr, AERr[0]);
   gNRr->SetTitle("R Ratio;Beam Rapidity;Value");
   gNRr->SetMarkerStyle(20);
   gNRr->SetMarkerColor(kBlack);
   gNRr->SetLineColor(kBlack);
   gNRr->SetLineWidth(2);
   gNRr->Draw("AP");
   TF1 *fNRr = new TF1("fNRr", "[0]*exp(-[1]*x)", 2.5, 5.5);
   //fNRr->SetParameter(0, 1.0);
   //fNRr->SetParameter(1, 0.5);
   fNRr->SetLineColor(kBlack);
   fNRr->SetLineWidth(2);
   gNRr->Fit(fNRr, "R");
   printf("NRr: Slope [1] = %.6f, Error = %.6f\n", fNRr->GetParameter(1), fNRr->GetParError(1));
   cNRr->Update();
  //-------------------------------------------------

  printf("%.2f "
    " %.01s  %.4f  %.01s  %.4f "
    " %.01s  %.4f  %.01s  %.4f "
    " %.01s  %.4f  %.01s  %.4f \n ",
    1.0*cent0, " ", 
    fNQRu->GetParameter(1), " ", fNQRu->GetParError(1), " ",
    fNQZr->GetParameter(1), " ", fNQZr->GetParError(1), " ",
    fNDQ->GetParameter(1)," ", fNDQ->GetParError(1));
  
}