#include "../get_data_points_in_urqmd/get_data_points_in_urqmd.h"
#include "../f_public_head.cxx"

char local_name_particle_pion_positive[99]="#pi^{+}";
char local_name_particle_pion_negative[99]="#pi^{-}";
char local_name_particle_kaon_positive[99]="K^{+}";
char local_name_particle_kaon_negative[99]="K^{-}";
char local_name_particle_proton_positive[99]="p";
char local_name_particle_proton_negative[99]="#bar{p}";
char local_name_particle_baryon[99]="baryon";
char local_name_particle_charge[99]="charge";
char*name_particle(int num_variable){
    if (num_variable==1) return local_name_particle_pion_positive;
    else if (num_variable==-1) return local_name_particle_pion_negative;
    else if (num_variable==2) return local_name_particle_kaon_positive;
    else if (num_variable==-2) return local_name_particle_kaon_negative;
    else if (num_variable==3) return local_name_particle_proton_positive;
    else if (num_variable==-3) return local_name_particle_proton_negative;
    else if (num_variable==11) return local_name_particle_baryon;
    else if (num_variable==12) return local_name_particle_charge;

    else return NULL;
}


void create_textfile(double cen_low,double cen_up){
    printf("============================cen=%lf,%lf\n",cen_low,cen_up);
    double y_low=-0.5,y_up=0.5;
    char str[999];

    char ecm[99][99]={
        "19.6","27","39","62.4","200"
    };

    int n_points_ecm=5;

    double y_beam[99],zero[99];
    double q_44[99],e_q_44[99];
    double q_40[99],e_q_40[99];
    double dq[99],e_dq[99];

    double yield_and_error[2],npart_and_error[2];
    for (int i=0;i<n_points_ecm;i++) {
        printf("~~~~~~~~~~%d/%d\n",i,n_points_ecm);
        zero[i]=0;
        y_beam[i]=0.5*(y_beam_ecm(44,A_nuclear(44), double(atof(ecm[i])))+y_beam_ecm(40,A_nuclear(40), double(atof(ecm[i]))));

        // 44
            // get_npart(npart_and_error,44,44,ecm[i], cen_low, cen_up);
            get_yield(yield_and_error,44,44,ecm[i],(char*)"charge",cen_low,cen_up,y_low,y_up,0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;

            // q_44[i]=yield_and_error[0]/npart_and_error[0]*2;
            // e_q_44[i]=sqrt(pow(yield_and_error[0]*npart_and_error[1]/npart_and_error[0]/npart_and_error[0],2)+pow(yield_and_error[1]/npart_and_error[0],2))*2;
            
            q_44[i]=yield_and_error[0];
            e_q_44[i]=yield_and_error[1];
            
            printf("q_44=%lf+-%lf\n",q_44[i],e_q_44[i]);
        //44 end

        // 40
            // get_npart(npart_and_error,40,40,ecm[i], cen_low, cen_up);
            get_yield(yield_and_error,40,40,ecm[i],(char*)"charge",cen_low,cen_up,y_low,y_up,0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;

            // q_40[i]=yield_and_error[0]/npart_and_error[0]*2;
            // e_q_40[i]=sqrt(pow(yield_and_error[0]*npart_and_error[1]/npart_and_error[0]/npart_and_error[0],2)+pow(yield_and_error[1]/npart_and_error[0],2))*2;
            
            q_40[i]=yield_and_error[0];
            e_q_40[i]=yield_and_error[1];
            
            printf("q_40=%lf+-%lf\n",q_40[i],e_q_40[i]);
        //40 end



        dq[i]=q_44[i]-q_40[i];
        e_dq[i]=sqrt(pow(e_q_44[i],2)+pow(e_q_40[i],2));
        printf("dq=%lf+-%lf\n",dq[i],e_dq[i]);

    }


    TGraphErrors*g_q_44=new TGraphErrors(n_points_ecm,y_beam,q_44,zero,e_q_44);
    g_q_44->SetName("g_q_44");

    TGraphErrors*g_q_40=new TGraphErrors(n_points_ecm,y_beam,q_40,zero,e_q_40);
    g_q_40->SetName("g_q_40");

    TGraphErrors*g_dq=new TGraphErrors(n_points_ecm,y_beam,dq,zero,e_dq);
    g_dq->SetName("g_dq");



    // gSystem->Exec("mkdir -p rootfile_figure5");

    // TFile*forwrite;
    // sprintf(str,"rootfile_figure5/isobar q,dq vs. beam rapidity, centrality=%.0lf~%.0lf%%, rapidity=(%lf,%lf).root",cen_low*100.0,cen_up*100.0,y_low,y_up);
    // forwrite=new TFile(str,"recreate");

    // forwrite->cd();

    // g_q_44->Write();
    // g_q_40->Write();
    // g_dq->Write();
    
    // forwrite->Close();

    TF1*f_q_44=new TF1("f_q_44","[0]*exp(-[1]*x)",0,6);
    TF1*f_q_40=new TF1("f_q_40","[0]*exp(-[1]*x)",0,6);
    TF1*f_dq=new TF1("f_dq","[0]*exp(-[1]*x)",0,6);

    g_q_44->Fit(f_q_44->GetName(),"rn");
    g_q_40->Fit(f_q_40->GetName(),"rn");
    g_dq->Fit(f_dq->GetName(),"rn");

    printf("chi^2/NDF=%.2lf/%d\n",f_q_44->GetChisquare(),f_q_44->GetNDF());
    printf("chi^2/NDF=%.2lf/%d\n",f_q_40->GetChisquare(),f_q_40->GetNDF());
    printf("chi^2/NDF=%.2lf/%d\n",f_dq->GetChisquare(),f_dq->GetNDF());
    

    system("mkdir -p textfile_figure5");
    sprintf(str,"textfile_figure5/centrality=%.0lf-%.0lf%%.txt",100.0*cen_low,100.0*cen_up);
    FILE*fpw=fopen(str,"w");

    fprintf(fpw,"%le\t%le\n",f_q_44->GetParameter(1),f_q_44->GetParError(1));
    fprintf(fpw,"%le\t%le\n",f_q_40->GetParameter(1),f_q_40->GetParError(1));
    fprintf(fpw,"%le\t%le\n",f_dq->GetParameter(1),f_dq->GetParError(1));


    fclose(fpw);



}

void create_rootfile(){
    double y_low=-0.5,y_up=0.5;

    char str[999],str2[999];


    double cen_low[999]={  
        0,0.1,0.2,0.3,0.4,0.6,0.8,1.0
    };
    double cen_cen[999],error_cen[999],cen_up[999];

    int n_points_cen=7;

    for (int i=0;i<n_points_cen;i++){
        cen_up[i]=cen_low[i+1];
        cen_cen[i]=0.5*(cen_up[i]+cen_low[i]);
        error_cen[i]=0.5*(cen_up[i]-cen_low[i]);
    }



    double slope_q_44[99],error_slope_q_44[99];
    double slope_q_40[99],error_slope_q_40[99];
    double slope_dq[99],error_slope_dq[99];


    FILE*fpr;
    for (int i=0;i<n_points_cen;i++){
        printf("~~~~~~~~~~~%d/%d\n",i,n_points_cen);

        sprintf(str,"textfile_figure5/centrality=%.0lf-%.0lf%%.txt",100.0*cen_low[i],100.0*cen_up[i]);
        fpr=fopen(str,"r");


        fscanf(fpr,"%le %le",&(slope_q_44[i]),&(error_slope_q_44[i]));
        fscanf(fpr,"%le %le",&(slope_q_40[i]),&(error_slope_q_40[i]));
        fscanf(fpr,"%le %le",&(slope_dq[i]),&(error_slope_dq[i]));


        printf("%le %le\n",(slope_q_44[i]),(error_slope_q_44[i]));
        printf("%le %le\n",(slope_q_40[i]),(error_slope_q_40[i]));
        printf("%le %le\n",(slope_dq[i]),(error_slope_dq[i]));




        fclose(fpr);

    }


    TGraphErrors*g_slope_q_44=new TGraphErrors(n_points_cen,cen_cen,slope_q_44,error_cen,error_slope_q_44);
    g_slope_q_44->SetName("g_slope_q_44");

    TGraphErrors*g_slope_q_40=new TGraphErrors(n_points_cen,cen_cen,slope_q_40,error_cen,error_slope_q_40);
    g_slope_q_40->SetName("g_slope_q_40");

    TGraphErrors*g_slope_dq=new TGraphErrors(n_points_cen,cen_cen,slope_dq,error_cen,error_slope_dq);
    g_slope_dq->SetName("g_slope_dq");




    system("mkdir -p figure5_rootfile");
    sprintf(str,"figure5_rootfile/isobar, slope of (dq and q vs. beam rapidity) vs. centrality, rapidity=(%lf,%lf).root",y_low,y_up);
    Remove_Number_sign_str(str);
    printf("filename=%s\n",str);
    TFile*forwrite=new TFile(str,"recreate");
    forwrite->cd();

    g_slope_q_44->Write();
    g_slope_q_40->Write();
    g_slope_dq->Write();
    
    forwrite->Close();

}


void f0(double cen_low=0,double cen_up=0.2){



    // create_textfile(cen_low, cen_up);
    /*
        rm -rf ~log
        mkdir ~log
        for cen_low_up in "0,0.1" "0.1,0.2" "0.2,0.3" "0.3,0.4" "0.4,0.6" "0.6,0.8" "0.8,1"; do
            nohup root -l -b -q "f0.cxx("$cen_low_up")" > ~log/"$cen_low_up".log 2>&1 &
        done

    */

    create_rootfile();


}