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

void create_rootfile(char*ecm=(char*)"200",double cen_low=0,double cen_up=0.2){


    char str[999],str2[999];

    double dq[999],e_dq[999];
    double dq_pikp[999],e_dq_pikp[999];
    double dq_r2[999],e_dq_r2[999];



    double yield_and_error[2];

    double y_low_min=-5.6;
    double y_up_max=5.6;
    if (strcmp(ecm,"200")!=0) {
        y_low_min=-3.4;
        y_up_max=3.4;
        
    }
    double dy=0.2;
    int n_points_y=int((y_up_max-y_low_min)/dy +0.5);

    double y_low[999],y_up[999],error_y[999],y_cen[999];

    for (int i=0;i<n_points_y;i++){
        printf("~~~~~~~~~~~%d/%d\n",i,n_points_y);
        y_low[i]=y_low_min+dy*i;
        y_up[i]=y_low_min+dy*(i+1);
        printf("y=%lf,%lf\n",y_low[i],y_up[i]);

        y_cen[i]=0.5*(y_up[i]+y_low[i]);
        error_y[i]=0.5*(y_up[i]-y_low[i]);

        // 44
            get_yield(yield_and_error,44,44,ecm,(char*)"charge",cen_low,cen_up,y_low[i],y_up[i],0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;
            double q_44=yield_and_error[0];
            double e_q_44=yield_and_error[1];
            printf("q_44=%lf+-%lf\n",q_44,e_q_44);


            get_yield(yield_and_error,44,44,ecm,name_particle(1),cen_low,cen_up,y_low[i],y_up[i],0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;
            double pip_44=yield_and_error[0];
            double e_pip_44=yield_and_error[1];
            
            get_yield(yield_and_error,44,44,ecm,name_particle(-1),cen_low,cen_up,y_low[i],y_up[i],0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;
            double pim_44=yield_and_error[0];
            double e_pim_44=yield_and_error[1];
            
            get_yield(yield_and_error,44,44,ecm,name_particle(2),cen_low,cen_up,y_low[i],y_up[i],0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;
            double kp_44=yield_and_error[0];
            double e_kp_44=yield_and_error[1];
            
            get_yield(yield_and_error,44,44,ecm,name_particle(-2),cen_low,cen_up,y_low[i],y_up[i],0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;
            double km_44=yield_and_error[0];
            double e_km_44=yield_and_error[1];
            
            get_yield(yield_and_error,44,44,ecm,name_particle(3),cen_low,cen_up,y_low[i],y_up[i],0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;
            double pp_44=yield_and_error[0];
            double e_pp_44=yield_and_error[1];
            
            get_yield(yield_and_error,44,44,ecm,name_particle(-3),cen_low,cen_up,y_low[i],y_up[i],0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;
            double pm_44=yield_and_error[0];
            double e_pm_44=yield_and_error[1];
            
            double q_pikp_44=pip_44-pim_44+kp_44-km_44+pp_44-pm_44;
            double e_q_pikp_44=sqrt(pow(e_pip_44,2)+pow(e_pim_44,2)+pow(e_kp_44,2)+pow(e_km_44,2)+pow(e_pp_44,2)+pow(e_pm_44,2));

            printf("q_pikp_44=%lf+-%lf\n",q_pikp_44,e_q_pikp_44);
        // 44end

        // 40
            get_yield(yield_and_error,40,40,ecm,(char*)"charge",cen_low,cen_up,y_low[i],y_up[i],0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;
            double q_40=yield_and_error[0];
            double e_q_40=yield_and_error[1];
            printf("q_40=%lf+-%lf\n",q_40,e_q_40);


            get_yield(yield_and_error,40,40,ecm,name_particle(1),cen_low,cen_up,y_low[i],y_up[i],0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;
            double pip_40=yield_and_error[0];
            double e_pip_40=yield_and_error[1];
            
            get_yield(yield_and_error,40,40,ecm,name_particle(-1),cen_low,cen_up,y_low[i],y_up[i],0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;
            double pim_40=yield_and_error[0];
            double e_pim_40=yield_and_error[1];
            
            get_yield(yield_and_error,40,40,ecm,name_particle(2),cen_low,cen_up,y_low[i],y_up[i],0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;
            double kp_40=yield_and_error[0];
            double e_kp_40=yield_and_error[1];
            
            get_yield(yield_and_error,40,40,ecm,name_particle(-2),cen_low,cen_up,y_low[i],y_up[i],0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;
            double km_40=yield_and_error[0];
            double e_km_40=yield_and_error[1];
            
            get_yield(yield_and_error,40,40,ecm,name_particle(3),cen_low,cen_up,y_low[i],y_up[i],0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;
            double pp_40=yield_and_error[0];
            double e_pp_40=yield_and_error[1];
            
            get_yield(yield_and_error,40,40,ecm,name_particle(-3),cen_low,cen_up,y_low[i],y_up[i],0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;
            double pm_40=yield_and_error[0];
            double e_pm_40=yield_and_error[1];
            
            double q_pikp_40=pip_40-pim_40+kp_40-km_40+pp_40-pm_40;
            double e_q_pikp_40=sqrt(pow(e_pip_40,2)+pow(e_pim_40,2)+pow(e_kp_40,2)+pow(e_km_40,2)+pow(e_pp_40,2)+pow(e_pm_40,2));

            printf("q_pikp_40=%lf+-%lf\n",q_pikp_40,e_q_pikp_40);
        // 40end



        dq[i]=q_44-q_40;
        e_dq[i]=sqrt(pow(e_q_44,2)+pow(e_q_40,2));
        printf("dq=%lf+-%lf\n",dq[i],e_dq[i]);

        dq_pikp[i]=q_pikp_44-q_pikp_40;
        e_dq_pikp[i]=sqrt(pow(e_q_pikp_44,2)+pow(e_q_pikp_40,2));
        printf("dq_pikp=%lf+-%lf\n",dq_pikp[i],e_dq_pikp[i]);

        double pi=0.25*(pip_44+pim_44+pip_40+pim_40);
        double k=0.25*(kp_44+km_44+kp_40+km_40);
        double p=0.25*(pp_44+pm_44+pp_40+pm_40);

        double e_pi = 0.25 * sqrt(pow(e_pip_44, 2) + pow(e_pim_44, 2) + pow(e_pip_40, 2) + pow(e_pim_40, 2));
        double e_k = 0.25 * sqrt(pow(e_kp_44, 2) + pow(e_km_44, 2) + pow(e_kp_40, 2) + pow(e_km_40, 2));
        double e_p = 0.25 * sqrt(pow(e_pp_44, 2) + pow(e_pm_44, 2) + pow(e_pp_40, 2) + pow(e_pm_40, 2));


        double r2pi=(pip_44/pim_44)/(pip_40/pim_40);
        double r2k=(kp_44/km_44)/(kp_40/km_40);
        double r2p=(pp_44/pm_44)/(pp_40/pm_40);

        double e_r2pi=r2pi*sqrt(pow(e_pip_44/pip_44,2)+pow(e_pim_44/pim_44,2)+pow(e_pip_40/pip_40,2)+pow(e_pim_40/pim_40,2));
        double e_r2k=r2k*sqrt(pow(e_kp_44/kp_44,2)+pow(e_km_44/km_44,2)+pow(e_kp_40/kp_40,2)+pow(e_km_40/km_40,2));
        double e_r2p=r2p*sqrt(pow(e_pp_44/pp_44,2)+pow(e_pm_44/pm_44,2)+pow(e_pp_40/pp_40,2)+pow(e_pm_40/pm_40,2));

        dq_r2[i]=pi*(r2pi-1)+k*(r2k-1)+p*(r2p-1);
        e_dq_r2[i]=sqrt(pow((r2pi-1)*e_pi,2)+pow(pi*e_r2pi,2)+pow((r2k-1)*e_k,2)+pow(k*e_r2k,2)+pow((r2p-1)*e_p,2)+pow(p*e_r2p,2));
        printf("dq_r2=%lf+-%lf\n",dq_r2[i],e_dq_r2[i]);

    }


    TGraphErrors*g_dq=new TGraphErrors(n_points_y,y_cen,dq,error_y,e_dq);
    g_dq->SetName("g_dq");

    TGraphErrors*g_dq_pikp=new TGraphErrors(n_points_y,y_cen,dq_pikp,error_y,e_dq_pikp);
    g_dq_pikp->SetName("g_dq_pikp");

    TGraphErrors*g_dq_r2=new TGraphErrors(n_points_y,y_cen,dq_r2,error_y,e_dq_r2);
    g_dq_r2->SetName("g_dq_r2");


    create_a_new_directory((char*)"figure3_rootfile");
    sprintf(str,"figure3_rootfile/isobar, dq vs. rapidity, sqrt(s_NN)=%sGeV, centrality=%.0lf-%.0lf%%.root",ecm,cen_low*100,cen_up*100);
    Remove_Number_sign_str(str);
    printf("filename=%s\n",str);
    TFile*forwrite=new TFile(str,"recreate");
    forwrite->cd();

    g_dq->Write();
    g_dq_pikp->Write();
    g_dq_r2->Write();
    
    forwrite->Close();

}





void f0(char*ecm=(char*)"200",double cen_low=0,double cen_up=0.2){

    create_rootfile(ecm, cen_low, cen_up);
    /*\
        rm -r log
        mkdir -p log
        nohup root "f0.cxx(\"200\",0,0.2)" > log/"f0.cxx(\"200\",0,0.2)".log 2>&1 &
        nohup root "f0.cxx(\"200\",0.6,0.8)"  > log/"f0.cxx(\"200\",0.6,0.8)".log 2>&1 &
        nohup root "f0.cxx(\"19.6\",0,0.2)"  > log/"f0.cxx(\"19.6\",0,0.2)".log 2>&1 &
        nohup root "f0.cxx(\"19.6\",0.6,0.8)"  > log/"f0.cxx(\"19.6\",0.6,0.8)".log 2>&1 &
    
    */

}