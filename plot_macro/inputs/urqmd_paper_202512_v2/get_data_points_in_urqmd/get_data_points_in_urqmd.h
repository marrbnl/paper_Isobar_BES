
void name_nuclear(char*name,int Z_nuclear,int A_nuclear){
    char name0[10];
    if (Z_nuclear==44) sprintf(name0,"Ru");
    if (Z_nuclear==40) sprintf(name0,"Zr");
    if (Z_nuclear==92) sprintf(name0,"U");
    if (Z_nuclear==79) sprintf(name0,"Au");
    if (Z_nuclear==6) sprintf(name0,"C");
    if (Z_nuclear==8) sprintf(name0,"O");
    if (Z_nuclear==13) sprintf(name0,"Al");
    if (Z_nuclear==14) sprintf(name0,"Si");
    if (Z_nuclear==29) sprintf(name0,"Cu");
    if (Z_nuclear==1) sprintf(name0,"p");
    if (Z_nuclear==0) sprintf(name0,"n");
    if (Z_nuclear==3) sprintf(name0,"Li");
    if (Z_nuclear==4) sprintf(name0,"Be");
    if (Z_nuclear==20) sprintf(name0,"Ca");
    if (Z_nuclear==18) sprintf(name0,"Ar");

    sprintf(name,"%s",name0);

}

int A_nuclear(int Z_nuclear){
    int a=0;
    if (Z_nuclear==44) a=96;
    if (Z_nuclear==40) a=96;
    if (Z_nuclear==92) a=238;
    if (Z_nuclear==79) a=197;
    if (Z_nuclear==8) a=16;
    if (Z_nuclear==6) a=12;
    if (Z_nuclear==13) a=27;
    if (Z_nuclear==14) a=27;
    if (Z_nuclear==29) a=64;
    if (Z_nuclear==0) a=1;
    if (Z_nuclear==1) a=1;
    if (Z_nuclear==3) a=7;
    if (Z_nuclear==4) a=7;
    if (Z_nuclear==20) a=40;
    if (Z_nuclear==18) a=40;


    return a;
}
double Impact_up(int Z_nuclear){
    double a=0.0;
    if (Z_nuclear==44) a=14.0;
    if (Z_nuclear==40) a=14.0;
    if (Z_nuclear==92) a=17.8;
    if (Z_nuclear==79) a=16.7;
    if (Z_nuclear==6) a=10.0;
    if (Z_nuclear==8) a=10.0;
    if (Z_nuclear==13) a=14.0;
    if (Z_nuclear==14) a=14.0;
    if (Z_nuclear==29) a=15.0;
    if (Z_nuclear==0) a=3.0;
    if (Z_nuclear==1) a=3.0;
    if (Z_nuclear==3) a=8.0;
    if (Z_nuclear==4) a=8.0;
    if (Z_nuclear==20) a=12;
    if (Z_nuclear==18) a=12;
    
    return a;   
}

double Impact_Centrality(int Z_nuclear1,int Z_nuclear2,const char*ecm,double Centrality){
    char File_Name[1000];
    sprintf(File_Name,"/mnt/z/UrQMD_TH3D_rootfile/hadd_total_%d_%d_%s.root",Z_nuclear1,Z_nuclear2,ecm);
    TFile*f=new TFile(File_Name);
    TH1D*h_Impact=(TH1D*)f->Get("h1d_Impact");
    int N_events=int(h_Impact->GetEntries()+0.5);
    int i,Sum_nev;
    for (i=1,Sum_nev=0;i<=(h_Impact->GetXaxis()->GetNbins());i++) {
        if (double(Sum_nev)/double(N_events)>=Centrality) break;
        Sum_nev=Sum_nev+h_Impact->GetBinContent(i);
    }
    double result=(h_Impact->GetXaxis()->GetBinLowEdge(i));
    f->Close();
    return result;
}
void particle_name(char*str,int PID,int q){
    sprintf(str,"unknown");
    if ((PID==-139)&&(q==-1)) sprintf(str,"#bar{D^{*}_{S}}");
    if ((PID==-134)&&(q==-1)) sprintf(str,"#bar{D^{*}}");
    if ((PID==-133)&&(q==-1)) sprintf(str,"D^{-}");
    if ((PID==-133)&&(q==0)) sprintf(str,"#bar{D^{0}}");
    if ((PID==-106)&&(q==0)) sprintf(str,"#bar{K^{0}}");
    if ((PID==-106)&&(q==-1)) sprintf(str,"K^{-}");
    if ((PID==-55)&&(q==1)) sprintf(str,"#Omega^{+}");
    if ((PID==-49)&&(q==0)) sprintf(str,"#bar{#Xi^{0}}");
    if ((PID==-49)&&(q==1)) sprintf(str,"#bar{#Xi^{-}}");
    if ((PID==-40)&&(q==-1)) sprintf(str,"#bar{#Sigma^{+}}");
    if ((PID==-40)&&(q==0)) sprintf(str,"#bar{#Sigma^{0}}");
    if ((PID==-40)&&(q==1)) sprintf(str,"#bar{#Sigma^{-}}");
    if ((PID==-27)&&(q==0)) sprintf(str,"#bar{#Lambda^{0}}");
    if ((PID==-1)&&(q==-1)) sprintf(str,"#bar{p}");
    if ((PID==-1)&&(q==0)) sprintf(str,"#bar{n}");
    if ((PID==1)&&(q==0)) sprintf(str,"n");
    if ((PID==1)&&(q==1)) sprintf(str,"p");
    if ((PID==27)&&(q==0)) sprintf(str,"#Lambda^{0}");
    if ((PID==40)&&(q==-1)) sprintf(str,"#Sigma^{-}");
    if ((PID==40)&&(q==0)) sprintf(str,"#Sigma^{0}");
    if ((PID==40)&&(q==1)) sprintf(str,"#Sigma^{+}");
    if ((PID==49)&&(q==-1)) sprintf(str,"#Xi^{-}");
    if ((PID==49)&&(q==0)) sprintf(str,"#Xi^{0}");
    if ((PID==55)&&(q==-1)) sprintf(str,"#Omega^{-}");
    if ((PID==100)&&(q==0)) sprintf(str,"#gamma");
    if ((PID==101)&&(q==0)) sprintf(str,"#pi^{0}");
    if ((PID==101)&&(q==1)) sprintf(str,"#pi^{+}");
    if ((PID==101)&&(q==-1)) sprintf(str,"#pi^{-}");
    if ((PID==102)&&(q==0)) sprintf(str,"#eta^{0}");
    if ((PID==106)&&(q==0)) sprintf(str,"K^{0}");
    if ((PID==106)&&(q==1)) sprintf(str,"K^{+}");
    if ((PID==133)&&(q==0)) sprintf(str,"D^{0}");
    if ((PID==133)&&(q==1)) sprintf(str,"D^{+}");
    if ((PID==134)&&(q==1)) sprintf(str,"D^{*}");
    if ((PID==135)&&(q==0)) sprintf(str,"J/#psi");
    if ((PID==136)&&(q==0)) sprintf(str,"#chi_{c}");
    if ((PID==137)&&(q==0)) sprintf(str,"#Psi'");
}
//给定原子核,求指定质心系能量(Sqrt(s_NN))的束流快度
double y_beam_ecm(int Z,int A, double ecm){
    double M_p=0.938272;
    double M_n=0.939565;
    double E=0.5*ecm;
    double M=(Z*M_p+(A-Z)*M_n)/A;
    double y=0.5*log((E+sqrt(E*E-M*M))/(E-sqrt(E*E-M*M)));

    return y;

}
void get_n_events(double *n_events,int Z1,int Z2,char* ecm,double cen_low,double cen_up) {
    char str[1000];
    sprintf(str,"/mnt/z/UrQMD_TH3D_rootfile/hadd_total_%d_%d_%s.root",Z1,Z2,ecm);
    TFile *forread = new TFile(str);
    TH1D*h_Impact=(TH1D*)forread->Get("h1d_Impact");
    sprintf(str,"h_Impact_%d_%d_%s_%lf_%lf", Z1, Z2, ecm,cen_low, cen_up);
    h_Impact->SetName(str);

    n_events[0]=0.;
    for (int i=(h_Impact->GetXaxis()->FindBin(Impact_Centrality(Z1,Z2,ecm,cen_low)+1e-4));i<=(h_Impact->GetXaxis()->FindBin(Impact_Centrality(Z1,Z2,ecm,cen_up)-1e-4));i++) {
        n_events[0]=n_events[0]+h_Impact->GetBinContent(i);
    }

    forread->Close();


}

//产额,含横动量,含质心系能量,即d^2N/(dy*dp_T*N_ev)
void get_yield(double *yield_and_error,int Z1,int Z2, char* ecm, char*name_particle,double cen_low,double cen_up,double y_low,double y_up,double pt_low,double pt_up) {
    //name_particle="#pi^{+}" "#pi^{-}" "K^{+}" "K^{-}" "p" "#bar{p}" 
    char str[1000];
    sprintf(str,"/mnt/z/UrQMD_TH3D_rootfile/hadd_total_%d_%d_%s.root",Z1,Z2,ecm);
    TFile *forread = new TFile(str);

    TH3D*h3d_particle=(TH3D*)forread->Get(name_particle);
    sprintf(str,"h3d_particle_%d_%d_%s_%s_%lf_%lf_%lf_%lf_%lf_%lf", Z1, Z2, ecm,name_particle, cen_low, cen_up, y_low, y_up, pt_low, pt_up);
    h3d_particle->SetName(str);



    double n_events;
    get_n_events(&n_events, Z1, Z2, ecm, cen_low, cen_up);

    double Impact_low=Impact_Centrality(Z1,Z2,ecm,cen_low);
    double Impact_up=Impact_Centrality(Z1,Z2,ecm,cen_up);

    int n_bin_Impact_low=h3d_particle->GetXaxis()->FindBin(Impact_low+1e-4);
    int n_bin_Impact_up=h3d_particle->GetXaxis()->FindBin(Impact_up-1e-4);

    int n_bin_y_low=h3d_particle->GetYaxis()->FindBin(y_low+1e-4);
    int n_bin_y_up=h3d_particle->GetYaxis()->FindBin(y_up-1e-4);

    int n_bin_pt_low=h3d_particle->GetZaxis()->FindBin(pt_low+1e-4);
    int n_bin_pt_up=h3d_particle->GetZaxis()->FindBin(pt_up-1e-4);

    double count_particle=0,error_count_particle=0;
    for (int ix=n_bin_Impact_low;ix<=n_bin_Impact_up;ix++) {
        for (int iy=n_bin_y_low;iy<=n_bin_y_up;iy++) {
            for (int iz=n_bin_pt_low;iz<=n_bin_pt_up;iz++) {
                count_particle=count_particle+h3d_particle->GetBinContent(ix,iy,iz);
                error_count_particle=sqrt(pow(error_count_particle,2)+pow(h3d_particle->GetBinError(ix,iy,iz),2));
            }
        }
    }


    count_particle=count_particle/(n_events);
    count_particle=count_particle/(y_up-y_low);
    count_particle=count_particle/(pt_up-pt_low);

    error_count_particle=error_count_particle/(n_events);
    error_count_particle=error_count_particle/(y_up-y_low);
    error_count_particle=error_count_particle/(pt_up-pt_low);

    yield_and_error[0]=count_particle;
    yield_and_error[1]=error_count_particle;

    forread->Close();


}
void get_npart(double *npart_and_error,int Z1,int Z2, char* ecm,double cen_low,double cen_up) {

    double y_max=7.0;
    double pt_max=7.0;

    double yield_bystander_proton_and_error[2];
    double yield_bystander_neutron_and_error[2];

    get_yield(yield_bystander_proton_and_error, Z1, Z2, ecm,(char*)"bystander_proton", cen_low, cen_up,-y_max,y_max,0,pt_max);
    get_yield(yield_bystander_neutron_and_error, Z1, Z2, ecm,(char*)"bystander_neutron", cen_low, cen_up,-y_max,y_max,0,pt_max);

    npart_and_error[0]=A_nuclear(Z1)+A_nuclear(Z2)-(yield_bystander_proton_and_error[0]+yield_bystander_neutron_and_error[0])*(y_max*2)*pt_max;
    npart_and_error[1]=sqrt(pow(yield_bystander_proton_and_error[1],2)+pow(yield_bystander_neutron_and_error[1],2))*(y_max*2)*pt_max;


}