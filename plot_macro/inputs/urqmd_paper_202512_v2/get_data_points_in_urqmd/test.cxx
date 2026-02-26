// In the code that calls these functions, the header file should be referenced:
#include "get_data_points_in_urqmd.h"


void test(){
    double yield_and_error[2];
    double npart_and_error[2];


    // Example: Print ⟨𝑁_𝑝𝑎𝑟𝑡 ⟩   in Au+Au@200GeV, 20-40%. 
    get_npart(npart_and_error,79,79,(char*)"200",0.2,0.4);
    printf("npart_and_error=%lf +- %lf\n",npart_and_error[0],npart_and_error[1]);
    // 176.329971 +- 0.009163

    // Example: Print ⟨𝑁_𝑝𝑎𝑟𝑡 ⟩   in Zr+Zr@62.4GeV, 0-5%. 
    get_npart(npart_and_error,40,40,(char*)"62.4",0,0.05);
    printf("npart_and_error=%lf +- %lf\n",npart_and_error[0],npart_and_error[1]);
    // 173.876606 +- 0.006692

    // Example: Print Δ𝑁/(Δ𝑦Δ𝑝_𝑇 ) of 𝜋^+ in O+O@200GeV, 40-60%. 〖𝑦∈(−1,1)," " 𝑝〗_𝑇∈(0.5,0.6)𝐺𝑒𝑉.
	get_yield(yield_and_error,8,8,(char*)"200",(char*)"#pi^{+}",0.4,0.6,-1,1,0.5,0.6);
    printf("yield_and_error=%lf +- %lf\n",yield_and_error[0],yield_and_error[1]);
    // 4.074006 +- 0.000521

    // Example: Print Δ𝑁/Δ𝑦 of (Λ^0 ) ̅ in Zr+Zr@27GeV, 10-15%. |𝑦|<0.5. 
    get_yield(yield_and_error,40,40,(char*)"27",(char*)"#bar{#Lambda^{0}}",0.1,0.15,-0.5,0.5,0,7);
    printf("yield_and_error=%lf +- %lf\n",yield_and_error[0]*(7-0),yield_and_error[1]*(7-0));
    // 0.363404 +- 0.000815

    // Example: Print net-baryonΔ𝐵/Δ𝑦 in Ru+Ru@19.6GeV, 25-30%. |𝑦|<0.8. 
    get_yield(yield_and_error,44,44,(char*)"19.6",(char*)"baryon",0.25,0.3,-0.8,0.8,0,7);
    printf("yield_and_error=%lf +- %lf\n",yield_and_error[0]*(7-0),yield_and_error[1]*(7-0));
    // 10.888610 +- 0.004460

    // Example: Print net-charge Δ𝑄/Δ𝑦 in n+n@62.4GeV, |𝑦|<1. 
    get_yield(yield_and_error,0,0,(char*)"62.4",(char*)"charge",0,1,-1,1,0,7);
    printf("yield_and_error=%lf +- %lf\n",yield_and_error[0]*(7-0),yield_and_error[1]*(7-0));
    // -0.023824 +- 0.000294

}


