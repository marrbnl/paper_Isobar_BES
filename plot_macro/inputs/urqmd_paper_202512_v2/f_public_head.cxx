
// ================================================================================================================================================



//新建一个TH2D,bincontent,error设为原TH2D一样(X轴截取一个区间)
TH2D*SetRangeX_TH2D(TH2D*h2d,double low,double up) {
    double d=h2d->GetXaxis()->GetBinWidth(1);
    int n_bin_low=h2d->GetXaxis()->FindBin(low);
    int n_bin_up=h2d->GetXaxis()->FindBin(up);

    int n_bins_new=n_bin_up-n_bin_low+1;
    char str[1000];
    sprintf(str,"%s_SetRangeX_TH2D",h2d->GetName());
    TH2D*h2d_new=new TH2D(str,";;",n_bins_new,h2d->GetXaxis()->GetBinLowEdge(n_bin_low),h2d->GetXaxis()->GetBinUpEdge(n_bin_up),h2d->GetYaxis()->GetNbins(),h2d->GetYaxis()->GetBinLowEdge(1),h2d->GetYaxis()->GetBinUpEdge(h2d->GetYaxis()->GetNbins()));

    for (int i=1;i<=h2d_new->GetXaxis()->GetNbins();i++){
        for (int j=1;j<=h2d_new->GetYaxis()->GetNbins();j++){
            h2d_new->SetBinContent(i,j,h2d->GetBinContent(n_bin_low+i-1,j));
            h2d_new->SetBinError(i,j,h2d->GetBinError(n_bin_low+i-1,j));
        }
    }

    return  h2d_new;
}
//新建一个TH2D,bincontent,error设为原TH2D一样(Y轴截取一个区间)
TH2D*SetRangeY_TH2D(TH2D*h2d,double low,double up) {
    double d=h2d->GetYaxis()->GetBinWidth(1);
    int n_bin_low=h2d->GetYaxis()->FindBin(low);
    int n_bin_up=h2d->GetYaxis()->FindBin(up);

    int n_bins_new=n_bin_up-n_bin_low+1;
    char str[1000];
    sprintf(str,"%s_SetRangeY_TH2D",h2d->GetName());
    TH2D*h2d_new=new TH2D(str,";;",h2d->GetXaxis()->GetNbins(),h2d->GetXaxis()->GetBinLowEdge(1),h2d->GetXaxis()->GetBinUpEdge(h2d->GetXaxis()->GetNbins()),n_bins_new,h2d->GetYaxis()->GetBinLowEdge(n_bin_low),h2d->GetYaxis()->GetBinUpEdge(n_bin_up));

    for (int i=1;i<=h2d_new->GetXaxis()->GetNbins();i++){
        for (int j=1;j<=h2d_new->GetYaxis()->GetNbins();j++){
            h2d_new->SetBinContent(i,j,h2d->GetBinContent(i,n_bin_low+j-1));
            h2d_new->SetBinError(i,j,h2d->GetBinError(i,n_bin_low+j-1));
        }
    }

    return  h2d_new;
}


void HSVtoRGB(float h, float s, float v, float *r, float *g, float *b) {
    // 确保输入范围合法
    h = fmod(h, 360.0f);  // 处理H超出360的情况
    if (h < 0) h += 360.0f;
    s = (s < 0) ? 0 : (s > 1) ? 1 : s;
    v = (v < 0) ? 0 : (v > 1) ? 1 : v;

    float c = v * s;       // 色度
    float x = c * (1 - fabs(fmod(h / 60.0f, 2) - 1));
    float m = v - c;       // 亮度调整值

    // 根据H的区间选择RGB的初始分量
    if (h < 60) {
        *r = c; *g = x; *b = 0;
    } else if (h < 120) {
        *r = x; *g = c; *b = 0;
    } else if (h < 180) {
        *r = 0; *g = c; *b = x;
    } else if (h < 240) {
        *r = 0; *g = x; *b = c;
    } else if (h < 300) {
        *r = x; *g = 0; *b = c;
    } else {
        *r = c; *g = 0; *b = x;
    }

    // 最终调整RGB分量
    *r += m;
    *g += m;
    *b += m;
}
// 总共有n组点 一键设置第i组点的颜色
int get_colorIdx(int i,int n){
    float HSV[3]={114514,1,0.7};
    HSV[0]=float(i)/n*360.*0.8;

    float RGB[3];HSVtoRGB(HSV[0],HSV[1],HSV[2], RGB+0,RGB+1,RGB+2);
    int colorIdx = TColor::GetFreeColorIndex();
    new TColor(colorIdx, RGB[0],RGB[1],RGB[2]);

    return colorIdx;

}
// 自动设空心点样式
int get_marker_dashed_styleIdx(int i){
    int index;
    if (i==0) index=24;
    if (i==1) index=25;
    if (i==2) index=27;
    if (i==3) index=28;
    if (i==4) index=46;
    if (i==5) index=44;
    if (i==6) index=42;
    if (i==7) index=40;
    if (i==8) index=38;
    if (i==9) index=36;
    if (i==10) index=35;
    if (i==11) index=52;
    if (i==12) index=51;
    if (i==13) index=71;
    if (i==14) index=72;
    if (i==15) index=74;
    if (i==16) index=75;
    if (i==17) index=85;
    if (i==18) index=84;
    if (i==19) index=83;
    if (i==20) index=82;
    return index;
}
// 自动设实心点样式
int get_marker_solid_styleIdx(int i){
    int index;
    if (i==0) index=20;
    if (i==1) index=21;
    if (i==2) index=33;
    if (i==3) index=34;
    if (i==4) index=47;
    if (i==5) index=45;
    if (i==6) index=43;
    if (i==7) index=41;
    return index;
}


//新建一个TH3D,bincontent,error设为原TH3D一样(X轴截取一个区间)
TH3D*SetRangeX_TH3D(TH3D*h3d,double low,double up) {
    double d=h3d->GetXaxis()->GetBinWidth(1);
    int n_bin_low=h3d->GetXaxis()->FindBin(low);
    int n_bin_up=h3d->GetXaxis()->FindBin(up);

    int n_bins_new=n_bin_up-n_bin_low+1;
    char str[1000];
    sprintf(str,"%s_SetRangeX_TH3D",h3d->GetName());
    TH3D*h3d_new=new TH3D(str,";;",n_bins_new,h3d->GetXaxis()->GetBinLowEdge(n_bin_low),h3d->GetXaxis()->GetBinUpEdge(n_bin_up),h3d->GetYaxis()->GetNbins(),h3d->GetYaxis()->GetBinLowEdge(1),h3d->GetYaxis()->GetBinUpEdge(h3d->GetYaxis()->GetNbins()),h3d->GetZaxis()->GetNbins(),h3d->GetZaxis()->GetBinLowEdge(1),h3d->GetZaxis()->GetBinUpEdge(h3d->GetZaxis()->GetNbins()));

    for (int i=1;i<=h3d_new->GetXaxis()->GetNbins();i++){
        for (int j=1;j<=h3d_new->GetYaxis()->GetNbins();j++){
            for (int k=1;k<=h3d_new->GetZaxis()->GetNbins();k++){
                h3d_new->SetBinContent(i,j,k,h3d->GetBinContent(n_bin_low+i-1,j,k));
                h3d_new->SetBinError(i,j,k,h3d->GetBinError(n_bin_low+i-1,j,k));
            }
        }
    }

    return  h3d_new;
}
// 创建新目录dirname,已存在则无事发生
void create_a_new_directory(char* dirname) {
    char str[999];
    sprintf(str,"mkdir -p %s",dirname);
    gSystem->Exec(str);
}

//新建一个TH3D,bincontent,error设为原TH3D一样(Y轴截取一个区间)
TH3D*SetRangeY_TH3D(TH3D*h3d,double low,double up) {
    double d=h3d->GetYaxis()->GetBinWidth(1);
    int n_bin_low=h3d->GetYaxis()->FindBin(low);
    int n_bin_up=h3d->GetYaxis()->FindBin(up);

    int n_bins_new=n_bin_up-n_bin_low+1;
    char str[1000];
    sprintf(str,"%s_SetRangeY_TH3D",h3d->GetName());
    TH3D*h3d_new=new TH3D(str,";;",h3d->GetXaxis()->GetNbins(),h3d->GetXaxis()->GetBinLowEdge(1),h3d->GetXaxis()->GetBinUpEdge(h3d->GetXaxis()->GetNbins()),n_bins_new,h3d->GetYaxis()->GetBinLowEdge(n_bin_low),h3d->GetYaxis()->GetBinUpEdge(n_bin_up),h3d->GetZaxis()->GetNbins(),h3d->GetZaxis()->GetBinLowEdge(1),h3d->GetZaxis()->GetBinUpEdge(h3d->GetZaxis()->GetNbins()));

    for (int i=1;i<=h3d_new->GetXaxis()->GetNbins();i++){
        for (int j=1;j<=h3d_new->GetYaxis()->GetNbins();j++){
            for (int k=1;k<=h3d_new->GetZaxis()->GetNbins();k++){
                h3d_new->SetBinContent(i,j,k,h3d->GetBinContent(i,n_bin_low+j-1,k));
                h3d_new->SetBinError(i,j,k,h3d->GetBinError(i,n_bin_low+j-1,k));
            }
        }
    }

    return  h3d_new;
}
//新建一个TH3D,bincontent,error设为原TH3D一样(Z轴截取一个区间)
TH3D*SetRangeZ_TH3D(TH3D*h3d,double low,double up) {
    double d=h3d->GetZaxis()->GetBinWidth(1);
    int n_bin_low=h3d->GetZaxis()->FindBin(low);
    int n_bin_up=h3d->GetZaxis()->FindBin(up);

    int n_bins_new=n_bin_up-n_bin_low+1;
    char str[1000];
    sprintf(str,"%s_SetRangeZ_TH3D",h3d->GetName());
    TH3D*h3d_new=new TH3D(str,";;",h3d->GetXaxis()->GetNbins(),h3d->GetXaxis()->GetBinLowEdge(1),h3d->GetXaxis()->GetBinUpEdge(h3d->GetXaxis()->GetNbins()),h3d->GetYaxis()->GetNbins(),h3d->GetYaxis()->GetBinLowEdge(1),h3d->GetYaxis()->GetBinUpEdge(h3d->GetYaxis()->GetNbins()),n_bins_new,h3d->GetZaxis()->GetBinLowEdge(n_bin_low),h3d->GetZaxis()->GetBinUpEdge(n_bin_up));

    for (int i=1;i<=h3d_new->GetXaxis()->GetNbins();i++){
        for (int j=1;j<=h3d_new->GetYaxis()->GetNbins();j++){
            for (int k=1;k<=h3d_new->GetZaxis()->GetNbins();k++){
                h3d_new->SetBinContent(i,j,k,h3d->GetBinContent(i,j,n_bin_low+k-1));
                h3d_new->SetBinError(i,j,k,h3d->GetBinError(i,j,n_bin_low+k-1));
            }
        }
    }

    return  h3d_new;
}
#include <TH1D.h>
#include <TAxis.h>
#include <TArrayD.h>
#include <vector>
//x维度完全相同,y维度相加(可乘以系数k) 加法
TGraphErrors*TGraphErrors_Add(TGraphErrors*g1,TGraphErrors*g2,double k1,double k2) {
    char str[1000];

    int n=g1->GetN();

    double*x1=g1->GetX();
    double*x2=g2->GetX();
    double*y1=g1->GetY();
    double*y2=g2->GetY();

    double*ex1=g1->GetEX();
    double*ex2=g2->GetEX();
    double*ey1=g1->GetEY();
    double*ey2=g2->GetEY();

    double x[1000],y[1000],ex[1000],ey[1000];

    for (int i=0;i<n;i++) {
        x[i]=x1[i];
        ex[i]=ex1[i];

        y[i]=k1*y1[i]+k2*y2[i];
        ey[i]=sqrt(pow(k1*ey1[i],2)+pow(k2*ey2[i],2));
    }

    TGraphErrors*g=new TGraphErrors(n,x,y,ex,ey);
    sprintf(str,"TGraphErrors_Add%s%s%lf%lf",g1->GetName(),g2->GetName(),k1,k2);
    g->SetName(str);

    return g;


}
TH1D* SetRangeX_TH1D(TH1D* h1d, double low, double up) {
    if (!h1d) return nullptr;
    
    // 获取原histogram的信息
    TAxis* xaxis = h1d->GetXaxis();
    int nbins = xaxis->GetNbins();
    
    // 找到low和up对应的bin索引
    int low_bin = xaxis->FindBin(low);
    int up_bin = xaxis->FindBin(up);
    
    // 确保索引在有效范围内
    low_bin = TMath::Max(1, low_bin);
    up_bin = TMath::Min(nbins, up_bin);
    
    // 获取实际的边界值（使用bin的边界而不是中心值）
    double actual_low = xaxis->GetBinLowEdge(low_bin);
    double actual_up = xaxis->GetBinUpEdge(up_bin);
    
    // 计算新histogram的bin数量
    int new_nbins = up_bin - low_bin + 1;
    
    // 构建新的bin边界数组
    std::vector<double> new_bins;
    new_bins.reserve(new_nbins + 1);
    
    // 添加bin边界
    for (int i = low_bin; i <= up_bin + 1; i++) {
        new_bins.push_back(xaxis->GetBinLowEdge(i));
    }
    
    // 创建新histogram名称
    TString new_name = TString::Format("%s_SetRangeX_TH1D_%lf_%lf", 
                                      h1d->GetName(), actual_low, actual_up);
    
    // 创建新的TH1D
    TH1D* new_hist = new TH1D(new_name, h1d->GetTitle(), 
                             new_nbins, new_bins.data());
    
    // 复制bin内容和误差
    for (int i = 1; i <= new_nbins; i++) {
        int old_bin = low_bin + i - 1;
        new_hist->SetBinContent(i, h1d->GetBinContent(old_bin));
        new_hist->SetBinError(i, h1d->GetBinError(old_bin));
    }
    
    // 复制统计信息（可选）
    new_hist->SetEntries(h1d->GetEntries());
    
    return new_hist;
}
//把TH1D转换成为TGraphErrors
TGraphErrors*TH1D_to_TGraphErrors(TH1D*h1d) {
    char str[1000];
    double x[10000],y[10000],ex[10000],ey[10000];
    int n_points=h1d->GetXaxis()->GetNbins();
    for (int i=1;i<=n_points;i++) {
        x[i-1]=h1d->GetXaxis()->GetBinCenter(i);
        y[i-1]=h1d->GetBinContent(i);
        ex[i-1]=(h1d->GetXaxis()->GetBinWidth(i))*0.5;
        ey[i-1]=h1d->GetBinError(i);
    }
    TGraphErrors*g=new TGraphErrors(n_points,x,y,ex,ey);
    sprintf(str,"%s_TH1D_to_TGraphErrors",h1d->GetName());
    g->SetName(str);
    return g;
}
// 把TGraphErrors转换成为TH1D，支持不同的x误差
TH1D* TGraphErrors_to_TH1D(TGraphErrors* g) {
    char str[1000];

    int n_points = g->GetN();
    double* x = g->GetX();
    double* y = g->GetY();
    double* ex = g->GetEX();
    double* ey = g->GetEY();

    // 创建bin边界数组
    double* x_edges = new double[n_points + 1];
    
    // 设置第一个bin的左边界
    x_edges[0] = x[0] - ex[0];
    
    // 设置中间边界（当前bin的右边界 = 下一个bin的左边界）
    for (int i = 1; i < n_points; i++) {
        x_edges[i] = (x[i] - ex[i] + x[i-1] + ex[i-1]) / 2.0;
    }
    
    // 设置最后一个bin的右边界
    x_edges[n_points] = x[n_points-1] + ex[n_points-1];

    sprintf(str, "%s_TGraphErrors_to_TH1D", g->GetName());
    TH1D* h = new TH1D(str, "", n_points, x_edges);

    // 设置bin内容和误差
    for (int i = 1; i <= n_points; i++) {
        h->SetBinContent(i, y[i-1]);
        h->SetBinError(i, ey[i-1]);
    }

    delete[] x_edges; // 释放动态数组
    return h;
}
//创建一个TH1D用于填充一个TF1的下方(需要大于0)
TH1D*FillBelow_TF1(TF1*f,double x_low,double x_up) {
    char str[1000];
    sprintf(str,"%s_FillBelow_TF1",f->GetName());
    int n_points=1000;
    TH1D*h1d=new TH1D(str,";;",n_points,x_low,x_up);
    for (int i=1;i<=n_points;i++) {
        h1d->SetBinContent(i,0);
        h1d->SetBinError(i,f->Eval(h1d->GetXaxis()->GetBinCenter(i)));
    }
    return h1d;
}
//两个TGrapherrors求比值
TGraphErrors*TGraphErrors_Divide(TGraphErrors*g1,TGraphErrors*g2) {
    char str[1000];

    int n=g1->GetN();

    double*x1=g1->GetX();
    double*x2=g2->GetX();
    double*y1=g1->GetY();
    double*y2=g2->GetY();

    double*ex1=g1->GetEX();
    double*ex2=g2->GetEX();
    double*ey1=g1->GetEY();
    double*ey2=g2->GetEY();

    double x[1000],y[1000],ex[1000],ey[1000];


    for (int i=0;i<n;i++) {
        x[i]=x1[i];
        ex[i]=ex1[i];

        y[i]=(y1[i]/y2[i]);
        ey[i]=(sqrt(pow(ey1[i]/y2[i],2)+pow(y1[i]*ey2[i]/y2[i]/y2[i],2)));
    }

    TGraphErrors*g=new TGraphErrors(n,x,y,ex,ey);
    sprintf(str,"TGraphErrors_Divide_(%s,%s)",g1->GetName(),g2->GetName());
    g->SetName(str);

    return g;
}
//直方图积分,求和所有content乘以积分单元dx或者dxdy  dxdydz
double integration_th1d(TH1D*h1d) {
    int n_bins=h1d->GetXaxis()->GetNbins();
    double dx=h1d->GetXaxis()->GetBinWidth(1);
    double counts=0.0;
    for (int i=1;i<=n_bins;i++) {
        counts=counts+h1d->GetBinContent(i);
    }
    return (counts*dx);

}
double error_integration_th1d(TH1D*h1d) {
    int n_bins=h1d->GetXaxis()->GetNbins();
    double dx=h1d->GetXaxis()->GetBinWidth(1);
    double error_counts=0.0;
    for (int i=1;i<=n_bins;i++) {
        error_counts=error_counts+pow(h1d->GetBinError(i),2);
    }
    error_counts=sqrt(error_counts);
    return (error_counts*dx);

}
//用TF1拟合TGraphEr,得到新的外推的范围更大的TH1D
void extrapolate_TH1D_from_TF1_and_TGraphErrors(TGraphErrors*g,TF1*f,TH1D*h1d_new) {
    char str[1000];
    int n_points=g->GetN();
    double*x=g->GetX();
    double*y=g->GetY();
    double*ex=g->GetEX();
    double*ey=g->GetEY();
    
    TFitResultPtr fit_result=g->Fit(f->GetName(),"S R");
    double*parameter=(f->GetParameters());
    double*error_matrix_parameter=(fit_result->GetCovarianceMatrix().GetMatrixArray());

    bool old_points;
    int i,j,k;
    for (i=1;i<=h1d_new->GetXaxis()->GetNbins();i++) {
        
        for (j=0;j<n_points;j++) {
            if ((h1d_new->GetXaxis()->GetBinCenter(i))==(x[j])) break;
        }

        old_points=((j>=0)&&(j<n_points));

        if (old_points){
            h1d_new->SetBinContent(i,y[j]);
            h1d_new->SetBinError(i,ey[j]);
        }
        else {
            h1d_new->SetBinContent(i,f->Eval(h1d_new->GetXaxis()->GetBinCenter(i)));
            h1d_new->SetBinError(i,(f->IntegralError(h1d_new->GetXaxis()->GetBinCenter(i)-0.5*(h1d_new->GetXaxis()->GetBinWidth(i)),h1d_new->GetXaxis()->GetBinCenter(i)+0.5*(h1d_new->GetXaxis()->GetBinWidth(i)),parameter,error_matrix_parameter))/(h1d_new->GetXaxis()->GetBinWidth(i)));
        }
    }
}


//将tgrapherrors改为指定范围,范围之外的点不要了 设置tgrapherrors范围
TGraphErrors* set_range_tgrapherrors(TGraphErrors* g, double x_low, double x_up) {
    if (!g) return nullptr;
    
    // 创建新的 TGraphErrors
    TGraphErrors* g_new = new TGraphErrors();
    g_new->SetName(Form("%sset_range_tgrapherrors_%lf_%lf", g->GetName(),x_low,x_up));
    
    int npoints = g->GetN();
    double x, y, ex, ey;
    int new_index = 0;
    
    // 遍历所有点，只保留在指定范围内的点
    for (int i = 0; i < npoints; i++) {
        g->GetPoint(i, x, y);
        ex = g->GetErrorX(i);
        ey = g->GetErrorY(i);
        
        // 检查点是否在指定范围内
        if (x >= x_low && x <= x_up) {
            g_new->SetPoint(new_index, x, y);
            g_new->SetPointError(new_index, ex, ey);
            new_index++;
        }
    }
    
    // // 复制原始图的样式属性
    // g_new->SetLineColor(g->GetLineColor());
    // g_new->SetLineStyle(g->GetLineStyle());
    // g_new->SetLineWidth(g->GetLineWidth());
    // g_new->SetMarkerColor(g->GetMarkerColor());
    // g_new->SetMarkerStyle(g->GetMarkerStyle());
    // g_new->SetMarkerSize(g->GetMarkerSize());
    // g_new->SetFillColor(g->GetFillColor());
    // g_new->SetFillStyle(g->GetFillStyle());
    
    return g_new;
}


//写一个指定名称(要合法)的空白文件在指定目录
void create_tempfile(char*pwd,char*list){
    char str[1000];
    FILE*fpw;
    sprintf(str,"%s/%s.temp",pwd,list);
    fpw=fopen(str,"w");
    fclose(fpw);
}
double mean_th1d(TH1D*h1d) {
    int num_bins=h1d->GetXaxis()->GetNbins();

    double num=0.0;
    double mean=0.0;
    for (int i=1;i<=num_bins;i++) {
        num=num+(h1d->GetBinContent(i));
        mean=mean+(h1d->GetBinContent(i))*(h1d->GetBinCenter(i));

    }
    mean=mean/num;

    // printf("mean = %lf\n",mean);
    return mean;
}
double error_mean_th1d(TH1D*h1d) {
    int num_bins=h1d->GetXaxis()->GetNbins();

    double num=0.0;
    double mean=0.0;
    for (int i=1;i<=num_bins;i++) {
        num=num+(h1d->GetBinContent(i));
        mean=mean+(h1d->GetBinContent(i))*(h1d->GetBinCenter(i));

    }
    mean=mean/num;

    double error_mean=0.0;
    for (int i=1;i<=num_bins;i++) {

        error_mean=error_mean+pow(((h1d->GetBinCenter(i))-mean)*(h1d->GetBinError(i))/num,2);
    }
    
    error_mean=sqrt(error_mean);

    return error_mean;

}

double standard_deviation_th1d(TH1D*h1d) {
    int num_bins=h1d->GetXaxis()->GetNbins();

    double num=0.0;
    for (int i=1;i<=num_bins;i++) {
        num=num+(h1d->GetBinContent(i));

    }

    double mean=mean_th1d(h1d);

    double s_d=0.0;
    for (int i=1;i<=num_bins;i++) {
        s_d=s_d+pow((h1d->GetBinCenter(i))-mean,2)*(h1d->GetBinContent(i));
    }
    s_d=s_d/(num-1.0);
    s_d=sqrt(s_d);

    // printf("s_d = %lf\n",s_d);


    return s_d;

}
//偏度
double skew_th1d(TH1D*h1d) {
    int num_bins=h1d->GetXaxis()->GetNbins();

    double num=0.0;
    for (int i=1;i<=num_bins;i++) {
        num=num+(h1d->GetBinContent(i));

    }

    double mean=mean_th1d(h1d);
    double sigma=standard_deviation_th1d(h1d);
    double skew=0.0;
    double error_skew=0.0;
    for (int i=1;i<=num_bins;i++) {
        skew=skew+pow(((h1d->GetBinCenter(i))-mean)/sigma,3)*(h1d->GetBinContent(i));
        error_skew=sqrt(pow(error_skew,2)+pow(pow(((h1d->GetBinCenter(i))-mean)/sigma,3)*(h1d->GetBinError(i)),2));

    }

    skew=skew/(num-1.0);

    // printf("skew = %lf\n",skew);


    return skew;
}
double error_skew_th1d(TH1D*h1d) {
    int num_bins=h1d->GetXaxis()->GetNbins();

    double num=0.0;
    for (int i=1;i<=num_bins;i++) {
        num=num+(h1d->GetBinContent(i));

    }

    double mean=mean_th1d(h1d);
    double sigma=standard_deviation_th1d(h1d);
    double skew=0.0;
    double error_skew=0.0;
    for (int i=1;i<=num_bins;i++) {
        skew=skew+pow(((h1d->GetBinCenter(i))-mean)/sigma,3)*(h1d->GetBinContent(i));
        error_skew=sqrt(pow(error_skew,2)+pow(pow(((h1d->GetBinCenter(i))-mean)/sigma,3)*(h1d->GetBinError(i)),2));

    }

    error_skew=error_skew/(num-1.0);

    // printf("skew = %lf\n",skew);


    return error_skew;
}
//冒泡排序对1,并扩展到2  double
void bubble_sort_extend(double*card1,int n,double*card2){
    int i,j;double temp;
    j=n-1;
    for (;j>0;j--) {
        i=0;
        for (;i<j;i++) {
            if (*(card1+i)>*(card1+i+1)) {
                temp=*(card1+i);
                *(card1+i)=*(card1+i+1);
                *(card1+i+1)=temp;

                temp=*(card2+i);
                *(card2+i)=*(card2+i+1);
                *(card2+i+1)=temp;
            }
        }
    }
}
//给TGraphErrors找一个1~4次拟合函数并设好参数
TF1*Get_Function_Fit_TGraphErrors(TGraphErrors*g){
    char str[1000];
    int n=g->GetN();
    double*x=g->GetX();
    double*y=g->GetY();
    double*ex=g->GetEX();
    double*ey=g->GetEY();

    bubble_sort_extend(x,n,y);
    bubble_sort_extend(x,n,ex);
    bubble_sort_extend(x,n,ey);

    double x0,x1,x2,x3,x4;
    double y0,y1,y2,y3,y4;

    TF1*f;

    double x_low=*x,x_up=*x;
    for (int i=0;i<n;i++) {
        if (*(x+i)>x_up) x_up=*(x+i);
        if (*(x+i)<x_low) x_low=*(x+i);
    }

    if (n>=5) {
        x0=*(x+int(double(n)/5.0*0));
        x1=*(x+int(double(n)/5.0*1));
        x2=*(x+int(double(n)/5.0*2));
        x3=*(x+int(double(n)/5.0*3));
        x4=*(x+int(double(n)/5.0*4));

        y0=*(y+int(double(n)/5.0*0));
        y1=*(y+int(double(n)/5.0*1));
        y2=*(y+int(double(n)/5.0*2));
        y3=*(y+int(double(n)/5.0*3));
        y4=*(y+int(double(n)/5.0*4));

        double p[5];

        if (1) {
            p[0]=-((-(((pow(x0,8)*pow(x1,3)*pow(x2,2)-pow(x0,7)*pow(x1,4)*pow(x2,2)-pow(x0,8)*pow(x1,2)*pow(x2,3)+pow(x0,6)*pow(x1,4)*pow(x2,3)+pow(x0,7)*pow(x1,2)*pow(x2,4)-pow(x0,6)*pow(x1,3)*pow(x2,4))*((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)*x4-x0*pow(x4,4))-(pow(x0,4)*x1-x0*pow(x1,4))*(pow(x0,4)*pow(x4,3)-pow(x0,3)*pow(x4,4)))-((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)*x2-x0*pow(x2,4))-(pow(x0,4)*x1-x0*pow(x1,4))*(pow(x0,4)*pow(x2,3)-pow(x0,3)*pow(x2,4)))*((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)*pow(x4,2)-pow(x0,2)*pow(x4,4))-(pow(x0,4)*pow(x1,2)-pow(x0,2)*pow(x1,4))*(pow(x0,4)*pow(x4,3)-pow(x0,3)*pow(x4,4))))*(-(((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)*pow(x3,2)-pow(x0,2)*pow(x3,4))-(pow(x0,4)*pow(x1,2)-pow(x0,2)*pow(x1,4))*(pow(x0,4)*pow(x3,3)-pow(x0,3)*pow(x3,4)))*(-((pow(x0,4)*pow(x2,3)-pow(x0,3)*pow(x2,4))*(pow(x1,4)*y0-pow(x0,4)*y1))+(pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x2,4)*y0-pow(x0,4)*y2)))+(pow(x0,8)*pow(x1,3)*pow(x2,2)-pow(x0,7)*pow(x1,4)*pow(x2,2)-pow(x0,8)*pow(x1,2)*pow(x2,3)+pow(x0,6)*pow(x1,4)*pow(x2,3)+pow(x0,7)*pow(x1,2)*pow(x2,4)-pow(x0,6)*pow(x1,3)*pow(x2,4))*(-((pow(x0,4)*pow(x3,3)-pow(x0,3)*pow(x3,4))*(pow(x1,4)*y0-pow(x0,4)*y1))+(pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x3,4)*y0-pow(x0,4)*y3))))+((pow(x0,8)*pow(x1,3)*pow(x2,2)-pow(x0,7)*pow(x1,4)*pow(x2,2)-pow(x0,8)*pow(x1,2)*pow(x2,3)+pow(x0,6)*pow(x1,4)*pow(x2,3)+pow(x0,7)*pow(x1,2)*pow(x2,4)-pow(x0,6)*pow(x1,3)*pow(x2,4))*((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)*x3-x0*pow(x3,4))-(pow(x0,4)*x1-x0*pow(x1,4))*(pow(x0,4)*pow(x3,3)-pow(x0,3)*pow(x3,4)))-((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)*x2-x0*pow(x2,4))-(pow(x0,4)*x1-x0*pow(x1,4))*(pow(x0,4)*pow(x2,3)-pow(x0,3)*pow(x2,4)))*((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)*pow(x3,2)-pow(x0,2)*pow(x3,4))-(pow(x0,4)*pow(x1,2)-pow(x0,2)*pow(x1,4))*(pow(x0,4)*pow(x3,3)-pow(x0,3)*pow(x3,4))))*(-(((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)*pow(x4,2)-pow(x0,2)*pow(x4,4))-(pow(x0,4)*pow(x1,2)-pow(x0,2)*pow(x1,4))*(pow(x0,4)*pow(x4,3)-pow(x0,3)*pow(x4,4)))*(-((pow(x0,4)*pow(x2,3)-pow(x0,3)*pow(x2,4))*(pow(x1,4)*y0-pow(x0,4)*y1))+(pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x2,4)*y0-pow(x0,4)*y2)))+(pow(x0,8)*pow(x1,3)*pow(x2,2)-pow(x0,7)*pow(x1,4)*pow(x2,2)-pow(x0,8)*pow(x1,2)*pow(x2,3)+pow(x0,6)*pow(x1,4)*pow(x2,3)+pow(x0,7)*pow(x1,2)*pow(x2,4)-pow(x0,6)*pow(x1,3)*pow(x2,4))*(-((pow(x0,4)*pow(x4,3)-pow(x0,3)*pow(x4,4))*(pow(x1,4)*y0-pow(x0,4)*y1))+(pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x4,4)*y0-pow(x0,4)*y4))))/(((pow(x0,8)*pow(x1,3)*pow(x2,2)-pow(x0,7)*pow(x1,4)*pow(x2,2)-pow(x0,8)*pow(x1,2)*pow(x2,3)+pow(x0,6)*pow(x1,4)*pow(x2,3)+pow(x0,7)*pow(x1,2)*pow(x2,4)-pow(x0,6)*pow(x1,3)*pow(x2,4))*((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)*x3-x0*pow(x3,4))-(pow(x0,4)*x1-x0*pow(x1,4))*(pow(x0,4)*pow(x3,3)-pow(x0,3)*pow(x3,4)))-((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)*x2-x0*pow(x2,4))-(pow(x0,4)*x1-x0*pow(x1,4))*(pow(x0,4)*pow(x2,3)-pow(x0,3)*pow(x2,4)))*((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)*pow(x3,2)-pow(x0,2)*pow(x3,4))-(pow(x0,4)*pow(x1,2)-pow(x0,2)*pow(x1,4))*(pow(x0,4)*pow(x3,3)-pow(x0,3)*pow(x3,4))))*((pow(x0,8)*pow(x1,3)*pow(x2,2)-pow(x0,7)*pow(x1,4)*pow(x2,2)-pow(x0,8)*pow(x1,2)*pow(x2,3)+pow(x0,6)*pow(x1,4)*pow(x2,3)+pow(x0,7)*pow(x1,2)*pow(x2,4)-pow(x0,6)*pow(x1,3)*pow(x2,4))*((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)-pow(x4,4))-(pow(x0,4)-pow(x1,4))*(pow(x0,4)*pow(x4,3)-pow(x0,3)*pow(x4,4)))-((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)-pow(x2,4))-(pow(x0,4)-pow(x1,4))*(pow(x0,4)*pow(x2,3)-pow(x0,3)*pow(x2,4)))*((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)*pow(x4,2)-pow(x0,2)*pow(x4,4))-(pow(x0,4)*pow(x1,2)-pow(x0,2)*pow(x1,4))*(pow(x0,4)*pow(x4,3)-pow(x0,3)*pow(x4,4))))-((pow(x0,8)*pow(x1,3)*pow(x2,2)-pow(x0,7)*pow(x1,4)*pow(x2,2)-pow(x0,8)*pow(x1,2)*pow(x2,3)+pow(x0,6)*pow(x1,4)*pow(x2,3)+pow(x0,7)*pow(x1,2)*pow(x2,4)-pow(x0,6)*pow(x1,3)*pow(x2,4))*((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)-pow(x3,4))-(pow(x0,4)-pow(x1,4))*(pow(x0,4)*pow(x3,3)-pow(x0,3)*pow(x3,4)))-((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)-pow(x2,4))-(pow(x0,4)-pow(x1,4))*(pow(x0,4)*pow(x2,3)-pow(x0,3)*pow(x2,4)))*((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)*pow(x3,2)-pow(x0,2)*pow(x3,4))-(pow(x0,4)*pow(x1,2)-pow(x0,2)*pow(x1,4))*(pow(x0,4)*pow(x3,3)-pow(x0,3)*pow(x3,4))))*((pow(x0,8)*pow(x1,3)*pow(x2,2)-pow(x0,7)*pow(x1,4)*pow(x2,2)-pow(x0,8)*pow(x1,2)*pow(x2,3)+pow(x0,6)*pow(x1,4)*pow(x2,3)+pow(x0,7)*pow(x1,2)*pow(x2,4)-pow(x0,6)*pow(x1,3)*pow(x2,4))*((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)*x4-x0*pow(x4,4))-(pow(x0,4)*x1-x0*pow(x1,4))*(pow(x0,4)*pow(x4,3)-pow(x0,3)*pow(x4,4)))-((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)*x2-x0*pow(x2,4))-(pow(x0,4)*x1-x0*pow(x1,4))*(pow(x0,4)*pow(x2,3)-pow(x0,3)*pow(x2,4)))*((pow(x0,4)*pow(x1,3)-pow(x0,3)*pow(x1,4))*(pow(x0,4)*pow(x4,2)-pow(x0,2)*pow(x4,4))-(pow(x0,4)*pow(x1,2)-pow(x0,2)*pow(x1,4))*(pow(x0,4)*pow(x4,3)-pow(x0,3)*pow(x4,4))))));
            p[1]=-((pow(x1,4)*pow(x2,3)*pow(x3,2)*y0-pow(x1,3)*pow(x2,4)*pow(x3,2)*y0-pow(x1,4)*pow(x2,2)*pow(x3,3)*y0+pow(x1,2)*pow(x2,4)*pow(x3,3)*y0+pow(x1,3)*pow(x2,2)*pow(x3,4)*y0-pow(x1,2)*pow(x2,3)*pow(x3,4)*y0-pow(x1,4)*pow(x2,3)*pow(x4,2)*y0+pow(x1,3)*pow(x2,4)*pow(x4,2)*y0+pow(x1,4)*pow(x3,3)*pow(x4,2)*y0-pow(x2,4)*pow(x3,3)*pow(x4,2)*y0-pow(x1,3)*pow(x3,4)*pow(x4,2)*y0+pow(x2,3)*pow(x3,4)*pow(x4,2)*y0+pow(x1,4)*pow(x2,2)*pow(x4,3)*y0-pow(x1,2)*pow(x2,4)*pow(x4,3)*y0-pow(x1,4)*pow(x3,2)*pow(x4,3)*y0+pow(x2,4)*pow(x3,2)*pow(x4,3)*y0+pow(x1,2)*pow(x3,4)*pow(x4,3)*y0-pow(x2,2)*pow(x3,4)*pow(x4,3)*y0-pow(x1,3)*pow(x2,2)*pow(x4,4)*y0+pow(x1,2)*pow(x2,3)*pow(x4,4)*y0+pow(x1,3)*pow(x3,2)*pow(x4,4)*y0-pow(x2,3)*pow(x3,2)*pow(x4,4)*y0-pow(x1,2)*pow(x3,3)*pow(x4,4)*y0+pow(x2,2)*pow(x3,3)*pow(x4,4)*y0-pow(x0,4)*pow(x2,3)*pow(x3,2)*y1+pow(x0,3)*pow(x2,4)*pow(x3,2)*y1+pow(x0,4)*pow(x2,2)*pow(x3,3)*y1-pow(x0,2)*pow(x2,4)*pow(x3,3)*y1-pow(x0,3)*pow(x2,2)*pow(x3,4)*y1+pow(x0,2)*pow(x2,3)*pow(x3,4)*y1+pow(x0,4)*pow(x2,3)*pow(x4,2)*y1-pow(x0,3)*pow(x2,4)*pow(x4,2)*y1-pow(x0,4)*pow(x3,3)*pow(x4,2)*y1+pow(x2,4)*pow(x3,3)*pow(x4,2)*y1+pow(x0,3)*pow(x3,4)*pow(x4,2)*y1-pow(x2,3)*pow(x3,4)*pow(x4,2)*y1-pow(x0,4)*pow(x2,2)*pow(x4,3)*y1+pow(x0,2)*pow(x2,4)*pow(x4,3)*y1+pow(x0,4)*pow(x3,2)*pow(x4,3)*y1-pow(x2,4)*pow(x3,2)*pow(x4,3)*y1-pow(x0,2)*pow(x3,4)*pow(x4,3)*y1+pow(x2,2)*pow(x3,4)*pow(x4,3)*y1+pow(x0,3)*pow(x2,2)*pow(x4,4)*y1-pow(x0,2)*pow(x2,3)*pow(x4,4)*y1-pow(x0,3)*pow(x3,2)*pow(x4,4)*y1+pow(x2,3)*pow(x3,2)*pow(x4,4)*y1+pow(x0,2)*pow(x3,3)*pow(x4,4)*y1-pow(x2,2)*pow(x3,3)*pow(x4,4)*y1+pow(x0,4)*pow(x1,3)*pow(x3,2)*y2-pow(x0,3)*pow(x1,4)*pow(x3,2)*y2-pow(x0,4)*pow(x1,2)*pow(x3,3)*y2+pow(x0,2)*pow(x1,4)*pow(x3,3)*y2+pow(x0,3)*pow(x1,2)*pow(x3,4)*y2-pow(x0,2)*pow(x1,3)*pow(x3,4)*y2-pow(x0,4)*pow(x1,3)*pow(x4,2)*y2+pow(x0,3)*pow(x1,4)*pow(x4,2)*y2+pow(x0,4)*pow(x3,3)*pow(x4,2)*y2-pow(x1,4)*pow(x3,3)*pow(x4,2)*y2-pow(x0,3)*pow(x3,4)*pow(x4,2)*y2+pow(x1,3)*pow(x3,4)*pow(x4,2)*y2+pow(x0,4)*pow(x1,2)*pow(x4,3)*y2-pow(x0,2)*pow(x1,4)*pow(x4,3)*y2-pow(x0,4)*pow(x3,2)*pow(x4,3)*y2+pow(x1,4)*pow(x3,2)*pow(x4,3)*y2+pow(x0,2)*pow(x3,4)*pow(x4,3)*y2-pow(x1,2)*pow(x3,4)*pow(x4,3)*y2-pow(x0,3)*pow(x1,2)*pow(x4,4)*y2+pow(x0,2)*pow(x1,3)*pow(x4,4)*y2+pow(x0,3)*pow(x3,2)*pow(x4,4)*y2-pow(x1,3)*pow(x3,2)*pow(x4,4)*y2-pow(x0,2)*pow(x3,3)*pow(x4,4)*y2+pow(x1,2)*pow(x3,3)*pow(x4,4)*y2-pow(x0,4)*pow(x1,3)*pow(x2,2)*y3+pow(x0,3)*pow(x1,4)*pow(x2,2)*y3+pow(x0,4)*pow(x1,2)*pow(x2,3)*y3-pow(x0,2)*pow(x1,4)*pow(x2,3)*y3-pow(x0,3)*pow(x1,2)*pow(x2,4)*y3+pow(x0,2)*pow(x1,3)*pow(x2,4)*y3+pow(x0,4)*pow(x1,3)*pow(x4,2)*y3-pow(x0,3)*pow(x1,4)*pow(x4,2)*y3-pow(x0,4)*pow(x2,3)*pow(x4,2)*y3+pow(x1,4)*pow(x2,3)*pow(x4,2)*y3+pow(x0,3)*pow(x2,4)*pow(x4,2)*y3-pow(x1,3)*pow(x2,4)*pow(x4,2)*y3-pow(x0,4)*pow(x1,2)*pow(x4,3)*y3+pow(x0,2)*pow(x1,4)*pow(x4,3)*y3+pow(x0,4)*pow(x2,2)*pow(x4,3)*y3-pow(x1,4)*pow(x2,2)*pow(x4,3)*y3-pow(x0,2)*pow(x2,4)*pow(x4,3)*y3+pow(x1,2)*pow(x2,4)*pow(x4,3)*y3+pow(x0,3)*pow(x1,2)*pow(x4,4)*y3-pow(x0,2)*pow(x1,3)*pow(x4,4)*y3-pow(x0,3)*pow(x2,2)*pow(x4,4)*y3+pow(x1,3)*pow(x2,2)*pow(x4,4)*y3+pow(x0,2)*pow(x2,3)*pow(x4,4)*y3-pow(x1,2)*pow(x2,3)*pow(x4,4)*y3+pow(x0,4)*pow(x1,3)*pow(x2,2)*y4-pow(x0,3)*pow(x1,4)*pow(x2,2)*y4-pow(x0,4)*pow(x1,2)*pow(x2,3)*y4+pow(x0,2)*pow(x1,4)*pow(x2,3)*y4+pow(x0,3)*pow(x1,2)*pow(x2,4)*y4-pow(x0,2)*pow(x1,3)*pow(x2,4)*y4-pow(x0,4)*pow(x1,3)*pow(x3,2)*y4+pow(x0,3)*pow(x1,4)*pow(x3,2)*y4+pow(x0,4)*pow(x2,3)*pow(x3,2)*y4-pow(x1,4)*pow(x2,3)*pow(x3,2)*y4-pow(x0,3)*pow(x2,4)*pow(x3,2)*y4+pow(x1,3)*pow(x2,4)*pow(x3,2)*y4+pow(x0,4)*pow(x1,2)*pow(x3,3)*y4-pow(x0,2)*pow(x1,4)*pow(x3,3)*y4-pow(x0,4)*pow(x2,2)*pow(x3,3)*y4+pow(x1,4)*pow(x2,2)*pow(x3,3)*y4+pow(x0,2)*pow(x2,4)*pow(x3,3)*y4-pow(x1,2)*pow(x2,4)*pow(x3,3)*y4-pow(x0,3)*pow(x1,2)*pow(x3,4)*y4+pow(x0,2)*pow(x1,3)*pow(x3,4)*y4+pow(x0,3)*pow(x2,2)*pow(x3,4)*y4-pow(x1,3)*pow(x2,2)*pow(x3,4)*y4-pow(x0,2)*pow(x2,3)*pow(x3,4)*y4+pow(x1,2)*pow(x2,3)*pow(x3,4)*y4)/((x0-x1)*(x0-x2)*(x1-x2)*(x0-x3)*(x1-x3)*(x2-x3)*(x0-x4)*(x1-x4)*(x2-x4)*(x3-x4)));
            p[2]=-((-pow(x1,4)*pow(x2,3)*x3*y0+pow(x1,3)*pow(x2,4)*x3*y0+pow(x1,4)*x2*pow(x3,3)*y0-x1*pow(x2,4)*pow(x3,3)*y0-pow(x1,3)*x2*pow(x3,4)*y0+x1*pow(x2,3)*pow(x3,4)*y0+pow(x1,4)*pow(x2,3)*x4*y0-pow(x1,3)*pow(x2,4)*x4*y0-pow(x1,4)*pow(x3,3)*x4*y0+pow(x2,4)*pow(x3,3)*x4*y0+pow(x1,3)*pow(x3,4)*x4*y0-pow(x2,3)*pow(x3,4)*x4*y0-pow(x1,4)*x2*pow(x4,3)*y0+x1*pow(x2,4)*pow(x4,3)*y0+pow(x1,4)*x3*pow(x4,3)*y0-pow(x2,4)*x3*pow(x4,3)*y0-x1*pow(x3,4)*pow(x4,3)*y0+x2*pow(x3,4)*pow(x4,3)*y0+pow(x1,3)*x2*pow(x4,4)*y0-x1*pow(x2,3)*pow(x4,4)*y0-pow(x1,3)*x3*pow(x4,4)*y0+pow(x2,3)*x3*pow(x4,4)*y0+x1*pow(x3,3)*pow(x4,4)*y0-x2*pow(x3,3)*pow(x4,4)*y0+pow(x0,4)*pow(x2,3)*x3*y1-pow(x0,3)*pow(x2,4)*x3*y1-pow(x0,4)*x2*pow(x3,3)*y1+x0*pow(x2,4)*pow(x3,3)*y1+pow(x0,3)*x2*pow(x3,4)*y1-x0*pow(x2,3)*pow(x3,4)*y1-pow(x0,4)*pow(x2,3)*x4*y1+pow(x0,3)*pow(x2,4)*x4*y1+pow(x0,4)*pow(x3,3)*x4*y1-pow(x2,4)*pow(x3,3)*x4*y1-pow(x0,3)*pow(x3,4)*x4*y1+pow(x2,3)*pow(x3,4)*x4*y1+pow(x0,4)*x2*pow(x4,3)*y1-x0*pow(x2,4)*pow(x4,3)*y1-pow(x0,4)*x3*pow(x4,3)*y1+pow(x2,4)*x3*pow(x4,3)*y1+x0*pow(x3,4)*pow(x4,3)*y1-x2*pow(x3,4)*pow(x4,3)*y1-pow(x0,3)*x2*pow(x4,4)*y1+x0*pow(x2,3)*pow(x4,4)*y1+pow(x0,3)*x3*pow(x4,4)*y1-pow(x2,3)*x3*pow(x4,4)*y1-x0*pow(x3,3)*pow(x4,4)*y1+x2*pow(x3,3)*pow(x4,4)*y1-pow(x0,4)*pow(x1,3)*x3*y2+pow(x0,3)*pow(x1,4)*x3*y2+pow(x0,4)*x1*pow(x3,3)*y2-x0*pow(x1,4)*pow(x3,3)*y2-pow(x0,3)*x1*pow(x3,4)*y2+x0*pow(x1,3)*pow(x3,4)*y2+pow(x0,4)*pow(x1,3)*x4*y2-pow(x0,3)*pow(x1,4)*x4*y2-pow(x0,4)*pow(x3,3)*x4*y2+pow(x1,4)*pow(x3,3)*x4*y2+pow(x0,3)*pow(x3,4)*x4*y2-pow(x1,3)*pow(x3,4)*x4*y2-pow(x0,4)*x1*pow(x4,3)*y2+x0*pow(x1,4)*pow(x4,3)*y2+pow(x0,4)*x3*pow(x4,3)*y2-pow(x1,4)*x3*pow(x4,3)*y2-x0*pow(x3,4)*pow(x4,3)*y2+x1*pow(x3,4)*pow(x4,3)*y2+pow(x0,3)*x1*pow(x4,4)*y2-x0*pow(x1,3)*pow(x4,4)*y2-pow(x0,3)*x3*pow(x4,4)*y2+pow(x1,3)*x3*pow(x4,4)*y2+x0*pow(x3,3)*pow(x4,4)*y2-x1*pow(x3,3)*pow(x4,4)*y2+pow(x0,4)*pow(x1,3)*x2*y3-pow(x0,3)*pow(x1,4)*x2*y3-pow(x0,4)*x1*pow(x2,3)*y3+x0*pow(x1,4)*pow(x2,3)*y3+pow(x0,3)*x1*pow(x2,4)*y3-x0*pow(x1,3)*pow(x2,4)*y3-pow(x0,4)*pow(x1,3)*x4*y3+pow(x0,3)*pow(x1,4)*x4*y3+pow(x0,4)*pow(x2,3)*x4*y3-pow(x1,4)*pow(x2,3)*x4*y3-pow(x0,3)*pow(x2,4)*x4*y3+pow(x1,3)*pow(x2,4)*x4*y3+pow(x0,4)*x1*pow(x4,3)*y3-x0*pow(x1,4)*pow(x4,3)*y3-pow(x0,4)*x2*pow(x4,3)*y3+pow(x1,4)*x2*pow(x4,3)*y3+x0*pow(x2,4)*pow(x4,3)*y3-x1*pow(x2,4)*pow(x4,3)*y3-pow(x0,3)*x1*pow(x4,4)*y3+x0*pow(x1,3)*pow(x4,4)*y3+pow(x0,3)*x2*pow(x4,4)*y3-pow(x1,3)*x2*pow(x4,4)*y3-x0*pow(x2,3)*pow(x4,4)*y3+x1*pow(x2,3)*pow(x4,4)*y3-pow(x0,4)*pow(x1,3)*x2*y4+pow(x0,3)*pow(x1,4)*x2*y4+pow(x0,4)*x1*pow(x2,3)*y4-x0*pow(x1,4)*pow(x2,3)*y4-pow(x0,3)*x1*pow(x2,4)*y4+x0*pow(x1,3)*pow(x2,4)*y4+pow(x0,4)*pow(x1,3)*x3*y4-pow(x0,3)*pow(x1,4)*x3*y4-pow(x0,4)*pow(x2,3)*x3*y4+pow(x1,4)*pow(x2,3)*x3*y4+pow(x0,3)*pow(x2,4)*x3*y4-pow(x1,3)*pow(x2,4)*x3*y4-pow(x0,4)*x1*pow(x3,3)*y4+x0*pow(x1,4)*pow(x3,3)*y4+pow(x0,4)*x2*pow(x3,3)*y4-pow(x1,4)*x2*pow(x3,3)*y4-x0*pow(x2,4)*pow(x3,3)*y4+x1*pow(x2,4)*pow(x3,3)*y4+pow(x0,3)*x1*pow(x3,4)*y4-x0*pow(x1,3)*pow(x3,4)*y4-pow(x0,3)*x2*pow(x3,4)*y4+pow(x1,3)*x2*pow(x3,4)*y4+x0*pow(x2,3)*pow(x3,4)*y4-x1*pow(x2,3)*pow(x3,4)*y4)/((x0-x1)*(x0-x2)*(x1-x2)*(x0-x3)*(x1-x3)*(x2-x3)*(x0-x4)*(x1-x4)*(x2-x4)*(x3-x4)));
            p[3]=-((pow(x1,4)*pow(x2,2)*x3*y0-pow(x1,2)*pow(x2,4)*x3*y0-pow(x1,4)*x2*pow(x3,2)*y0+x1*pow(x2,4)*pow(x3,2)*y0+pow(x1,2)*x2*pow(x3,4)*y0-x1*pow(x2,2)*pow(x3,4)*y0-pow(x1,4)*pow(x2,2)*x4*y0+pow(x1,2)*pow(x2,4)*x4*y0+pow(x1,4)*pow(x3,2)*x4*y0-pow(x2,4)*pow(x3,2)*x4*y0-pow(x1,2)*pow(x3,4)*x4*y0+pow(x2,2)*pow(x3,4)*x4*y0+pow(x1,4)*x2*pow(x4,2)*y0-x1*pow(x2,4)*pow(x4,2)*y0-pow(x1,4)*x3*pow(x4,2)*y0+pow(x2,4)*x3*pow(x4,2)*y0+x1*pow(x3,4)*pow(x4,2)*y0-x2*pow(x3,4)*pow(x4,2)*y0-pow(x1,2)*x2*pow(x4,4)*y0+x1*pow(x2,2)*pow(x4,4)*y0+pow(x1,2)*x3*pow(x4,4)*y0-pow(x2,2)*x3*pow(x4,4)*y0-x1*pow(x3,2)*pow(x4,4)*y0+x2*pow(x3,2)*pow(x4,4)*y0-pow(x0,4)*pow(x2,2)*x3*y1+pow(x0,2)*pow(x2,4)*x3*y1+pow(x0,4)*x2*pow(x3,2)*y1-x0*pow(x2,4)*pow(x3,2)*y1-pow(x0,2)*x2*pow(x3,4)*y1+x0*pow(x2,2)*pow(x3,4)*y1+pow(x0,4)*pow(x2,2)*x4*y1-pow(x0,2)*pow(x2,4)*x4*y1-pow(x0,4)*pow(x3,2)*x4*y1+pow(x2,4)*pow(x3,2)*x4*y1+pow(x0,2)*pow(x3,4)*x4*y1-pow(x2,2)*pow(x3,4)*x4*y1-pow(x0,4)*x2*pow(x4,2)*y1+x0*pow(x2,4)*pow(x4,2)*y1+pow(x0,4)*x3*pow(x4,2)*y1-pow(x2,4)*x3*pow(x4,2)*y1-x0*pow(x3,4)*pow(x4,2)*y1+x2*pow(x3,4)*pow(x4,2)*y1+pow(x0,2)*x2*pow(x4,4)*y1-x0*pow(x2,2)*pow(x4,4)*y1-pow(x0,2)*x3*pow(x4,4)*y1+pow(x2,2)*x3*pow(x4,4)*y1+x0*pow(x3,2)*pow(x4,4)*y1-x2*pow(x3,2)*pow(x4,4)*y1+pow(x0,4)*pow(x1,2)*x3*y2-pow(x0,2)*pow(x1,4)*x3*y2-pow(x0,4)*x1*pow(x3,2)*y2+x0*pow(x1,4)*pow(x3,2)*y2+pow(x0,2)*x1*pow(x3,4)*y2-x0*pow(x1,2)*pow(x3,4)*y2-pow(x0,4)*pow(x1,2)*x4*y2+pow(x0,2)*pow(x1,4)*x4*y2+pow(x0,4)*pow(x3,2)*x4*y2-pow(x1,4)*pow(x3,2)*x4*y2-pow(x0,2)*pow(x3,4)*x4*y2+pow(x1,2)*pow(x3,4)*x4*y2+pow(x0,4)*x1*pow(x4,2)*y2-x0*pow(x1,4)*pow(x4,2)*y2-pow(x0,4)*x3*pow(x4,2)*y2+pow(x1,4)*x3*pow(x4,2)*y2+x0*pow(x3,4)*pow(x4,2)*y2-x1*pow(x3,4)*pow(x4,2)*y2-pow(x0,2)*x1*pow(x4,4)*y2+x0*pow(x1,2)*pow(x4,4)*y2+pow(x0,2)*x3*pow(x4,4)*y2-pow(x1,2)*x3*pow(x4,4)*y2-x0*pow(x3,2)*pow(x4,4)*y2+x1*pow(x3,2)*pow(x4,4)*y2-pow(x0,4)*pow(x1,2)*x2*y3+pow(x0,2)*pow(x1,4)*x2*y3+pow(x0,4)*x1*pow(x2,2)*y3-x0*pow(x1,4)*pow(x2,2)*y3-pow(x0,2)*x1*pow(x2,4)*y3+x0*pow(x1,2)*pow(x2,4)*y3+pow(x0,4)*pow(x1,2)*x4*y3-pow(x0,2)*pow(x1,4)*x4*y3-pow(x0,4)*pow(x2,2)*x4*y3+pow(x1,4)*pow(x2,2)*x4*y3+pow(x0,2)*pow(x2,4)*x4*y3-pow(x1,2)*pow(x2,4)*x4*y3-pow(x0,4)*x1*pow(x4,2)*y3+x0*pow(x1,4)*pow(x4,2)*y3+pow(x0,4)*x2*pow(x4,2)*y3-pow(x1,4)*x2*pow(x4,2)*y3-x0*pow(x2,4)*pow(x4,2)*y3+x1*pow(x2,4)*pow(x4,2)*y3+pow(x0,2)*x1*pow(x4,4)*y3-x0*pow(x1,2)*pow(x4,4)*y3-pow(x0,2)*x2*pow(x4,4)*y3+pow(x1,2)*x2*pow(x4,4)*y3+x0*pow(x2,2)*pow(x4,4)*y3-x1*pow(x2,2)*pow(x4,4)*y3+pow(x0,4)*pow(x1,2)*x2*y4-pow(x0,2)*pow(x1,4)*x2*y4-pow(x0,4)*x1*pow(x2,2)*y4+x0*pow(x1,4)*pow(x2,2)*y4+pow(x0,2)*x1*pow(x2,4)*y4-x0*pow(x1,2)*pow(x2,4)*y4-pow(x0,4)*pow(x1,2)*x3*y4+pow(x0,2)*pow(x1,4)*x3*y4+pow(x0,4)*pow(x2,2)*x3*y4-pow(x1,4)*pow(x2,2)*x3*y4-pow(x0,2)*pow(x2,4)*x3*y4+pow(x1,2)*pow(x2,4)*x3*y4+pow(x0,4)*x1*pow(x3,2)*y4-x0*pow(x1,4)*pow(x3,2)*y4-pow(x0,4)*x2*pow(x3,2)*y4+pow(x1,4)*x2*pow(x3,2)*y4+x0*pow(x2,4)*pow(x3,2)*y4-x1*pow(x2,4)*pow(x3,2)*y4-pow(x0,2)*x1*pow(x3,4)*y4+x0*pow(x1,2)*pow(x3,4)*y4+pow(x0,2)*x2*pow(x3,4)*y4-pow(x1,2)*x2*pow(x3,4)*y4-x0*pow(x2,2)*pow(x3,4)*y4+x1*pow(x2,2)*pow(x3,4)*y4)/((x0-x1)*(x0-x2)*(x1-x2)*(x0-x3)*(x1-x3)*(x2-x3)*(x0-x4)*(x1-x4)*(x2-x4)*(x3-x4)));
            p[4]=-((-pow(x1,3)*pow(x2,2)*x3*y0+pow(x1,2)*pow(x2,3)*x3*y0+pow(x1,3)*x2*pow(x3,2)*y0-x1*pow(x2,3)*pow(x3,2)*y0-pow(x1,2)*x2*pow(x3,3)*y0+x1*pow(x2,2)*pow(x3,3)*y0+pow(x1,3)*pow(x2,2)*x4*y0-pow(x1,2)*pow(x2,3)*x4*y0-pow(x1,3)*pow(x3,2)*x4*y0+pow(x2,3)*pow(x3,2)*x4*y0+pow(x1,2)*pow(x3,3)*x4*y0-pow(x2,2)*pow(x3,3)*x4*y0-pow(x1,3)*x2*pow(x4,2)*y0+x1*pow(x2,3)*pow(x4,2)*y0+pow(x1,3)*x3*pow(x4,2)*y0-pow(x2,3)*x3*pow(x4,2)*y0-x1*pow(x3,3)*pow(x4,2)*y0+x2*pow(x3,3)*pow(x4,2)*y0+pow(x1,2)*x2*pow(x4,3)*y0-x1*pow(x2,2)*pow(x4,3)*y0-pow(x1,2)*x3*pow(x4,3)*y0+pow(x2,2)*x3*pow(x4,3)*y0+x1*pow(x3,2)*pow(x4,3)*y0-x2*pow(x3,2)*pow(x4,3)*y0+pow(x0,3)*pow(x2,2)*x3*y1-pow(x0,2)*pow(x2,3)*x3*y1-pow(x0,3)*x2*pow(x3,2)*y1+x0*pow(x2,3)*pow(x3,2)*y1+pow(x0,2)*x2*pow(x3,3)*y1-x0*pow(x2,2)*pow(x3,3)*y1-pow(x0,3)*pow(x2,2)*x4*y1+pow(x0,2)*pow(x2,3)*x4*y1+pow(x0,3)*pow(x3,2)*x4*y1-pow(x2,3)*pow(x3,2)*x4*y1-pow(x0,2)*pow(x3,3)*x4*y1+pow(x2,2)*pow(x3,3)*x4*y1+pow(x0,3)*x2*pow(x4,2)*y1-x0*pow(x2,3)*pow(x4,2)*y1-pow(x0,3)*x3*pow(x4,2)*y1+pow(x2,3)*x3*pow(x4,2)*y1+x0*pow(x3,3)*pow(x4,2)*y1-x2*pow(x3,3)*pow(x4,2)*y1-pow(x0,2)*x2*pow(x4,3)*y1+x0*pow(x2,2)*pow(x4,3)*y1+pow(x0,2)*x3*pow(x4,3)*y1-pow(x2,2)*x3*pow(x4,3)*y1-x0*pow(x3,2)*pow(x4,3)*y1+x2*pow(x3,2)*pow(x4,3)*y1-pow(x0,3)*pow(x1,2)*x3*y2+pow(x0,2)*pow(x1,3)*x3*y2+pow(x0,3)*x1*pow(x3,2)*y2-x0*pow(x1,3)*pow(x3,2)*y2-pow(x0,2)*x1*pow(x3,3)*y2+x0*pow(x1,2)*pow(x3,3)*y2+pow(x0,3)*pow(x1,2)*x4*y2-pow(x0,2)*pow(x1,3)*x4*y2-pow(x0,3)*pow(x3,2)*x4*y2+pow(x1,3)*pow(x3,2)*x4*y2+pow(x0,2)*pow(x3,3)*x4*y2-pow(x1,2)*pow(x3,3)*x4*y2-pow(x0,3)*x1*pow(x4,2)*y2+x0*pow(x1,3)*pow(x4,2)*y2+pow(x0,3)*x3*pow(x4,2)*y2-pow(x1,3)*x3*pow(x4,2)*y2-x0*pow(x3,3)*pow(x4,2)*y2+x1*pow(x3,3)*pow(x4,2)*y2+pow(x0,2)*x1*pow(x4,3)*y2-x0*pow(x1,2)*pow(x4,3)*y2-pow(x0,2)*x3*pow(x4,3)*y2+pow(x1,2)*x3*pow(x4,3)*y2+x0*pow(x3,2)*pow(x4,3)*y2-x1*pow(x3,2)*pow(x4,3)*y2+pow(x0,3)*pow(x1,2)*x2*y3-pow(x0,2)*pow(x1,3)*x2*y3-pow(x0,3)*x1*pow(x2,2)*y3+x0*pow(x1,3)*pow(x2,2)*y3+pow(x0,2)*x1*pow(x2,3)*y3-x0*pow(x1,2)*pow(x2,3)*y3-pow(x0,3)*pow(x1,2)*x4*y3+pow(x0,2)*pow(x1,3)*x4*y3+pow(x0,3)*pow(x2,2)*x4*y3-pow(x1,3)*pow(x2,2)*x4*y3-pow(x0,2)*pow(x2,3)*x4*y3+pow(x1,2)*pow(x2,3)*x4*y3+pow(x0,3)*x1*pow(x4,2)*y3-x0*pow(x1,3)*pow(x4,2)*y3-pow(x0,3)*x2*pow(x4,2)*y3+pow(x1,3)*x2*pow(x4,2)*y3+x0*pow(x2,3)*pow(x4,2)*y3-x1*pow(x2,3)*pow(x4,2)*y3-pow(x0,2)*x1*pow(x4,3)*y3+x0*pow(x1,2)*pow(x4,3)*y3+pow(x0,2)*x2*pow(x4,3)*y3-pow(x1,2)*x2*pow(x4,3)*y3-x0*pow(x2,2)*pow(x4,3)*y3+x1*pow(x2,2)*pow(x4,3)*y3-pow(x0,3)*pow(x1,2)*x2*y4+pow(x0,2)*pow(x1,3)*x2*y4+pow(x0,3)*x1*pow(x2,2)*y4-x0*pow(x1,3)*pow(x2,2)*y4-pow(x0,2)*x1*pow(x2,3)*y4+x0*pow(x1,2)*pow(x2,3)*y4+pow(x0,3)*pow(x1,2)*x3*y4-pow(x0,2)*pow(x1,3)*x3*y4-pow(x0,3)*pow(x2,2)*x3*y4+pow(x1,3)*pow(x2,2)*x3*y4+pow(x0,2)*pow(x2,3)*x3*y4-pow(x1,2)*pow(x2,3)*x3*y4-pow(x0,3)*x1*pow(x3,2)*y4+x0*pow(x1,3)*pow(x3,2)*y4+pow(x0,3)*x2*pow(x3,2)*y4-pow(x1,3)*x2*pow(x3,2)*y4-x0*pow(x2,3)*pow(x3,2)*y4+x1*pow(x2,3)*pow(x3,2)*y4+pow(x0,2)*x1*pow(x3,3)*y4-x0*pow(x1,2)*pow(x3,3)*y4-pow(x0,2)*x2*pow(x3,3)*y4+pow(x1,2)*x2*pow(x3,3)*y4+x0*pow(x2,2)*pow(x3,3)*y4-x1*pow(x2,2)*pow(x3,3)*y4)/((x0-x1)*(x0-x2)*(x1-x2)*(x0-x3)*(x1-x3)*(x2-x3)*(x0-x4)*(x1-x4)*(x2-x4)*(x3-x4)));

        }

        sprintf(str,"(Get_Function_Fit_TGraphErrors_%s)",g->GetName());
        f=new TF1(str,"[4]*pow(x,4)+[3]*pow(x,3)+[2]*pow(x,2)+[1]*x+[0]",x_low,x_up);
        f->SetParameters(p);

    }
    else if (n==4) {
        x0=*(x+0);
        x1=*(x+1);
        x2=*(x+2);
        x3=*(x+3);

        y0=*(y+0);
        y1=*(y+1);
        y2=*(y+2);
        y3=*(y+3);

        double p[4];

        if (1) {
            p[0]=-((pow(x1,3)*pow(x2,2)*x3*y0-pow(x1,2)*pow(x2,3)*x3*y0-pow(x1,3)*x2*pow(x3,2)*y0+x1*pow(x2,3)*pow(x3,2)*y0+pow(x1,2)*x2*pow(x3,3)*y0-x1*pow(x2,2)*pow(x3,3)*y0-pow(x0,3)*pow(x2,2)*x3*y1+pow(x0,2)*pow(x2,3)*x3*y1+pow(x0,3)*x2*pow(x3,2)*y1-x0*pow(x2,3)*pow(x3,2)*y1-pow(x0,2)*x2*pow(x3,3)*y1+x0*pow(x2,2)*pow(x3,3)*y1+pow(x0,3)*pow(x1,2)*x3*y2-pow(x0,2)*pow(x1,3)*x3*y2-pow(x0,3)*x1*pow(x3,2)*y2+x0*pow(x1,3)*pow(x3,2)*y2+pow(x0,2)*x1*pow(x3,3)*y2-x0*pow(x1,2)*pow(x3,3)*y2-pow(x0,3)*pow(x1,2)*x2*y3+pow(x0,2)*pow(x1,3)*x2*y3+pow(x0,3)*x1*pow(x2,2)*y3-x0*pow(x1,3)*pow(x2,2)*y3-pow(x0,2)*x1*pow(x2,3)*y3+x0*pow(x1,2)*pow(x2,3)*y3)/((x0-x1)*(x2-x3)*(pow(x0,2)-x0*x2-x0*x3+x2*x3)*(pow(x1,2)-x1*x2-x1*x3+x2*x3)));
            p[1]=-((-pow(x1,3)*pow(x2,2)*y0+pow(x1,2)*pow(x2,3)*y0+pow(x1,3)*pow(x3,2)*y0-pow(x2,3)*pow(x3,2)*y0-pow(x1,2)*pow(x3,3)*y0+pow(x2,2)*pow(x3,3)*y0+pow(x0,3)*pow(x2,2)*y1-pow(x0,2)*pow(x2,3)*y1-pow(x0,3)*pow(x3,2)*y1+pow(x2,3)*pow(x3,2)*y1+pow(x0,2)*pow(x3,3)*y1-pow(x2,2)*pow(x3,3)*y1-pow(x0,3)*pow(x1,2)*y2+pow(x0,2)*pow(x1,3)*y2+pow(x0,3)*pow(x3,2)*y2-pow(x1,3)*pow(x3,2)*y2-pow(x0,2)*pow(x3,3)*y2+pow(x1,2)*pow(x3,3)*y2+pow(x0,3)*pow(x1,2)*y3-pow(x0,2)*pow(x1,3)*y3-pow(x0,3)*pow(x2,2)*y3+pow(x1,3)*pow(x2,2)*y3+pow(x0,2)*pow(x2,3)*y3-pow(x1,2)*pow(x2,3)*y3)/((x0-x1)*(x0-x2)*(x1-x2)*(x0-x3)*(x1-x3)*(x2-x3)));
            p[2]=-((pow(x1,3)*x2*y0-x1*pow(x2,3)*y0-pow(x1,3)*x3*y0+pow(x2,3)*x3*y0+x1*pow(x3,3)*y0-x2*pow(x3,3)*y0-pow(x0,3)*x2*y1+x0*pow(x2,3)*y1+pow(x0,3)*x3*y1-pow(x2,3)*x3*y1-x0*pow(x3,3)*y1+x2*pow(x3,3)*y1+pow(x0,3)*x1*y2-x0*pow(x1,3)*y2-pow(x0,3)*x3*y2+pow(x1,3)*x3*y2+x0*pow(x3,3)*y2-x1*pow(x3,3)*y2-pow(x0,3)*x1*y3+x0*pow(x1,3)*y3+pow(x0,3)*x2*y3-pow(x1,3)*x2*y3-x0*pow(x2,3)*y3+x1*pow(x2,3)*y3)/((x0-x1)*(x0-x2)*(x1-x2)*(x0-x3)*(x1-x3)*(x2-x3)));
            p[3]=-((-pow(x1,2)*x2*y0+x1*pow(x2,2)*y0+pow(x1,2)*x3*y0-pow(x2,2)*x3*y0-x1*pow(x3,2)*y0+x2*pow(x3,2)*y0+pow(x0,2)*x2*y1-x0*pow(x2,2)*y1-pow(x0,2)*x3*y1+pow(x2,2)*x3*y1+x0*pow(x3,2)*y1-x2*pow(x3,2)*y1-pow(x0,2)*x1*y2+x0*pow(x1,2)*y2+pow(x0,2)*x3*y2-pow(x1,2)*x3*y2-x0*pow(x3,2)*y2+x1*pow(x3,2)*y2+pow(x0,2)*x1*y3-x0*pow(x1,2)*y3-pow(x0,2)*x2*y3+pow(x1,2)*x2*y3+x0*pow(x2,2)*y3-x1*pow(x2,2)*y3)/((x0-x1)*(x0-x2)*(x1-x2)*(x0-x3)*(x1-x3)*(x2-x3)));

        }

        sprintf(str,"(Get_Function_Fit_TGraphErrors_%s)",g->GetName());
        f=new TF1(str,"[3]*pow(x,3)+[2]*pow(x,2)+[1]*x+[0]",x_low,x_up);
        f->SetParameters(p);

    }
    else if (n==3) {
        x0=*(x+0);
        x1=*(x+1);
        x2=*(x+2);

        y0=*(y+0);
        y1=*(y+1);
        y2=*(y+2);

        double p[3];

        if (1) {
            p[0]=-((-pow(x1,2)*x2*y0+x1*pow(x2,2)*y0+pow(x0,2)*x2*y1-x0*pow(x2,2)*y1-pow(x0,2)*x1*y2+x0*pow(x1,2)*y2)/((-x0+x1)*(x1-x2)*(-x0+x2)));
            p[1]=-((pow(x1,2)*y0-pow(x2,2)*y0-pow(x0,2)*y1+pow(x2,2)*y1+pow(x0,2)*y2-pow(x1,2)*y2)/((x0-x1)*(x0-x2)*(x1-x2)));
            p[2]=-((-x1*y0+x2*y0+x0*y1-x2*y1-x0*y2+x1*y2)/((x0-x1)*(x0-x2)*(x1-x2)));

        }

        sprintf(str,"(Get_Function_Fit_TGraphErrors_%s)",g->GetName());
        f=new TF1(str,"[2]*pow(x,2)+[1]*x+[0]",x_low,x_up);
        f->SetParameters(p);

    }
    else if (n==2) {
        x0=*(x+0);
        x1=*(x+1);

        y0=*(y+0);
        y1=*(y+1);

        double p[2];

        if (1) {
            p[0]=-((x1*y0-x0*y1)/(x0-x1));
            p[1]=-((-y0+y1)/(x0-x1));

        }

        sprintf(str,"(Get_Function_Fit_TGraphErrors_%s)",g->GetName());
        f=new TF1(str,"[1]*x+[0]",x_low,x_up);
        f->SetParameters(p);

    }



    return f;
}
//合并两个TGraphErrors
TGraphErrors*TGraphErrors_merging(TGraphErrors*g1,TGraphErrors*g2) {
    char str[1000];

    int n1=g1->GetN();
    int n2=g2->GetN();

    double*x1=g1->GetX();
    double*x2=g2->GetX();
    double*y1=g1->GetY();
    double*y2=g2->GetY();

    double*ex1=g1->GetEX();
    double*ex2=g2->GetEX();
    double*ey1=g1->GetEY();
    double*ey2=g2->GetEY();

    double x[1000],y[1000],ex[1000],ey[1000];

    int j=0;
    for (int i=0;i<n1;i++) {
        x[j]=x1[i];
        y[j]=y1[i];
        ex[j]=ex1[i];
        ey[j]=ey1[i];
        j++;
    }
    for (int i=0;i<n2;i++) {
        x[j]=x2[i];
        y[j]=y2[i];
        ex[j]=ex2[i];
        ey[j]=ey2[i];
        j++;
    }

    TGraphErrors*g=new TGraphErrors(j,x,y,ex,ey);
    sprintf(str,"(TGraphErrors_merging(%s,%s))",g1->GetName(),g2->GetName());
    g->SetName(str);

    return g;




    
}
//设置画图时候的纵轴最大最小值
void Set1DYMaxMin_TH1D(TH1D*h,double*Pointer_Y_Max,double*Pointer_Y_Min,double x_low,double x_up) {
    double dx=h->GetXaxis()->GetBinWidth(1);
    double x_min=h->GetXaxis()->GetXmin();
    for (int i=(int((x_low-x_min)/dx)+1);i<=(int((x_up-x_min)/dx)+1);i++) {
        double y=h->GetBinContent(i);
        if (y>*Pointer_Y_Max) *Pointer_Y_Max=y;
        if (y<*Pointer_Y_Min) *Pointer_Y_Min=y;
    }
}

//设置画图时候的纵轴最大最小值
void Set1DYMaxMin_TF1(TF1*f,double*Pointer_Y_Max,double*Pointer_Y_Min,double x_low,double x_up) {
    double x[100],y[100];
    for (int i=0;i<100;i++) {
        x[i]=(x_up-x_low)/100.0*i;
        y[i]=f->Eval(x[i]);
    }


    for (int i=0;i<100;i++) {
        if (y[i]>*Pointer_Y_Max) *Pointer_Y_Max=y[i];
        if (y[i]<*Pointer_Y_Min) *Pointer_Y_Min=y[i];
    }
}
//设置画图时候的纵轴最大最小值
void Set1DYMaxMin_TGraphErrors(TGraphErrors*g,double*Pointer_Y_Max,double*Pointer_Y_Min) {
    int n_points;
    n_points=g->GetN();
    double*x=g->GetX();
    double*y=g->GetY();


    for (int i=0;i<n_points;i++) {
        if (y[i]>*Pointer_Y_Max) *Pointer_Y_Max=y[i];
        if (y[i]<*Pointer_Y_Min) *Pointer_Y_Min=y[i];
    }
}
//复制th1d
TH1D*clone_th1d(TH1D*h) {
    char str[1000];

    int n_bins;
    n_bins=h->GetXaxis()->GetNbins();

    double x[5001];
    double y[5000],ey[5000];
    for (int i=0;i<n_bins;i++) {
        x[i]=h->GetXaxis()->GetBinLowEdge(i+1);
        y[i]=h->GetBinContent(i+1);
        ey[i]=h->GetBinError(i+1);
        
    }
    x[n_bins]=h->GetXaxis()->GetBinUpEdge(n_bins);

    sprintf(str,"(%s_clone_th1d)",h->GetName());
    TH1D*h_new=new TH1D(str,";;",n_bins,x);
    for (int i=0;i<n_bins;i++) {
        h_new->SetBinContent(i+1,y[i]);
        h_new->SetBinError(i+1,ey[i]);
    }

    return h_new;
}
//复制TGraphErrors
TGraphErrors*clone_tgrapherrors(TGraphErrors*g){
    int n_points=g->GetN();
    double*x=g->GetX();
    double*y=g->GetY();
    double*ex=g->GetEX();
    double*ey=g->GetEY();

    double x_new[999],y_new[999],ex_new[999],ey_new[999];
    int n_points_new=n_points;
    for (int i=0;i<n_points_new;i++) {
        x_new[i]=x[i];
        y_new[i]=y[i];
        ex_new[i]=ex[i];
        ey_new[i]=ey[i];
    }

    char str[999];
    sprintf(str,"%sclone_tgrapherrors",g->GetName());

    TGraphErrors*g_new=new TGraphErrors(n_points_new,x_new,y_new,ex_new,ey_new);
    g_new->SetName(str);

    return g_new;


}

//计算TF1的函数值,带误差
// rootcern写一个函数.f有n_parameters个参数.这些参数放在parameters数组的0,1,....,n_parameters-1
// 这些参数的误差矩阵存在error_matrix_parameters的0,1,2,......,n_parameters*n_parameters-1
// 现在通过这个函数计算f在自变量等于x处的值(要带误差)
// 函数值和误差分别写入value_and_error[0],value_and_error[1]
void get_value_and_error_TF1(double* value_and_error, TF1* f, int n_parameters, double* parameters, double* error_matrix_parameters, double x) {
    // 设置函数的参数
    f->SetParameters(parameters);
    
    // 计算函数在x处的值
    double value = f->Eval(x);
    value_and_error[0] = value;
    
    // 如果不需要计算误差或者没有误差矩阵，直接返回
    if (error_matrix_parameters == nullptr || n_parameters <= 0) {
        value_and_error[1] = 0.0;
        return;
    }
    
    // 计算函数对各参数的偏导数（梯度）
    double* gradients = new double[n_parameters];
    
    // 使用数值微分计算偏导数
    double step = 1e-8;  // 步长
    double* temp_parameters = new double[n_parameters];
    
    // 保存当前参数值
    for (int i = 0; i < n_parameters; i++) {
        temp_parameters[i] = parameters[i];
    }
    
    // 计算每个参数的偏导数
    for (int i = 0; i < n_parameters; i++) {
        // 正向扰动
        temp_parameters[i] = parameters[i] + step;
        f->SetParameters(temp_parameters);
        double value_plus = f->Eval(x);
        
        // 负向扰动
        temp_parameters[i] = parameters[i] - step;
        f->SetParameters(temp_parameters);
        double value_minus = f->Eval(x);
        
        // 中心差分计算偏导数
        gradients[i] = (value_plus - value_minus) / (2.0 * step);
        
        // 恢复参数值
        temp_parameters[i] = parameters[i];
    }
    
    // 恢复原始参数
    f->SetParameters(parameters);
    
    // 使用误差传播公式计算最终误差
    // error^2 = sum_{i,j} (df/dp_i) * (df/dp_j) * cov[i][j]
    double variance = 0.0;
    for (int i = 0; i < n_parameters; i++) {
        for (int j = 0; j < n_parameters; j++) {
            int index = i * n_parameters + j;
            variance += gradients[i] * gradients[j] * error_matrix_parameters[index];
        }
    }
    
    value_and_error[1] = TMath::Sqrt(variance);
    
    // 清理内存
    delete[] gradients;
    delete[] temp_parameters;
}

// 以下是实现拉格朗日插值多项式的函数，根据给定的 TGraphErrors 对象和多项式阶数 n，返回一个 TF1 函数对象。函数会从图中均匀选取 n+1 个点（按 x 值从小到大排序），构造通过这些点的 n 次拉格朗日插值多项式，并设置函数范围为整个图的 x 轴最小到最大值。
#include <vector>
#include <cmath>
#include <string>
#include "TGraphErrors.h"
#include "TF1.h"
TF1* get_polynomial_lagrange_interpolation(TGraphErrors* g, int n,char*name_TF1=(char*)"polynomial_lagrange_interpolation") {
    int n_points = g->GetN(); // 获取图中的点数
    if (n_points < n + 1) {
        // 如果点数不足以进行插值，返回空指针
        return nullptr;
    }

    // 选取均匀分布的 (n+1) 个点
    std::vector<double> selected_x(n + 1);
    std::vector<double> selected_y(n + 1);
    for (int k = 0; k <= n; k++) {
        // 计算选取点的索引：均匀分布在 [0, n_points-1] 区间
        int index = k * (n_points - 1) / n;
        selected_x[k] = g->GetX()[index];
        selected_y[k] = g->GetY()[index];
    }

    // 初始化多项式系数（全部为0）
    std::vector<double> coefficients(n + 1, 0.0);

    // 拉格朗日插值：计算多项式系数
    for (int i = 0; i <= n; i++) {
        // 计算拉格朗日基函数 l_i(x) 的系数
        std::vector<double> poly(n + 1, 0.0);
        poly[0] = 1.0; // 初始化为常数项1

        double denominator = 1.0; // 分母初始值

        // 构造分子多项式: prod_{j≠i} (x - x_j)
        for (int j = 0; j <= n; j++) {
            if (j == i) continue;

            // 乘以 (x - x_j): poly * (x - selected_x[j])
            std::vector<double> temp_poly(n + 1, 0.0);
            // 乘以 x（系数左移）
            for (int k = 0; k < n; k++) {
                temp_poly[k + 1] += poly[k];
            }
            // 减去 x_j * poly
            for (int k = 0; k <= n; k++) {
                temp_poly[k] -= poly[k] * selected_x[j];
            }
            poly = temp_poly;

            // 更新分母
            denominator *= (selected_x[i] - selected_x[j]);
        }

        // 将基函数乘以 y_i / denominator 并累加到总系数
        double factor = selected_y[i] / denominator;
        for (int k = 0; k <= n; k++) {
            coefficients[k] += factor * poly[k];
        }
    }

    // 构造 TF1 的表达式字符串
    std::string formula;
    for (int i = 0; i <= n; i++) {
        if (i == 0) {
            formula += Form("[%d]", i);
        } else if (i == 1) {
            formula += Form(" + [%d]*x", i);
        } else {
            formula += Form(" + [%d]*pow(x, %d)", i, i);
        }
    }

    // 获取整个图的 x 范围
    double x_min = g->GetX()[0];
    double x_max = g->GetX()[n_points - 1];

    // 创建 TF1 函数
    TF1* f = new TF1(name_TF1, formula.c_str(), x_min, x_max);

    // 设置多项式系数
    for (int i = 0; i <= n; i++) {
        f->SetParameter(i, coefficients[i]);
    }

    return f;
}
//纵轴在对数坐标中,用拉格朗日多项式拟合.
TF1* get_log_polynomial_lagrange_interpolation(TGraphErrors* g, int n,char*name_TF1=(char*)"polynomial_lagrange_interpolation") {

    char str[999];

    int n_points = g->GetN(); // 获取图中的点数
    double*x=g->GetX();
    double*y=g->GetY();
    double*ex=g->GetEX();
    double*ey=g->GetEY();

    double logy[999];
    double elogy[999];

    for (int i=0;i<n_points;i++){
        logy[i]=log(y[i]);
        elogy[i]=ey[i]/y[i];
    }

    TGraphErrors*g_log=new TGraphErrors(n_points,x,logy,ex,elogy);
    sprintf(str,"g_log_get_log_polynomial_lagrange_interpolation_%s_%d",g->GetName(),n);
    g_log->SetName(str);


    if (n_points < n + 1) {
        // 如果点数不足以进行插值，返回空指针
        return nullptr;
    }

    // 选取均匀分布的 (n+1) 个点
    std::vector<double> selected_x(n + 1);
    std::vector<double> selected_y(n + 1);
    for (int k = 0; k <= n; k++) {
        // 计算选取点的索引：均匀分布在 [0, n_points-1] 区间
        int index = k * (n_points - 1) / n;
        selected_x[k] = g_log->GetX()[index];
        selected_y[k] = g_log->GetY()[index];
    }

    // 初始化多项式系数（全部为0）
    std::vector<double> coefficients(n + 1, 0.0);

    // 拉格朗日插值：计算多项式系数
    for (int i = 0; i <= n; i++) {
        // 计算拉格朗日基函数 l_i(x) 的系数
        std::vector<double> poly(n + 1, 0.0);
        poly[0] = 1.0; // 初始化为常数项1

        double denominator = 1.0; // 分母初始值

        // 构造分子多项式: prod_{j≠i} (x - x_j)
        for (int j = 0; j <= n; j++) {
            if (j == i) continue;

            // 乘以 (x - x_j): poly * (x - selected_x[j])
            std::vector<double> temp_poly(n + 1, 0.0);
            // 乘以 x（系数左移）
            for (int k = 0; k < n; k++) {
                temp_poly[k + 1] += poly[k];
            }
            // 减去 x_j * poly
            for (int k = 0; k <= n; k++) {
                temp_poly[k] -= poly[k] * selected_x[j];
            }
            poly = temp_poly;

            // 更新分母
            denominator *= (selected_x[i] - selected_x[j]);
        }

        // 将基函数乘以 y_i / denominator 并累加到总系数
        double factor = selected_y[i] / denominator;
        for (int k = 0; k <= n; k++) {
            coefficients[k] += factor * poly[k];
        }
    }

    // 构造 TF1 的表达式字符串
    std::string formula;
    for (int i = 0; i <= n; i++) {
        if (i == 0) {
            formula += Form("[%d]", i);
        } else if (i == 1) {
            formula += Form(" + [%d]*x", i);
        } else {
            formula += Form(" + [%d]*pow(x, %d)", i, i);
        }
    }

    // 获取整个图的 x 范围
    double x_min = g->GetX()[0];
    double x_max = g->GetX()[n_points - 1];

    sprintf(str,"exp(%s)",formula.c_str());

    // 创建 TF1 函数
    TF1* f = new TF1(name_TF1, str, x_min, x_max);

    // 设置多项式系数
    for (int i = 0; i <= n; i++) {
        f->SetParameter(i, coefficients[i]);
    }

    return f;
}



// //用拉格朗日插值,再拟合 把一个直方图变平滑.同时给出拟合参数和误差矩阵,chi^2/NDF. 
// //可选是否采用指数上的多项式插值(log_or_not!=0),默认不采用.
// // 可选设置范围,默认上边界比下边界还小就会自动不另设范围,默认直方图的范围.
// TH1D*make_th1d_smooth_by_lagrange(TH1D*h1d_input,int n,double*parameters,double*error_matrix,double*chi_square,int*NDF,int log_or_not=0,double range_low=1,double range_up=-1) {
//     char str[999];

//     TGraphErrors*g_input=TH1D_to_TGraphErrors(h1d_input);
//     sprintf(str,"g_input_make_th1d_smooth_by_lagrange%s_%d",h1d_input->GetName(),n);
//     g_input->SetName(str);


//     sprintf(str,"f_make_th1d_smooth_by_lagrange%s_%d",h1d_input->GetName(),n);
//     TF1*f;
//     if (log_or_not!=0) f=get_log_polynomial_lagrange_interpolation(g_input,n,str);
//     else f=get_polynomial_lagrange_interpolation(g_input,n,str);

//     if (range_low<range_up) f->SetRange(range_low,range_up);

//     //专门用来拟合的,不写入.root.又写入又拟合多次使用会报错
//     TH1D*h1d_temp=clone_th1d(h1d_input);
//     sprintf(str,"h1d_temp_make_th1d_smooth_by_lagrange%s_%d",h1d_input->GetName(),n);
//     h1d_temp->SetName(str);

//     TFitResultPtr fit_result;
//     int times_fit=0;
//     for (;;times_fit++) {
//         fit_result=h1d_temp->Fit(f->GetName(),"rsin");
//         int fit_status;
//         fit_status=int(fit_result);
//         printf("status=%d\n",fit_status);

//         if (fit_status==0) break;
//         else {
//             for (int i=0;i<n+1;i++) f->SetParameter(i,f->GetParameter(i)*( (rand()%100/100.0)*0.2+0.9));
//         }
        
//     }
    
//     f->GetParameters(parameters);

//     for (int i=0;i<(n+1)*(n+1);i++) error_matrix[i]=(fit_result->GetCovarianceMatrix().GetMatrixArray())[i];

//     chi_square[0]=f->GetChisquare();
//     NDF[0]=f->GetNDF();

//     printf("error_matrix=\n");
//     for (int i=0;i<n+1;i++) {
//         for (int j=0;j<n+1;j++) {
//             printf("%.3le\t",error_matrix[(n+1)*i+j]);
//         }
//         printf("\n");
//     }


//     TH1D*h1d_output=clone_th1d(h1d_input);
//     sprintf(str,"h1d_output_make_th1d_smooth_by_lagrange%s_%d",h1d_input->GetName(),n);
//     h1d_output->SetName(str);

//     for (int i=1;i<=h1d_output->GetNbinsX();i++) {
//         double x_low=h1d_output->GetXaxis()->GetBinLowEdge(i);
//         double x_up=h1d_output->GetXaxis()->GetBinUpEdge(i);

//         double y=f->Integral(x_low,x_up)/(x_up-x_low);
//         double ey=f->IntegralError(x_low,x_up,parameters,error_matrix)/(x_up-x_low);

//         h1d_output->SetBinContent(i,y);
//         h1d_output->SetBinError(i,ey);


//     }

//     return h1d_output;

// }


// 用于将当前时间精确到毫秒并格式化为指定的字符串形式：
// 输出示例：
// 对于2025-08-08 18:44:45.114，输出字符串为："20250808184445114"
#include <stdio.h>
#include <time.h>
#include <sys/time.h>
void get_standard_time_str(char *str_time) {
    struct timeval tv;
    gettimeofday(&tv, NULL);  // 获取当前（精确到微秒）
    
    struct tm *timeinfo;
    timeinfo = localtime(&tv.tv_sec);  // 转换为本地
    
    // 年(4位) + 月(2位) + 日(2位) + 时(2位) + 分(2位) + 秒(2位) + 毫秒(3位) = 17字符
    sprintf(str_time, 
            "%04d%02d%02d%02d%02d%02d%03d",
            timeinfo->tm_year + 1900,  // 年份从1900开始
            timeinfo->tm_mon + 1,      // 月份范围0-11，需+1
            timeinfo->tm_mday,         // 日
            timeinfo->tm_hour,         // 时
            timeinfo->tm_min,          // 分
            timeinfo->tm_sec,          // 秒
            (int)(tv.tv_usec / 1000)   // 微秒转毫秒
    );
}







//打印矩阵数组
void print_matrix(double *matrix,int m,int n){


    printf("\n");
    for (int i=0;i<m;i++){
        for (int j=0;j<n;j++){
            printf("%le\t",matrix[i*n+j]);
        }
        printf("\n");
    }
    printf("\n");
    
}

// 要打印几位小数?通过误差error来判断
// 如果error绝对值不小于1, 返回0;
// 如果error绝对值小于1,举例: 0.023 2, 0.005 3, 0.16876 1 以此类推
int decimal_need_print(double error) {
    double abs_error = fabs(error);
    
    // 如果误差绝对值不小于1，返回0
    if (abs_error >= 1.0) {
        return 0;
    }
    
    // 如果误差为0，返回2位小数（默认情况）
    if (abs_error == 0.0) {
        return 2;
    }
    
    // 对于小于1的误差，找到第一个非零数字的位置
    int decimal_places = 1;
    double temp = abs_error;
    
    // 逐步检查每一位小数
    while (decimal_places <= 15) { // 限制最大小数位数避免无限循环
        temp *= 10; // 移动小数点
        int digit = (int)temp; // 获取当前位的数字
        
        if (digit != 0) {
            return decimal_places;
        }
        
        temp -= digit; // 减去整数部分，保留小数部分
        decimal_places++;
    }
    
    return 2; // 默认返回2位
}

//输出打印TGraphErrors
void print_tgrapherrors(TGraphErrors*g){
    int n_points=g->GetN();
    double *x=g->GetX();
    double *y=g->GetY();
    double *ex=g->GetEX();
    double *ey=g->GetEY();

    printf("~~~~~~~~~~~~~~~~~~print_tgrapherrors:~~~~~~~~~~~~~~~~~~\n");
    printf("%s\n",g->GetName());
    printf("%10s\t%10s\t%10s\t%10s\n","x","y","ex","ey");
    for (int i=0;i<n_points;i++) {
        printf("%10le\t%10le\t%10le\t%10le\n",x[i],y[i],ex[i],ey[i]);
    }
    
}


void Remove_Number_sign_str(char* str) {
    // 如果字符串为空或空指针，直接返回
    if (str == NULL || *str == '\0') {
        return;
    }
    
    // 双指针法：i指向读取位置，j指向写入位置
    int j = 0;
    
    for (int i = 0; str[i] != '\0'; i++) {
        // 如果当前字符不是 '#'，则复制到j位置
        if (str[i] != '#') {
            str[j] = str[i];
            j++;
        }
        // 如果是 '#'，则跳过不复制
    }
    
    // 在新字符串末尾添加终止符
    str[j] = '\0';
}


// ===========================================================
const double titlesize_T=0.12;
const double titlesize_X=0.05;
const double titlesize_Y=0.05;

const double mass_particles[5] = { //Gev
    0,
    0.13957, // pion 
    0.49368, // kaon
    0.93827,  // proton
	1.876123845 //d
};



