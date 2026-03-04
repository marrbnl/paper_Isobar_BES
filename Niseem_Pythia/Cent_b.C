#include <iostream>
#include <fstream>
#include "TFile.h"
#include "TChain.h"
#include "TH1.h"
#include "TH2.h"
#include "TH3.h"
#include "TProfile.h"
#include "TGraph.h"
#include "TGraphErrors.h"
#include "TGraphAsymmErrors.h"
#include "TProfile.h"
#include "TProfile2D.h"
#include "TCanvas.h"
#include "TLegend.h"
#include "TLatex.h"
#include "TStyle.h"
#include "TLine.h"
#include "TComplex.h"
#include "TMath.h"
#include <vector>
#include "TRandom1.h"
#include "TRandom3.h"
#include <map>
#include <string>
#include <sstream>
#include <iterator>
#include <algorithm>
#include "TStopwatch.h"

TH1D *hNpart[100];
char hname[50];

void Cent_b()
{

  TFile weightFile("Zr_Zr_PYHIA8_019_set_0_0.root", "READ");

  for (int i = 0; i < 1; i += 1)
  { // centralityloop
    sprintf(hname, "Npart");
    TH1D *htmp0s = (TH1D *)weightFile.Get(hname);
    hNpart[i] = (TH1D *)htmp0s->Clone(hname);
    hNpart[i]->SetDirectory(0);
  }

  for (int i = 0; i < 1; i += 1)
  { // centralityloop
    cout << "==========================" << i << "===========================" << "\n";
    const int NCENT = 9;
    double cent_perc[NCENT] = {10, 20, 30, 40, 50, 60, 70, 80, 90};
    double est_perc[NCENT];
    double est_cut[NCENT];

    // Estimate the Npart cuts for the centrality percentage
    double total = 0.0;
    total = hNpart[i]->Integral();
    hNpart[i]->Scale(1. / total);

    double frac = 0.;
    int cnt = 0;

    int Nbins = hNpart[i]->GetNbinsX();
    for (int ib = 0; ib <= Nbins; ib++)
    {

      if (hNpart[i]->GetBinContent(ib) <= 1.e-4)
        continue;

      frac += hNpart[i]->GetBinContent(ib);

      if (frac >= cent_perc[cnt] / 100.)
      {
        est_perc[cnt] = frac * 100;
        est_cut[cnt] = hNpart[i]->GetBinCenter(ib);
        cnt++;
      }

      if (cnt >= NCENT)
        break;
    }

    // cout<<"const int NCENT="<<NCENT+1<<";"<<endl;
    // cout<<"const int cent_mat[NCENT+1]={0,";
    for (int i = 0; i < NCENT; i++)
    {
      // cout<<cent_perc[i]<<",";
    }
    // cout<<"\n";

    cout << "const int cent_cut[NCENT]={";
    for (int i = 0; i < NCENT; i++)
    {
      cout << est_cut[i] << ",";
    }
    cout << "\n";
  }
}
