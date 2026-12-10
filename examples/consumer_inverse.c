#include <vmar_dindifmbody/inverse.h>
#include <math.h>
#include <stdio.h>
int main(void){
 vmar_cin_body b[2]={{1,SIZE_MAX,VMAR_CIN_FIXED},{2,0,VMAR_CIN_REVOLUTE}};
 vmar_geo_se3 h[2]={{.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=1},{.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=2}};
 double axes[6]={0,0,0,0,0,1};vmar_dmb_properties p={.frame=2,.present=1,.mass=2,.center={.8,0,0},.central={.15,0,0,0,.15,0,0,0,.2}};
 vmar_dmb_model m;vmar_dmb_detail d;vmar_dmb_inverse_result r;vmar_dmb_inverse_detail di;
 double q[]={0},v[]={0},a[]={2},g[]={0,-9.81,0};
 if(vmar_dmb_abi()!=VMAR_DMB_ABI||vmar_dmb_build(b,2,axes,6,h,2,&p,1,&m,&d))return 1;
 if(vmar_dmb_inverse(&m,q,1,v,1,a,1,g,3,NULL,0,&r,&di))return 2;
 double ref=1.48*2+2*.8*9.81;
 if(fabs(r.tau[0]-ref)>1e-12)return 3;
 printf("RNEA consumer PASS tau=%.12g reference=%.12g root_Fy=%.12g\n",r.tau[0],ref,r.wrench[4]);return 0;
}
