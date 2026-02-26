#include "style.C"

void fig1_part_dNdy(const int savePlot);
void fig2_dQ_vs_cent(const int savePlot);
void fig3_dQ_vs_rap(const int savePlot);
void fig4_dQ_vs_dy(const int savePlot);
void fig5_slope_vs_cent(const int savePlot);
void fig6_dQ_B_comp_gen(const int savePlot);
void fig7_dQoverB_comp_gen(const int savePlot);

//================================================
void plot_Isobar_BES()
{
  gROOT->ProcessLine("set_style()");

  //fig1_part_dNdy(1);
  //fig2_dQ_vs_cent(1);
  //fig3_dQ_vs_rap(1);
  //fig4_dQ_vs_dy(1);
  //fig5_slope_vs_cent(1);
  fig6_dQ_B_comp_gen(1);
  //fig7_dQoverB_comp_gen(1);
}

//================================================
void fig1_part_dNdy(const int savePlot)
{
  const char* sys = "Ru+Ru";
  const int nEne = 2;
  const char* energies[nEne] = {"200", "19.6"};
  const int nPart = 6;
  const char* part_names[nPart] = {"pi^{+}", "pi^{-}", "K^{+}", "K^{-}", "p", "bar{p}"};
  const char* leg_names[nPart] = {"#pi^{+}", "#pi^{-}", "K^{+}", "K^{-}", "p", "#bar{p}"};
  const int marker_style[nPart] = {20, 24, 21, 25, 34, 28};
  const int marker_color[nPart] = {kRed-3, kRed-3, kBlue-3, kBlue-3, kGreen-2, kGreen-2};
  const int nCent = 2;
  const char* cent_names[nCent] = {"0-20%", "60-80%"};

  TGraphErrors *gPartdNdy[nEne][nCent][nPart];
  for(int e=0; e<nEne; e++)
    {
      for(int i=0; i<nCent; i++)
	{
	  for(int j=0; j<nPart; j++)
	    {
	      //TFile *fin = TFile::Open(Form("inputs/urqmd_paper_202512_v2/figure1/figure1_rootfile/%s_sqrt_s_NN=%sGeV_%s_centrality=%s.root", sys, energies[e], part_names[j], cent_names[i]), "read");
	      TFile *fin;
	      if(j!=4) fin = TFile::Open(Form("inputs/urqmd_paper_202512_v2_v2/figure1/figure1_rootfile/dN divide by dy vs. rapidity, %s, sqrt(s_NN=%sGeV, particle=%s, centrality=%s.root", sys, energies[e], part_names[j], cent_names[i]), "read");
	      else     fin = TFile::Open(Form("inputs/urqmd_paper_202512_v2_v2/figure1/figure1_rootfile/dN divide by dy vs. rapidity, %s, sqrt(s_NN)=%sGeV, particle=%s, centrality=%s.root", sys, energies[e], part_names[j], cent_names[i]), "read");
	      gPartdNdy[e][i][j] = (TGraphErrors*)fin->Get("g_dN_divide_dy");
	      gPartdNdy[e][i][j] = (TGraphErrors*)fin->Get("g_dN_divide_dy");
	      gPartdNdy[e][i][j]->SetName(Form("g_dN_divide_dy_%s_%s_%s", energies[e], part_names[j], cent_names[i]));
	    }
	}
    }

  TCanvas *c = new TCanvas("c_dNdy", "c_dNdy", 1100, 700);
  c->Divide(nEne, nCent);
  TLegend *leg = new TLegend(0.16,0.72,0.5,0.93);
  leg->SetTextSize(0.055);
  leg->SetHeader(Form("UrQMD %s", sys));
  leg->SetNColumns(3);
  for(int e=0; e<nEne; e++)
    {
      for(int i=0; i<nCent; i++)
	{
	  c->cd(e*nCent+i+1);
	  gPad->SetLogy();
	  TH1F *hplot = new TH1F(Form("hplot_%d%d",e,i),";y;dN/dy", 1100, -7, 7);
	  hplot->GetYaxis()->SetRangeUser(1e-4, 5e4);
	  hplot->GetXaxis()->SetTitleSize(0.065);
	  hplot->GetXaxis()->SetLabelSize(0.05);
	  hplot->GetYaxis()->SetTitleSize(0.065);
	  hplot->GetYaxis()->SetLabelSize(0.05);
	  hplot->GetXaxis()->SetTitleOffset(0.8);
	  hplot->GetYaxis()->SetTitleOffset(0.8);
	  hplot->GetYaxis()->SetNdivisions(505);
	  hplot->Draw();
	  for(int j=0; j<nPart; j++)
	    {
	      gPartdNdy[e][i][j]->SetMarkerStyle(marker_style[j]);
	      if(marker_style[j]==34 || marker_style[j]==28)	gPartdNdy[e][i][j]->SetMarkerSize(1.5);
	      else gPartdNdy[e][i][j]->SetMarkerSize(1.0);
	      gPartdNdy[e][i][j]->SetMarkerColor(marker_color[j]);
	      gPartdNdy[e][i][j]->SetLineColor(marker_color[j]);
	      gPartdNdy[e][i][j]->Draw("samesPEZ");
	      if(e==0 && i==0) leg->AddEntry(gPartdNdy[e][i][j], leg_names[j], "P");
	    }
	  TLatex text;
	  text.SetTextSize(0.055);
	  text.DrawLatexNDC(.6,.88,Form("#sqrt{s_{NN}} = %s GeV, %s", energies[e], cent_names[i]));
	}
    }
  c->cd(1);
  leg->Draw();

  if(savePlot)
    {
      c->SaveAs(Form("figs/UrQMD_%s_particle_dNdy.pdf",sys));
      c->SaveAs(Form("figs/UrQMD_%s_particle_dNdy.png",sys));
    }
}


//================================================
void fig2_dQ_vs_cent(const int savePlot)
{
  TGraphErrors *gdQ[3];
  //TFile *fin = TFile::Open(Form("inputs/urqmd_paper_202512_v2/figure2/figure2_rootfile/isobar_sqrt_s_NN=200GeV_rapidity=(-0.500000,0.500000).root"), "read");
  TFile *fin = TFile::Open(Form("inputs/urqmd_paper_202512_v2_v2/figure2/figure2_rootfile/isobar, dq vs. centrality, sqrt(s_NN)=200GeV, rapidity=(-0.500000,0.500000).root"), "read");
  gdQ[0] = (TGraphErrors*)fin->Get("g_dq");
  gdQ[1] = (TGraphErrors*)fin->Get("g_dq_pikp");
  gdQ[2] = (TGraphErrors*)fin->Get("g_dq_r2");

  TCanvas *c = new TCanvas("c_dQ", "c_dQ", 800, 600);
  gPad->SetLogy();
  TLegend *leg = new TLegend(0.55,0.72,0.75,0.92);
  leg->SetTextSize(0.045);
  TH1F *hplot = new TH1F(Form("hplot"),";Centrality;#DeltaQ_{|y| < 0.5} = Q_{Ru+Ru} - Q_{Zr+Zr}", 20, 0, 100);
  hplot->GetYaxis()->SetRangeUser(1e-3, 10);
  hplot->GetXaxis()->SetTitleSize(0.05);
  hplot->GetXaxis()->SetLabelSize(0.045);
  hplot->GetYaxis()->SetTitleSize(0.055);
  hplot->GetYaxis()->SetLabelSize(0.045);
  hplot->GetXaxis()->SetTitleOffset(0.9);
  hplot->GetYaxis()->SetTitleOffset(1.0);
  hplot->Draw();

  const char* leg_names[3] = {"All particles", "#pi, K, p", "Double ratio with #pi, K, p"};
  const int marker_style[3] = {25, 20, 24};
  const int marker_color[3] = {kBlue-3, kGreen-2, kRed-3};
  for(int i=0; i<3; i++)
    {
      int npoints=gdQ[i]->GetN();
      for(int ipoint=0; ipoint<npoints; ipoint++)
	{
	  gdQ[i]->SetPoint(ipoint, gdQ[i]->GetX()[ipoint]*100, gdQ[i]->GetY()[ipoint]);
	  gdQ[i]->SetPointError(ipoint, gdQ[i]->GetEX()[ipoint]*100, gdQ[i]->GetEY()[ipoint]);
	}
      gdQ[i]->SetMarkerStyle(marker_style[i]);
      gdQ[i]->SetMarkerColor(marker_color[i]);
      gdQ[i]->SetLineColor(marker_color[i]);
      gdQ[i]->SetMarkerSize(2.0);
      gdQ[i]->Draw("samesPEZ");
      leg->AddEntry(gdQ[i], leg_names[i], "P");
    }
  leg->Draw();
  TLatex text;
  text.SetTextSize(0.045);
  text.DrawLatexNDC(.2,.88,"UrQMD");
  text.DrawLatexNDC(.2,.82,"Ru+Ru & Zr+Zr");
  text.DrawLatexNDC(.2,.76,"#sqrt{s_{NN}} = 200 GeV");

  if(savePlot)
    {
      c->SaveAs(Form("figs/UrQMD_dQvsCent.pdf"));
      c->SaveAs(Form("figs/UrQMD_dQvsCent.png"));
    }
}

//================================================
void fig3_dQ_vs_rap(const int savePlot)
{
  const int nEne = 2;
  const char* energies[nEne] = {"200", "19.6"};
  const int nCent = 2;
  const char* cent_names[nCent] = {"0-20%", "60-80%"};
  const int marker_style[nCent] = {20, 21};
  const int marker_color[nCent] = {kRed-3, kBlue-3};

  TGraphErrors *gdQdy[nEne][nCent];
  for(int e=0; e<nEne; e++)
    {
      for(int i=0; i<nCent; i++)
	{
	  //TFile *fin = TFile::Open(Form("inputs/urqmd_paper_202512_v2/figure3/figure3_rootfile/isobar_sqrt_s_NN=%sGeV_cen=%s.root", energies[e], cent_names[i]), "read");
	  TFile *fin = TFile::Open(Form("inputs/urqmd_paper_202512_v2_v2/figure3/figure3_rootfile/isobar, dq vs. rapidity, sqrt(s_NN)=%sGeV, centrality=%s.root", energies[e], cent_names[i]), "read");
	  gdQdy[e][i] = (TGraphErrors*)fin->Get("g_dq_r2");
	  gdQdy[e][i]->SetName(Form("gdQdy_%s_%s", energies[e], cent_names[i]));
	}
    }

  TCanvas *c = new TCanvas("c_dQdy", "c_dQdy", 1100, 500);
  c->Divide(nEne, 1);
  TLegend *leg = new TLegend(0.16,0.75,0.36,0.93);
  leg->SetTextSize(0.045);
  leg->SetHeader(Form("UrQMD, Ru+Ru & Zr+Zr"));
  for(int e=0; e<nEne; e++)
    {
      c->cd(e+1);
      gPad->SetLogy();

      TH1F *hplot = new TH1F(Form("hplot_%d",e),";y;d(#DeltaQ)/dy", 1100, -7, 7);
      hplot->GetYaxis()->SetRangeUser(5e-3, 5e2);
      hplot->GetXaxis()->SetTitleSize(0.05);
      hplot->GetXaxis()->SetLabelSize(0.04);
      hplot->GetYaxis()->SetTitleSize(0.05);
      hplot->GetYaxis()->SetLabelSize(0.04);
      hplot->Draw();
	  
      for(int i=0; i<nCent; i++)
	{
	  gdQdy[e][i]->SetMarkerSize(1.5);
	  gdQdy[e][i]->SetMarkerStyle(marker_style[i]);
	  gdQdy[e][i]->SetMarkerColor(marker_color[i]);
	  gdQdy[e][i]->SetLineColor(marker_color[i]);
	  gdQdy[e][i]->Draw("samesPEZ");
	  if(e==0) leg->AddEntry(gdQdy[e][i], cent_names[i], "P");
	}
      TLatex text;
      text.SetTextSize(0.05);
      text.DrawLatexNDC(.6,.88,Form("#sqrt{s_{NN}} = %s GeV", energies[e]));
    }
  c->cd(1);
  leg->Draw();

  if(savePlot)
    {
      c->SaveAs(Form("figs/UrQMD_dQ_vs_y.pdf"));
      c->SaveAs(Form("figs/UrQMD_dQ_vs_y.png"));
    }
}

//================================================
void fig4_dQ_vs_dy(const int savePlot)
{
  const int nCent = 2;
  const char* cent_names[nCent] = {"0-20%", "60-80%"};
  const int nsys = 3;
  const char* sys_names[nsys] = {"g_dq", "g_q_44", "g_q_40"};
  const char* leg_names[nsys] = {"#DeltaQ = Q_{Ru+Ru} - Q_{Zr+Zr}", "Q_{Ru+Ru}", "Q_{Zr+Zr}"};
  const int marker_style[nsys] = {20, 24, 25};
  const int marker_color[nsys] = {kRed-3, kBlue-3, kMagenta-2};

  TGraphErrors *gdQdy[nCent][nsys];
  for(int i=0; i<nCent; i++)
    {
      TFile *fin = TFile::Open(Form("inputs/urqmd_paper_202512_v2_v2/figure4/rootfile_figure4/isobar q,dq vs. beam rapidity, centrality=%s_rapidity=(-0.500000,0.500000).root", cent_names[i]), "read");
      for(int s=0; s<nsys; s++)
	{
	  gdQdy[i][s] = (TGraphErrors*)fin->Get(Form("%s", sys_names[s]));
	  gdQdy[i][s]->SetName(Form("%s_%s", sys_names[s], cent_names[i]));
	}
    }

  TCanvas *c = new TCanvas("c_dQdy", "c_dQdy", 1100, 500);
  c->Divide(nCent, 1);
  TLegend *leg = new TLegend(0.16,0.7,0.36,0.93);
  leg->SetTextSize(0.045);
  leg->SetHeader(Form("UrQMD"));
  for(int i=0; i<nCent; i++)
    {
      c->cd(i+1);
      gPad->SetLogy();

      TH1F *hplot = new TH1F(Form("hplot_%d",i),";#Deltay = y_{beam} - y_{Q};#DeltaQ_{|y| < 0.5}", 1100, 2, 7);
      if(i==0) hplot->GetYaxis()->SetRangeUser(5e-2, 5e2);
      if(i==1) hplot->GetYaxis()->SetRangeUser(5e-3, 5e1);
      hplot->GetXaxis()->SetTitleSize(0.055);
      hplot->GetXaxis()->SetLabelSize(0.045);
      hplot->GetYaxis()->SetTitleSize(0.055);
      hplot->GetYaxis()->SetLabelSize(0.045);
      hplot->GetXaxis()->SetTitleOffset(0.9);
      hplot->GetYaxis()->SetTitleOffset(0.9);
      hplot->Draw();
	  
      for(int s=0; s<nsys; s++)
	{
	  gdQdy[i][s]->SetMarkerSize(2.0);
	  gdQdy[i][s]->SetMarkerStyle(marker_style[s]);
	  gdQdy[i][s]->SetMarkerColor(marker_color[s]);
	  gdQdy[i][s]->SetLineColor(marker_color[s]);
	  gdQdy[i][s]->Draw("samesPEZ");
	  if(i==0) leg->AddEntry(gdQdy[i][s], leg_names[s], "P");
	}
      TLatex text;
      text.SetTextSize(0.05);
      text.DrawLatexNDC(.75,.88,Form("%s", cent_names[i]));
    }
  c->cd(1);
  leg->Draw();

  if(savePlot)
    {
      c->SaveAs(Form("figs/UrQMD_dQ_vs_dy.pdf"));
      c->SaveAs(Form("figs/UrQMD_dQ_vs_dy.png"));
    }
}

//================================================
void fig5_slope_vs_cent(const int savePlot)
{
  const int ngen = 3;
  const char* gen_names[ngen] = {"UrQMD", "PYTHIA8 w/ B-J", "PYTHIA8 w/o B-J"};
  const int nsys = 3;
  const char* sys_names[nsys] = {"g_slope_dq", "g_slope_q_44", "g_slope_q_40"};
  const char* leg_names[nsys] = {"#DeltaQ = Q_{Ru+Ru} - Q_{Zr+Zr}", "Q_{Ru+Ru}", "Q_{Zr+Zr}"};
  const int marker_style[nsys] = {20, 24, 25};
  const int marker_color[nsys] = {kRed-3, kBlue-3, kMagenta-2};

  TGraphErrors *gdQSlope[ngen][nsys];

  // Get UrQMD
  //TFile *fin = TFile::Open(Form("inputs/urqmd_paper_202512_v2/figure5/figure5_rootfile/rapidity=(-0.500000,0.500000).root"), "read");
  TFile *fin = TFile::Open(Form("inputs/urqmd_paper_202512_v2_v2/figure5/figure5_rootfile/isobar, slope of (dq and q vs. beam rapidity) vs. centrality, rapidity=(-0.500000,0.500000).root"), "read");
  for(int s=0; s<nsys; s++)
    {
      gdQSlope[0][s] = (TGraphErrors*)fin->Get(Form("%s", sys_names[s]));
      gdQSlope[0][s]->SetName(Form("%s_%s", gen_names[0], sys_names[s]));
      int npoints=gdQSlope[0][s]->GetN();
      for(int ipoint=0; ipoint<npoints; ipoint++)
	{
	  gdQSlope[0][s]->SetPoint(ipoint, gdQSlope[0][s]->GetX()[ipoint]*100, gdQSlope[0][s]->GetY()[ipoint]);
	  gdQSlope[0][s]->SetPointError(ipoint, gdQSlope[0][s]->GetEX()[ipoint]*100, gdQSlope[0][s]->GetEY()[ipoint]);
	}
    }

  // Get PYTHIA
  char aa[256];
  ifstream ifs;
  string tempstr;
  ifs.open("inputs/BJ_BES/All_PYTHIA_data.dat");
  for(int i=0; i<133; i++)
    {
      ifs.getline(aa, 256);
    }

  for(int g=1; g<ngen; g++)
    {
      for(int s=0; s<nsys; s++)
	{
	  gdQSlope[ngen-g][s] = new TGraphErrors(9);
	  gdQSlope[ngen-g][s]->SetName(Form("%s_%s", sys_names[s], gen_names[ngen-g]));
	}


      for(int i=0; i<5; i++)
	{
	  ifs.getline(aa, 256);
	}
      for(int i=0; i<9; i++)
	{
	  double cent, s_q_ru, s_q_ru_err, s_q_zr, s_q_zr_err, s_dq, s_dq_err;
	  ifs >> cent >> s_q_ru >> s_q_ru_err >> s_q_zr >> s_q_zr_err >> s_dq >> s_dq_err;
	  cout << cent << endl;

	  double x = cent;
	  double x_err = 5;
	  gdQSlope[ngen-g][0]->SetPoint(i, x, s_dq);
	  gdQSlope[ngen-g][0]->SetPointError(i, x_err, s_dq_err);

	  gdQSlope[ngen-g][1]->SetPoint(i, x, s_q_ru);
	  gdQSlope[ngen-g][1]->SetPointError(i, x_err, s_q_ru_err);

	  gdQSlope[ngen-g][2]->SetPoint(i, x, s_q_zr);
	  gdQSlope[ngen-g][2]->SetPointError(i, x_err, s_q_zr_err);
	}
    }

  TCanvas *c = new TCanvas("c_dQdy", "c_dQdy", 1300, 450);
  c->Divide(ngen, 1);
  TLegend *leg = new TLegend(0.45,0.7,0.7,0.93);
  leg->SetTextSize(0.05);
  for(int i=0; i<ngen; i++)
    {
      c->cd(i+1);
      //gPad->SetLogy();

      TH1F *hplot = new TH1F(Form("hplot_%d",i),";Centrality;Slope", 20, 0, 100);
      // for(int bin=1; bin<=20; bin++)
      // 	{
      // 	  if(bin%2==0) continue;
      // 	  hplot->GetXaxis()->SetBinLabel(bin, Form("%d-%d%%", (bin-1)*5, bin*5));
      // 	}
      hplot->GetYaxis()->SetRangeUser(0, 1.5);
      hplot->GetXaxis()->SetTitleSize(0.05);
      hplot->GetXaxis()->SetLabelSize(0.05);
      hplot->GetYaxis()->SetTitleSize(0.05);
      hplot->GetYaxis()->SetLabelSize(0.04);
      hplot->Draw();

      TLatex text;
      text.SetTextSize(0.05);
      if(i==0) text.DrawLatexNDC(.18,.88,Form("%s", gen_names[i]));
      else     text.DrawLatexNDC(.18,.88,Form("%s", gen_names[i]));
      for(int s=0; s<nsys; s++)
	{
	  gdQSlope[i][s]->SetMarkerSize(2.0);
	  gdQSlope[i][s]->SetMarkerStyle(marker_style[s]);
	  gdQSlope[i][s]->SetMarkerColor(marker_color[s]);
	  gdQSlope[i][s]->SetLineColor(marker_color[s]);
	  gdQSlope[i][s]->Draw("samesPEZ");
	  if(i==0) leg->AddEntry(gdQSlope[i][s], leg_names[s], "P");
	}

    }
  c->cd(1);
  leg->Draw();

  if(savePlot)
    {
      c->SaveAs(Form("figs/Slope_vs_cent.pdf"));
      c->SaveAs(Form("figs/Slope_vs_cent.png"));
    }
}

//================================================
void fig6_dQ_B_comp_gen(const int savePlot)
{
  const int nEne = 2;
  const char* energies[nEne] = {"200", "19.6"};
  const int nPart = 2;
  const char* part_names[nPart] = {"dq", "b"};
  const int ngen = 3;
  const char* gen_names[ngen] = {"UrQMD", "PYTHIA8 w/ B-J", "PYTHIA8 w/o B-J"};
  const int marker_style[ngen] = {20, 21, 25};
  const int marker_color[ngen] = {kRed-3, kBlue-3, kGreen-2};

  TGraphErrors *gPartdN[nEne][nPart][ngen];

  // Get UrQMD
  for(int e=0; e<nEne; e++)
    {
      //TFile *fin = TFile::Open(Form("inputs/urqmd_paper_202512_v2/figure6/figure6_rootfile/sqrt_s_NN=%sGeV_rapidity=(-0.500000,0.500000).root", energies[e]), "read");
      TFile *fin = TFile::Open(Form("inputs/urqmd_paper_202512_v2_v2/figure6/figure6_rootfile/isobar, dq and b vs. centrality, sqrt_s_NN=%sGeV, rapidity=(-0.500000,0.500000).root", energies[e]), "read");
      for(int j=0; j<nPart; j++)
	{
	  gPartdN[e][j][0] = (TGraphErrors*)fin->Get(Form("g_%s", part_names[j]));
	  int npoints=gPartdN[e][j][0]->GetN();
	  for(int ipoint=0; ipoint<npoints; ipoint++)
	    {
	      gPartdN[e][j][0]->SetPoint(ipoint, gPartdN[e][j][0]->GetX()[ipoint]*100, gPartdN[e][j][0]->GetY()[ipoint]);
	      gPartdN[e][j][0]->SetPointError(ipoint, gPartdN[e][j][0]->GetEX()[ipoint]*100, gPartdN[e][j][0]->GetEY()[ipoint]);
	    }
	}
    }

    // Get PYTHIA
  char aa[256];
  ifstream ifs;
  ifs.open("inputs/BJ_BES/All_PYTHIA_data.dat");

  for(int g=1; g<ngen; g++)
    {
      for(int e=0; e<5; e++)
	{
	  if(e==0 || e==4)
	    {
	      int e_index;
	      if(e==0) e_index = 0;
	      if(e==4) e_index = 1;

	      for(int j=0; j<nPart; j++)
		{
		  gPartdN[e_index][j][ngen-g] = new TGraphErrors(10);
		  gPartdN[e_index][j][ngen-g]->SetName(Form("g_%s_%s_%s", part_names[j], energies[e_index], gen_names[ngen-g]));
		}
	    }
	      
	  for(int i=0; i<2; i++)
	    {
	      ifs.getline(aa, 256);
	    }
	      
	  for(int i=0; i<10; i++)
	    {
	      double cent, q_ru, q_ru_err, q_zr, q_zr_err, b_ru, b_ru_err, b_zr, b_zr_err, dq, dq_err, b, b_err, r, r_err; 
	      ifs >> cent >> q_ru >> q_ru_err >> q_zr >> q_zr_err >> b_ru >> b_ru_err >> b_zr >> b_zr_err >> dq >> dq_err >> b >> b_err >> r >> r_err;
	      //cout << cent << endl;

	      if(e==0 || e==4)
		{
		  int e_index;
		  if(e==0) e_index = 0;
		  if(e==4) e_index = 1;

		  double x = cent;
		  double x_err = 5;
		  gPartdN[e_index][0][ngen-g]->SetPoint(i, x, dq);
		  gPartdN[e_index][0][ngen-g]->SetPointError(i, x_err, dq_err);

		  gPartdN[e_index][1][ngen-g]->SetPoint(i, x, b);
		  gPartdN[e_index][1][ngen-g]->SetPointError(i, x_err, b_err);
		}
	    }

	  for(int i=0; i<2; i++)
	    {
	      ifs.getline(aa, 256);
	    }
	}
      for(int i=0; i<3; i++)
	{
	  ifs.getline(aa, 256);
	}  
    }  

  TCanvas *c = new TCanvas("c_dNdy", "c_dNdy", 1100, 700);
  c->Divide(nEne, nPart);
  TLegend *leg = new TLegend(0.5,0.68,0.8,0.9);
  leg->SetTextSize(0.065);
  //leg->SetHeader(Form("UrQMD %s", sys));
  //leg->SetNColumns(3);
  for(int e=0; e<nEne; e++)
    {
      for(int j=0; j<nPart; j++)
	{
	  c->cd(j*nEne+e+1);
	  gPad->SetLogy();
	  TH1F *hplot = new TH1F(Form("hplot_%d%d",e,j),";Centrality;dN/dy", 20, 0, 100);
	  if(j==0)
	    {
	      hplot->GetYaxis()->SetRangeUser(1e-3, 1e1);
	      hplot->GetYaxis()->SetTitle("#DeltaQ_{|y|<0.5} = Q_{Ru+Ru} - Q_{Zr+Zr}");
	    }
	  if(j==1)
	    {
	      hplot->GetYaxis()->SetRangeUser(1e-2, 1e3);
	      hplot->GetYaxis()->SetTitle("<B>_{|y|<0.5} = (B_{Ru+Ru} + B_{Zr+Zr})/2");
	    }
	  
	  hplot->GetXaxis()->SetTitleSize(0.065);
	  hplot->GetXaxis()->SetLabelSize(0.055);
	  hplot->GetYaxis()->SetTitleSize(0.065);
	  hplot->GetYaxis()->SetLabelSize(0.055);
	  hplot->GetYaxis()->SetTitleOffset(0.9);
	  hplot->GetXaxis()->SetTitleOffset(0.8);
	  hplot->GetYaxis()->SetNdivisions(505);
	  hplot->Draw();
	  for(int g=0; g<ngen; g++)
	    {
	      gPartdN[e][j][g]->SetMarkerStyle(marker_style[g]);
	      gPartdN[e][j][g]->SetMarkerColor(marker_color[g]);
	      gPartdN[e][j][g]->SetLineColor(marker_color[g]);
	      gPartdN[e][j][g]->Draw("samesPEZ");
	      if(e==0 && j==0) leg->AddEntry(gPartdN[e][j][g], gen_names[g], "P");
	    }
	  TLatex text;
	  text.SetTextSize(0.065);
	  text.DrawLatexNDC(.2,.85,Form("#sqrt{s_{NN}} = %s GeV", energies[e]));
	}
    }
  c->cd(1);
  leg->Draw();

  if(savePlot)
    {
      c->SaveAs(Form("figs/B_dQ_vs_cent.pdf"));
      c->SaveAs(Form("figs/B_dQ_vs_cent.png"));
    }
}


//================================================
void fig7_dQoverB_comp_gen(const int savePlot)
{
  const int ngen = 3;
  const char* gen_names[ngen] = {"UrQMD", "PYTHIA8 w/ B-J", "PYTHIA8 w/o B-J"};
  const int marker_style[ngen] = {20, 21, 25};
  const int marker_color[ngen] = {kRed-3, kBlue-3, kGreen-2};


  TGraphErrors *gdQoverB[ngen];

  // Get UrQMD
  TFile *fin = TFile::Open(Form("inputs/urqmd_paper_202512_v2_v2/figure7/rootfile_figure7/isobar b_divide_by_dq_multiplied_by_dz_divide_by_a vs. beam rapidity.root"), "read");
  gdQoverB[0] = (TGraphErrors*)fin->Get("g_b_divide_by_dq_multiplied_by_dz_divide_a");
  
  // Get PYTHIA
  char aa[256];
  ifstream ifs;
  string tempstr;
  ifs.open("inputs/BJ_BES/All_PYTHIA_data.dat");
  for(int i=0; i<164; i++)
    {
      ifs.getline(aa, 256);
    }

  for(int g=1; g<ngen; g++)
    {
      gdQoverB[ngen-g] = new TGraphErrors(5);
      gdQoverB[ngen-g]->SetName(Form("gdQoverB_%s", gen_names[ngen-g]));

      for(int i=0; i<2; i++)
	{
	  ifs.getline(aa, 256);
	}
      for(int i=0; i<5; i++)
	{
	  double y, q_ru, q_ru_err, q_zr, q_zr_err, b_ru, b_ru_err, b_zr, b_zr_err, dq, dq_err, b, b_err, r, r_err; 
	  ifs >> y >> q_ru >> q_ru_err >> q_zr >> q_zr_err >> b_ru >> b_ru_err >> b_zr >> b_zr_err >> dq >> dq_err >> b >> b_err >> r >> r_err;
	  cout << y << endl;

	  gdQoverB[ngen-g]->SetPoint(i, y, r);
	  gdQoverB[ngen-g]->SetPointError(i, 0, r_err);
	}
      for(int i=0; i<2; i++)
	{
	  ifs.getline(aa, 256);
	}
    }

  TCanvas *c = new TCanvas("c_dQoverB", "c_dQoverB", 800, 600);
  gPad->SetLogy();
  TLegend *leg = new TLegend(0.15,0.68,0.6,0.93);
  leg->SetTextSize(0.045);
  leg->SetHeader("Ru+Ru & Zr+Zr, 0-20%");
  TH1F *hplot = new TH1F(Form("hplot"),";#Deltay = y_{beam} - y_{Q};<B>/#DeltaQ#times#DeltaZ/A (|y| < 0.5)", 20, 2.5, 6);
  hplot->GetYaxis()->SetRangeUser(0.5, 4);
  hplot->GetXaxis()->SetTitleSize(0.05);
  hplot->GetXaxis()->SetLabelSize(0.045);
  hplot->GetYaxis()->SetTitleSize(0.055);
  hplot->GetYaxis()->SetLabelSize(0.045);
  hplot->GetXaxis()->SetTitleOffset(0.95);
  hplot->GetYaxis()->SetTitleOffset(0.9);
  hplot->Draw();

  for(int g=0; g<ngen; g++)
    {
      gdQoverB[g]->SetMarkerStyle(marker_style[g]);
      gdQoverB[g]->SetMarkerColor(marker_color[g]);
      gdQoverB[g]->SetLineColor(marker_color[g]);
      gdQoverB[g]->SetMarkerSize(2);
      gdQoverB[g]->Draw("samesPEZ");

      TF1 *func = new TF1(Form("func_%d",g), "[0]*exp([1]*x)", 2, 6);
      func->SetParameters(1, 0.01);
      gdQoverB[g]->Fit(func, "0R");
      func->SetLineColor(marker_color[g]);
      func->SetLineStyle(4);
      func->Draw("sames");
      leg->AddEntry(gdQoverB[g], Form("%s, slope = %2.3f #pm %2.3f", gen_names[g], func->GetParameter(1), func->GetParError(1)), "P");
      
    }
  leg->Draw();
  TLatex text;
  //text.DrawLatexNDC(.2,.88,"UrQMD");

  TLine *line = new TLine(2.5, 1, 6, 1);
  line->SetLineStyle(10);
  line->Draw();

  if(savePlot)
    {
      c->SaveAs(Form("figs/comp_dQoverB.pdf"));
      c->SaveAs(Form("figs/comp_dQoverB.png"));
    }
}
