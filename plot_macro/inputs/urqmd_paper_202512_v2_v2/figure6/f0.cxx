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



void create_rootfile(char*ecm="200"){
    double y_low=-0.5,y_up=0.5;

    char str[999],str2[999];

    double q_44[999],e_q_44[999];
    double q_40[999],e_q_40[999];
    double b_44[999],e_b_44[999];
    double b_40[999],e_b_40[999];
    double dq[999],e_dq[999];
    double b[999],e_b[999];
    
    double npart_and_error[2];
    double yield_and_error[2];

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


    for (int i=0;i<n_points_cen;i++){
        printf("~~~~~~~~~~~%d/%d\n",i,n_points_cen);

        // 44
            // get_npart(npart_and_error,44,44,ecm, cen_low[i], cen_up[i]);

            get_yield(yield_and_error,44,44,ecm,(char*)"charge",cen_low[i],cen_up[i],y_low,y_up,0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;

            // q_44[i]=yield_and_error[0]/npart_and_error[0]*2;
            // e_q_44[i]=sqrt(pow(yield_and_error[0]*npart_and_error[1]/npart_and_error[0]/npart_and_error[0],2)+pow(yield_and_error[1]/npart_and_error[0],2))*2;

            q_44[i]=yield_and_error[0];
            e_q_44[i]=yield_and_error[1];

            printf("q_44=%lf+-%lf\n",q_44[i],e_q_44[i]);
            
            get_yield(yield_and_error,44,44,ecm,(char*)"baryon",cen_low[i],cen_up[i],y_low,y_up,0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;

            // b_44[i]=yield_and_error[0]/npart_and_error[0]*2;
            // e_b_44[i]=sqrt(pow(yield_and_error[0]*npart_and_error[1]/npart_and_error[0]/npart_and_error[0],2)+pow(yield_and_error[1]/npart_and_error[0],2))*2;

            b_44[i]=yield_and_error[0];
            e_b_44[i]=yield_and_error[1];

            printf("b_44=%lf+-%lf\n",b_44[i],e_b_44[i]);
            
        //44 end

        // 40
            // get_npart(npart_and_error,40,40,ecm, cen_low[i], cen_up[i]);

            get_yield(yield_and_error,40,40,ecm,(char*)"charge",cen_low[i],cen_up[i],y_low,y_up,0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;

            // q_40[i]=yield_and_error[0]/npart_and_error[0]*2;
            // e_q_40[i]=sqrt(pow(yield_and_error[0]*npart_and_error[1]/npart_and_error[0]/npart_and_error[0],2)+pow(yield_and_error[1]/npart_and_error[0],2))*2;

            q_40[i]=yield_and_error[0];
            e_q_40[i]=yield_and_error[1];

            printf("q_40=%lf+-%lf\n",q_40[i],e_q_40[i]);
            
            get_yield(yield_and_error,40,40,ecm,(char*)"baryon",cen_low[i],cen_up[i],y_low,y_up,0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;

            // b_40[i]=yield_and_error[0]/npart_and_error[0]*2;
            // e_b_40[i]=sqrt(pow(yield_and_error[0]*npart_and_error[1]/npart_and_error[0]/npart_and_error[0],2)+pow(yield_and_error[1]/npart_and_error[0],2))*2;

            b_40[i]=yield_and_error[0];
            e_b_40[i]=yield_and_error[1];

            printf("b_40=%lf+-%lf\n",b_40[i],e_b_40[i]);
            
        //40 end


        dq[i]=q_44[i]-q_40[i];
        e_dq[i]=sqrt(pow(e_q_44[i],2)+pow(e_q_40[i],2));
        printf("dq=%lf+-%lf\n",dq[i],e_dq[i]);

        b[i]=0.5*(b_44[i]+b_40[i]);
        e_b[i]=0.5*sqrt(pow(e_b_44[i],2)+pow(e_b_40[i],2));
        printf("b=%lf+-%lf\n",b[i],e_b[i]);


    }


    TGraphErrors*g_dq=new TGraphErrors(n_points_cen,cen_cen,dq,error_cen,e_dq);
    g_dq->SetName("g_dq");

    TGraphErrors*g_b=new TGraphErrors(n_points_cen,cen_cen,b,error_cen,e_b);
    g_b->SetName("g_b");



    gSystem->Exec("mkdir -p figure6_rootfile");
    sprintf(str,"figure6_rootfile/isobar, dq and b vs. centrality, sqrt_s_NN=%sGeV, rapidity=(%lf,%lf).root",ecm,y_low,y_up);
    Remove_Number_sign_str(str);
    printf("filename=%s\n",str);
    TFile*forwrite=new TFile(str,"recreate");
    forwrite->cd();

    g_dq->Write();
    g_b->Write();
    
    forwrite->Close();

}



void f0(char*ecm="200"){

    create_rootfile(ecm);
    /*
        rm -r log
        mkdir log
        nohup root "f0.cxx(\"200\")" > log/"f0.cxx(\"200\")".log 2>&1 &
        nohup root "f0.cxx(\"19.6\")" > log/"f0.cxx(\"19.6\")".log 2>&1 &
    */
}