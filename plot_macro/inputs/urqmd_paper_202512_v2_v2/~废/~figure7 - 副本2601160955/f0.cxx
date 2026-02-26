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


void create_txt_slope(double cen_low,double cen_up){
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
    double b_44[99],e_b_44[99];
    double b_40[99],e_b_40[99];
    double dq[99],e_dq[99];
    double b[99],e_b[99];
    double b_dz_divide_a_divide_dq[99],e_b_dz_divide_a_divide_dq[99];

    double yield_and_error[2],npart_and_error[2];
    for (int i=0;i<n_points_ecm;i++) {
        printf("~~~~~~~~~~%d/%d\n",i,n_points_ecm);
        zero[i]=0;
        y_beam[i]=0.5*(y_beam_ecm(44,A_nuclear(44), double(atof(ecm[i])))+y_beam_ecm(40,A_nuclear(40), double(atof(ecm[i]))));

        // 44
            get_npart(npart_and_error,44,44,ecm[i], cen_low, cen_up);
            get_yield(yield_and_error,44,44,ecm[i],(char*)"charge",cen_low,cen_up,y_low,y_up,0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;
            q_44[i]=yield_and_error[0]/npart_and_error[0]*2;
            e_q_44[i]=sqrt(pow(yield_and_error[0]*npart_and_error[1]/npart_and_error[0]/npart_and_error[0],2)+pow(yield_and_error[1]/npart_and_error[0],2))*2;
            printf("q_44=%lf+-%lf\n",q_44[i],e_q_44[i]);


            get_npart(npart_and_error,44,44,ecm[i], cen_low, cen_up);
            get_yield(yield_and_error,44,44,ecm[i],(char*)"baryon",cen_low,cen_up,y_low,y_up,0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;
            b_44[i]=yield_and_error[0]/npart_and_error[0]*2;
            e_b_44[i]=sqrt(pow(yield_and_error[0]*npart_and_error[1]/npart_and_error[0]/npart_and_error[0],2)+pow(yield_and_error[1]/npart_and_error[0],2))*2;
            printf("b_44=%lf+-%lf\n",b_44[i],e_b_44[i]);
        //44 end

        // 40
            get_npart(npart_and_error,40,40,ecm[i], cen_low, cen_up);
            get_yield(yield_and_error,40,40,ecm[i],(char*)"charge",cen_low,cen_up,y_low,y_up,0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;
            q_40[i]=yield_and_error[0]/npart_and_error[0]*2;
            e_q_40[i]=sqrt(pow(yield_and_error[0]*npart_and_error[1]/npart_and_error[0]/npart_and_error[0],2)+pow(yield_and_error[1]/npart_and_error[0],2))*2;
            printf("q_40=%lf+-%lf\n",q_40[i],e_q_40[i]);


            get_npart(npart_and_error,40,40,ecm[i], cen_low, cen_up);
            get_yield(yield_and_error,40,40,ecm[i],(char*)"baryon",cen_low,cen_up,y_low,y_up,0,7);
            yield_and_error[0]=yield_and_error[0]*7;
            yield_and_error[1]=yield_and_error[1]*7;
            b_40[i]=yield_and_error[0]/npart_and_error[0]*2;
            e_b_40[i]=sqrt(pow(yield_and_error[0]*npart_and_error[1]/npart_and_error[0]/npart_and_error[0],2)+pow(yield_and_error[1]/npart_and_error[0],2))*2;
            printf("b_40=%lf+-%lf\n",b_40[i],e_b_40[i]);
        //40 end



        dq[i]=q_44[i]-q_40[i];
        e_dq[i]=sqrt(pow(e_q_44[i],2)+pow(e_q_40[i],2));
        printf("dq=%lf+-%lf\n",dq[i],e_dq[i]);

        b[i]=0.5*(b_44[i]+b_40[i]);
        e_b[i]=0.5*sqrt(pow(e_b_44[i],2)+pow(e_b_40[i],2));
        printf("b=%lf+-%lf\n",b[i],e_b[i]);

        b_dz_divide_a_divide_dq[i]=b[i]/dq[i]   *4.0/96;
        e_b_dz_divide_a_divide_dq[i]=sqrt(pow(e_b[i]/dq[i],2)+pow(b[i]*e_dq[i]/dq[i]/dq[i],2))   *4.0/96;
        printf("b_dz_divide_a_divide_dq=%lf+-%lf\n",b_dz_divide_a_divide_dq[i],e_b_dz_divide_a_divide_dq[i]);

    }


    TGraphErrors*g_dq=new TGraphErrors(n_points_ecm,y_beam,dq,zero,e_dq);
    g_dq->SetName("g_dq");

    TGraphErrors*g_b=new TGraphErrors(n_points_ecm,y_beam,b,zero,e_b);
    g_b->SetName("g_b");

    TGraphErrors*g_b_dz_divide_a_divide_dq=new TGraphErrors(n_points_ecm,y_beam,b_dz_divide_a_divide_dq,zero,e_b_dz_divide_a_divide_dq);
    g_b_dz_divide_a_divide_dq->SetName("g_b_dz_divide_a_divide_dq");

    TF1*f_dq=new TF1("f_dq","[0]*exp(-[1]*x)",0,6);
    TF1*f_b=new TF1("f_b","[0]*exp(-[1]*x)",0,6);
    TF1*f_b_dz_divide_a_divide_dq=new TF1("f_b_dz_divide_a_divide_dq","[0]*exp(-[1]*x)",0,6);

    double initial_parameters[2]={0.5,0.5};
    f_dq->SetParameters(initial_parameters);
    f_b->SetParameters(initial_parameters);
    f_b_dz_divide_a_divide_dq->SetParameters(initial_parameters);

    g_dq->Fit(f_dq->GetName(),"r");
    g_b->Fit(f_b->GetName(),"r");
    g_b_dz_divide_a_divide_dq->Fit(f_b_dz_divide_a_divide_dq->GetName(),"r");


    double slope_dq=f_dq->GetParameter(1);
    double slope_b=f_b->GetParameter(1);
    double slope_b_dz_divide_a_divide_dq=f_b_dz_divide_a_divide_dq->GetParameter(1);

    double e_slope_dq=f_dq->GetParError(1);
    double e_slope_b=f_b->GetParError(1);
    double e_slope_b_dz_divide_a_divide_dq=f_b_dz_divide_a_divide_dq->GetParError(1);


    create_a_new_directory((char*)"txt_slope");
    
    sprintf(str,"txt_slope/centrality=%.0lf-%.0lf%%_rapidity=(%lf,%lf).txt",cen_low*100, cen_up*100, y_low, y_up);
    FILE*fpw=fopen(str,"w");

    fprintf(fpw,"%le\n",slope_dq);
    fprintf(fpw,"%le\n",e_slope_dq);
    fprintf(fpw,"%le\n",slope_b);
    fprintf(fpw,"%le\n",e_slope_b);
    fprintf(fpw,"%le\n",slope_b_dz_divide_a_divide_dq);
    fprintf(fpw,"%le\n",e_slope_b_dz_divide_a_divide_dq);

    fclose(fpw);







    // TFile*forwrite;
    // forwrite=new TFile(str,"recreate");

    // forwrite->cd();

    // g_q_44->Write();
    // g_q_40->Write();
    // g_dq->Write();
    
    // forwrite->Close();


}

void create_rootfile(){
    double y_low=-0.5,y_up=0.5;

    char str[999],str2[999];
    double cen_low[999],cen_up[999],cen_cen[999],error_cen[999];

    double slope_dq[999],e_slope_dq[999];
    double slope_b[999],e_slope_b[999];
    double slope_b_dz_divide_a_divide_dq[999],e_slope_b_dz_divide_a_divide_dq[999];

    FILE*fpw;


    int n_points_cen=20;
    for (int i=0;i<n_points_cen;i++){
        printf("~~~~~~~~~~~%d/%d\n",i,n_points_cen);
        cen_low[i]=1.0/n_points_cen*i;
        cen_up[i]=1.0/n_points_cen*(i+1);

        cen_cen[i]=0.5*(cen_up[i]+cen_low[i]);
        error_cen[i]=0.5*(cen_up[i]-cen_low[i]);

        sprintf(str,"txt_slope/centrality=%.0lf-%.0lf%%_rapidity=(%lf,%lf).txt",cen_low[i]*100, cen_up[i]*100, y_low, y_up);
        fpw=fopen(str,"r");

        fscanf(fpw,"%le %le %le %le %le %le ",&(slope_dq[i]),&(e_slope_dq[i]),&(slope_b[i]),&(e_slope_b[i]),&(slope_b_dz_divide_a_divide_dq[i]),&(e_slope_b_dz_divide_a_divide_dq[i]));
        printf("%le %le %le %le %le %le \n",slope_dq[i],e_slope_dq[i],slope_b[i],e_slope_b[i],slope_b_dz_divide_a_divide_dq[i],e_slope_b_dz_divide_a_divide_dq[i]);




    }


    TGraphErrors*g_slope_dq=new TGraphErrors(n_points_cen,cen_cen,slope_dq,error_cen,e_slope_dq);
    g_slope_dq->SetName("g_slope_dq");

    TGraphErrors*g_slope_b=new TGraphErrors(n_points_cen,cen_cen,slope_b,error_cen,e_slope_b);
    g_slope_b->SetName("g_slope_b");

    TGraphErrors*g_slope_b_dz_divide_a_divide_dq=new TGraphErrors(n_points_cen,cen_cen,slope_b_dz_divide_a_divide_dq,error_cen,e_slope_b_dz_divide_a_divide_dq);
    g_slope_b_dz_divide_a_divide_dq->SetName("g_slope_b_dz_divide_a_divide_dq");


    create_a_new_directory((char*)"figure7_rootfile");
    sprintf(str,"figure7_rootfile/rapidity=(%lf,%lf).root",y_low,y_up);
    Remove_Number_sign_str(str);
    printf("filename=%s\n",str);
    TFile*forwrite=new TFile(str,"recreate");
    forwrite->cd();

    g_slope_dq->Write();
    g_slope_b->Write();
    g_slope_b_dz_divide_a_divide_dq->Write();
    
    forwrite->Close();

}



void f0(double cen_low=0,double cen_up=0.2){

    // create_txt_slope(cen_low, cen_up);
    /*
        # 初始化起始值和步长
        start=0
        step=0.05
        end=0.95

        rm -r log
        mkdir -p log

        # 使用bc进行浮点运算，循环遍历20次
        for ((i=0; i<20; i++)); do
            # 计算当前cen_low（浮点运算）
            cen_low=$(echo "$start + $i * $step" | bc -l)
            # 计算cen_up（比cen_low大0.05）
            cen_up=$(echo "$cen_low + $step" | bc -l)
            
            # 格式化输出（可选，确保显示两位小数）
            cen_low=$(printf "%.2f" $cen_low)
            cen_up=$(printf "%.2f" $cen_up)
            
            # 输出结果（可替换为你的业务逻辑）
            echo "第$((i+1))次循环: cen_low=$cen_low, cen_up=$cen_up"
            nohup root "f0.cxx("$cen_low","$cen_up")" > log/"f0.cxx("$cen_low","$cen_up")".log 2>&1 &
        done
    */

    create_rootfile();


}