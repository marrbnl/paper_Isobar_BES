#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <map>
#include <string>
#include <math.h>
#include <random>
#include <chrono>
#include <csignal>
#include <algorithm>
//---------------------------------------------------------------
//---------------------------------------------------------------
#include "Pythia8/Pythia.h"
#include "Pythia8/HeavyIons.h"
//---------------------------------------------------------------
//--------------------------------------------------------------- 
#include "TROOT.h"
#include "TFile.h"
#include "TChain.h"
#include "TF1.h"
#include "TH1.h"
#include "TH2.h"
#include "TStyle.h"
#include "TCanvas.h"
#include "TProfile.h"
#include "TTree.h"
#include "TNtuple.h"
#include "TRandom.h"
#include "TMath.h"
#include "TVector2.h"
#include "TVector3.h"
#include "TLorentzVector.h"
#include "TSystem.h"
#include "TUnixSystem.h"
#include "TRandom3.h"
#include "TFile.h"
#include "TTree.h"
#include "TBrowser.h"
#include "TH2.h"
#include "TRandom.h"
#include "TClassTable.h"
#include "TSystem.h"
//--------------------------------------------------------------- 
#ifdef DEBUG
#define LogDebug(message) std::cout << "[DEBUG] " << message << std::endl
#else
#define LogDebug(message)
#endif
//---------------------------------------------------------------
using namespace Pythia8;
//---------------------------------------------------------------
char   hname[500];
char   histname[500];
//---------------------------------------------------------------
//---------------------------------------------------------------
//Npart-Cent-Iso
//39 GeV
double Cent[9]={4.5,8.5,16.5,27.5,42.5,62.5,88.5,121.5,165.5};
//---------------------------------------------------------------
TH1D*      histogram[10];
TH1D*      dNdeta[10][15];
TProfile*  TPdNdeta[15];
TProfile*  TPdNdetapt[15];
TProfile*  TPNpart;
//---------------------------------------------------------------
int main(){
  //-------------------------------------------------------------
  //----------------------0Hist-Diff-----------------------------
  //-------------------------------------------------------------
  histogram[0]     = new TH1D ("Multa", "Multa", 5000, 0.0, 5000.0) ;
  histogram[0]->Sumw2();

  histogram[1]     = new TH1D ("Imbac", "Imbac", 1000, 0.0, 50.0) ;
  histogram[1]->Sumw2();

  histogram[2]     = new TH1D ("Npart", "Npart", 1000, 0.0, 1000.0) ;
  histogram[2]->Sumw2();
  //-------------------------------------------------------------
  for(int k=0; k<10; k++){
    for(int i=0; i<10; i++){
      sprintf(histname,"dNdeta_%d_%d",k,i);
      dNdeta[k][i]  = new TH1D(histname,histname, 500,-20.,20.);
      dNdeta[k][i] ->Sumw2();
    }
  }
  //-------------------------------------------------------------
  //-------------------------------------------------------------
  for(int i=0; i<10; i++){
    sprintf(histname,"TPdNdeta_%d",i);
    TPdNdeta[i]  = new TProfile(histname,histname, 200,0,200);
    TPdNdeta[i] ->Sumw2();

    sprintf(histname,"TPdNdetapt_%d",i);
    TPdNdetapt[i]  = new TProfile(histname,histname, 200,0,200);
    TPdNdetapt[i] ->Sumw2();
  }
  //-------------------------------------------------------------
  TPNpart = new TProfile("TPNpart","TPNpart", 200,0,200);
  TPNpart->Sumw2();
  //-------------------------------------------------------------
  //-------------------------------------------------------------
  //-------------------------------------------------------------
  Pythia pythia;
  //-------------------------------------------------------------
  Pythia8::ParticleData& particleData = pythia.particleData;
  particleData.addParticle(1000020030,"He", 0, 0, 0, 0., 0., 0., 0., 0.);
  particleData.addParticle(1000922380,"U" , 0, 0, 0, 0., 0., 0., 0., 0.);

  particleData.addParticle(1000440960,"Ru" , 0, 0, 0, 0., 0., 0., 0., 0.);
  particleData.addParticle(1000400960,"Zr" , 0, 0, 0, 0., 0., 0., 0., 0.);
  //-------------------------------------------------------------
  pythia.readFile("input.cmnd");
  //-------------------------------------------------------------
  int nError = pythia.mode("Main:timesAllowErrors");
  const bool countErrors = (nError > 0 ? true : false);
  //-------------------------------------------------------------
  //-------------------------------------------------------------
  int nEvent = pythia.mode("Main:numberOfEvents");
  //-------------------------------------------------------------
  // Get the current time as a duration since the epoch
  auto currentTime = std::chrono::system_clock::now().time_since_epoch();
  auto currentTimeMs = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime).count();
  // Seed the random number generator with the current time
  std::mt19937_64 generator(currentTimeMs);
  // Generate a random odd number
  std::uniform_int_distribution<int> distribution(1, 50000);
  int randomNumber = distribution(generator);
  if (randomNumber % 2 == 0) {
    randomNumber++; // Make sure it's odd
  }  
  std::cout << "Random odd number: " << randomNumber << std::endl;

  // Retrieve beam particle IDs                          
  int idBeamA = pythia.settings.mode("Beams:idA"); // Beam 1
  int idBeamB = pythia.settings.mode("Beams:idB"); // Beam 2 

  pythia.readString("Random:setSeed = on");
  pythia.readString(("Random:seed = " + std::to_string(randomNumber)).c_str());
  //-------------------------------------------------------------
  pythia.init();
  //-------------------------------------------------------------  
  //Pythia8ToHepMC toHepMC("my_fifo");
  //-------------------------------------------------------------  
  for( int i = 0; i< nEvent; ++i ) {
    if( !pythia.next() ) continue;
    //-----------------------------------------------------------
    double Evweight = pythia.info.weight();
    //-----------------------------------------------------------
    double Imb=0.0;
    int    Npart=0.0;
    if( fabs(idBeamA) != 2212 && fabs(idBeamA) != 2212 ){
      Imb   = pythia.info.hiInfo->b();
      Npart = pythia.info.hiInfo->nPartTarg()  + pythia.info.hiInfo->nPartProj() ;
    }
    histogram[1]->Fill(Imb);
    histogram[2]->Fill(Npart);
    //-----------------------------------------------------------
    //-----------------------------------------------------------
    int Ncharge=0;
    for (int i = 0; i < pythia.event.size(); ++i) {
      Particle & p = pythia.event[i];
      //--------------------------------------------------------
      if ( p.isFinal() ){
	//--------------------------------------------------------
	if(p.isCharged()) {
	  if(p.pT() > 0.2 && p.pT() < 3.0 && fabs(p.eta()) < 0.5 ) Ncharge ++;
	}
      }
    }
    //------------------------------------------------------------    
    if(Ncharge < 1.0) continue;
    histogram[0]->Fill(Ncharge);
    //------------------------------------------------------------
    //------------------------------------------------------------
    int CentID  = -999;
    int CentIDX = -999;
    if( fabs(idBeamA) != 2212 && fabs(idBeamA) != 2212 ){
      if(      Ncharge < Cent[0]) CentID = 0;
      else if( Ncharge < Cent[1]) CentID = 1;
      else if( Ncharge < Cent[2]) CentID = 2;
      else if( Ncharge < Cent[3]) CentID = 3;
      else if( Ncharge < Cent[4]) CentID = 4;
      else if( Ncharge < Cent[5]) CentID = 5;
      else if( Ncharge < Cent[6]) CentID = 6;
      else if( Ncharge < Cent[7]) CentID = 7;
      else if( Ncharge < Cent[8]) CentID = 8;
      else                        CentID = 9;
      CentIDX = CentID;
    }else{
      CentID  = 0;
      CentIDX = Ncharge;
    }
    //------------------------------------------------------------
    if(CentID  < 0) continue;
    if(CentIDX < 0) continue;
    //------------------------------------------------------------
    //------------------------------------------------------------
    //------------------------------------------------------------
    int NdNdeta[15]  ={0};
    int NdNdetapt[15]={0};
    for(int x2=0; x2<15; x2++){
      NdNdeta[x2]  =0.0;
      NdNdetapt[x2]=0.0;
    }
    //----------------------------------------------------------
    for (int i = 0; i < pythia.event.size(); ++i) {
      Particle & p = pythia.event[i];
      //--------------------------------------------------------
      if ( p.isFinal() ){
	// Keep track of the sum of waights
	//------------------------------------------------------
	double pT     = p.pT();
	double Eta    = p.eta();
	double Rap    = p.y();
	double Phi    = p.phi();
	int    PID    = p.id();
	int    ch     = p.charge();
	//--------------------------------------------------------
	//if(pT < 0.2 || pT > 5.0) continue;
	if(pT < 0.00001) continue;
	//--------------------------------------------------------
	int id = -999;
	if(      PID ==  211   ) id = 0;
	else if( PID == -211   ) id = 1;
	else if( PID ==  321   ) id = 2;
	else if( PID == -321   ) id = 3;
	else if( PID ==  2212  ) id = 4;
	else if( PID == -2212  ) id = 5;
	else if( PID ==  2112  ) id = 6;
	else if( PID == -2112  ) id = 7;
	else continue;
	if(id < 0) continue;
	//-------------------------------------------------------
	dNdeta[CentID][id]->Fill(Rap);
	if(fabs(Rap) < 0.5){
	  NdNdeta[id] ++;
	  if(pT > 0.2 && pT < 5.0) NdNdetapt[id] ++;
	}

      }
    
    }
    //----------------------------------------------------------
    for(int i=0; i<10; i++){
      TPdNdeta[i]   ->Fill(CentIDX, NdNdeta[i]);
      TPdNdetapt[i] ->Fill(CentIDX, NdNdetapt[i]);
    }
    //----------------------------------------------------------
    TPNpart->Fill(CentIDX, Npart);
    //----------------------------------------------------------
  }
  //-------------------------------------------------------------
  //-------------------------------------------------------------
  //-------------------------------------------------------------
  pythia.stat();
  //-------------------------------------------------------------
  //-------------------------------------------------------------
  std::cout<<"The pythia end of the code"<<"\n";
  //-------------------------------------------------------------
  //-------------------------------------------------------------  
  //-------------------------------------------------------------
  TFile *output=new TFile("Output_PYTHIA8_file.root", "RECREATE");
  //-------------------------------------------------------------
  for(int i=0; i<3; i++){
    histogram[i]->Write();
  }
  
  for(int k=0; k<10; k++){
    for(int i=0; i<10; i++){
      dNdeta[k][i]->Write();
    }
  }
  
  for(int i=0; i<10; i++){
    TPdNdeta[i]->Write();
    TPdNdetapt[i]->Write();
  }
  
  TPNpart->Write();
  //-------------------------------------------------------------
  output->Close();
  //-------------------------------------------------------------
  //-------------------------------------------------------------
  return 0;
}
