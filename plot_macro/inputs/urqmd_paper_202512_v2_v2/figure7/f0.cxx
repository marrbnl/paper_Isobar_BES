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


void create_rootfile(double cen_low,double cen_up){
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
    double b_44[99],e_b_44[99];
    double b_40[99],e_b_40[99];
    double b[99],e_b[99];

    double b_divide_by_dq_multiplied_by_dz_divide_a[99];
    double e_b_divide_by_dq_multiplied_by_dz_divide_a[99];

    double yield_and_error[2],npart_and_error[2];
    for (int i=0;i<n_points_ecm;i++) {
        printf("~~~~~~~~~~%d/%d\n",i,n_points_ecm);
        zero[i]=0;
        y_beam[i]=0.5*(y_beam_ecm(44,A_nuclear(44), double(atof(ecm[i])))+y_beam_ecm(40,A_nuclear(40), double(atof(ecm[i]))));

        // 44
            get_yield(yield_and_error,44,44,ecm[i],(char*)"charge",cen_low,cen_up,y_low,y_up,0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;

            q_44[i]=yield_and_error[0];
            e_q_44[i]=yield_and_error[1];
            
            printf("q_44=%lf+-%lf\n",q_44[i],e_q_44[i]);


            get_yield(yield_and_error,44,44,ecm[i],(char*)"baryon",cen_low,cen_up,y_low,y_up,0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;

            b_44[i]=yield_and_error[0];
            e_b_44[i]=yield_and_error[1];
            
            printf("b_44=%lf+-%lf\n",b_44[i],e_b_44[i]);


            
        //44 end

        // 40
            get_yield(yield_and_error,40,40,ecm[i],(char*)"charge",cen_low,cen_up,y_low,y_up,0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;

            q_40[i]=yield_and_error[0];
            e_q_40[i]=yield_and_error[1];
            
            printf("q_40=%lf+-%lf\n",q_40[i],e_q_40[i]);


            get_yield(yield_and_error,40,40,ecm[i],(char*)"baryon",cen_low,cen_up,y_low,y_up,0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;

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

        b_divide_by_dq_multiplied_by_dz_divide_a[i]=4.0/96.0*b[i]/dq[i];
        e_b_divide_by_dq_multiplied_by_dz_divide_a[i]=4.0/96.0*sqrt(pow(e_b[i]/dq[i],2)+pow(b[i]*e_dq[i]/dq[i]/dq[i],2));
        printf("b_divide_by_dq_multiplied_by_dz_divide_a=%lf+-%lf\n",b_divide_by_dq_multiplied_by_dz_divide_a[i],e_b_divide_by_dq_multiplied_by_dz_divide_a[i]);
    }


    // TGraphErrors*g_q_44=new TGraphErrors(n_points_ecm,y_beam,q_44,zero,e_q_44);
    // g_q_44->SetName("g_q_44");

    // TGraphErrors*g_q_40=new TGraphErrors(n_points_ecm,y_beam,q_40,zero,e_q_40);
    // g_q_40->SetName("g_q_40");

    // TGraphErrors*g_dq=new TGraphErrors(n_points_ecm,y_beam,dq,zero,e_dq);
    // g_dq->SetName("g_dq");

    TGraphErrors*g_b_divide_by_dq_multiplied_by_dz_divide_a=new TGraphErrors(n_points_ecm,y_beam,b_divide_by_dq_multiplied_by_dz_divide_a,zero,e_b_divide_by_dq_multiplied_by_dz_divide_a);
    g_b_divide_by_dq_multiplied_by_dz_divide_a->SetName("g_b_divide_by_dq_multiplied_by_dz_divide_a");



    gSystem->Exec("mkdir -p rootfile_figure7");

    TFile*forwrite;
    sprintf(str,"rootfile_figure7/isobar b_divide_by_dq_multiplied_by_dz_divide_by_a vs. beam rapidity, centrality=%.0lf~%.0lf%%, rapidity=(%lf,%lf).root",cen_low*100.0,cen_up*100.0,y_low,y_up);
    forwrite=new TFile(str,"recreate");

    forwrite->cd();

    // g_q_44->Write();
    // g_q_40->Write();
    // g_dq->Write();

    g_b_divide_by_dq_multiplied_by_dz_divide_a->Write();
    
    forwrite->Close();


}




void f0(double cen_low=0,double cen_up=0.2){



    create_rootfile(cen_low, cen_up);



}