#include <vmar_dindifmbody/trajectory.h>
#include <math.h>
#include <stdio.h>
int main(void){
 vmar_cin_body b[2]={{1,SIZE_MAX,VMAR_CIN_FIXED},{2,0,VMAR_CIN_PRISMATIC}};
 vmar_geo_se3 h[2]={{.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=1},{.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=2}};
 double axes[6]={0,0,0,1,0,0};vmar_dmb_properties p={.frame=2,.present=1,.mass=2};
 double q=0,v=0,tau=4,g[3]={0},out[11*21];vmar_dmb_model m;vmar_dmb_detail d;vmar_dmb_trajectory_detail dt;
 if(vmar_dmb_abi()!=VMAR_DMB_ABI||vmar_dmb_build(b,2,axes,6,h,2,&p,1,&m,&d))return 1;
 if(vmar_dmb_trajectory(&m,&q,1,&v,1,&tau,1,g,3,NULL,0,0,.1,10,VMAR_DMB_FORWARD_ABA,VMAR_DMB_RK4,out,11*21,&dt))return 2;
 double *last=out+10*21;
 if(fabs(last[1]-1)>1e-12||fabs(last[2]-2)>1e-12||fabs(last[17]-4)>1e-12||fabs(last[19])>1e-12)return 3;
 printf("DIF consumer PASS q=%.12g v=%.12g W=%.12g balance=%.17g\n",last[1],last[2],last[17],last[19]);return 0;
}
