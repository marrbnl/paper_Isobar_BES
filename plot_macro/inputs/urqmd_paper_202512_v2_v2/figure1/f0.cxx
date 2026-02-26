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


void create_rootfile_yield_vs_y(int z1,int z2,char*ecm,int num_variable,double cen_low,double cen_up){
    char str[9999];
    char str2[9999];



    double y_low_min=-6,y_up_max=6;
    double dy=0.2;
    int n_points_y=int((y_up_max-y_low_min)/dy +0.5);

    double y_low[999],y_up[999];
    double y_cen[999],error_y[999];
    double dN_divide_dy[999],error_dN_divide_dy[999];

    double yield_and_error[2];
    for (int i=0;i<n_points_y;i++) {

        printf("~~~~~~~~~~%d/%d\n",i,n_points_y);
        y_low[i]=y_low_min+dy*i;
        y_up[i]=y_low[i]+dy;

        y_cen[i]=0.5*(y_up[i]+y_low[i]);
        error_y[i]=0.5*(y_up[i]-y_low[i]);



        get_yield(yield_and_error,z1,z2,ecm,name_particle(num_variable),cen_low,cen_up,y_low[i],y_up[i],0,7);
        
        yield_and_error[0]=yield_and_error[0]*7;
        yield_and_error[1]=yield_and_error[1]*7;

        // yield_and_error[0]=yield_and_error[0]*2*error_y[i];
        // yield_and_error[1]=yield_and_error[1]*2*error_y[i];

        printf("yield_and_error=%lf +- %lf\n",yield_and_error[0],yield_and_error[1]);

        dN_divide_dy[i]=yield_and_error[0];
        error_dN_divide_dy[i]=yield_and_error[1];



    }

    TGraphErrors*g_dN_divide_dy=new TGraphErrors(n_points_y,y_cen,dN_divide_dy,error_y,error_dN_divide_dy);
    g_dN_divide_dy->SetName("g_dN_divide_dy");

    create_a_new_directory((char*)"figure1_rootfile");
    name_nuclear(str2,z1,A_nuclear(z1));
    sprintf(str,"figure1_rootfile/dN divide by dy vs. rapidity, %s+%s, sqrt(s_NN)=%sGeV, particle=%s, centrality=%.0lf-%.0lf%%.root",str2,str2,ecm,name_particle(num_variable),cen_low*100.0,cen_up*100.0);
    Remove_Number_sign_str(str);
    printf("filename=%s\n",str);
    TFile*forwrite=new TFile(str,"recreate");
    forwrite->cd();
    g_dN_divide_dy->Write();
    forwrite->Close();
    
}




void f0(int z1=44,int z2=44,char*ecm=(char*)"200",int num_variable=-1,double cen_low=0,double cen_up=0.2){

    create_rootfile_yield_vs_y(z1,z2,ecm,num_variable,0,0.2);create_rootfile_yield_vs_y(z1,z2,ecm,num_variable,0.6,0.8);
    /*
        #批量跑
        rm -r log
        mkdir log
        for num_variable in 1 2 3 -1 -2 -3 11 12; do
            for ecm in "(char*)\"200\"" "(char*)\"19.6\""; do
                for z in 40 44; do
                    nohup root -b -l -q "f0.cxx("$z","$z","$ecm","$num_variable")" > log/"$z","$z","$ecm","$num_variable".log 2>&1 &
                done
            done
        done

    */



}