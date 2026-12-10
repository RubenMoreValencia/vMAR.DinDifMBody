#include <vmar_dindifmbody/forward.h>
#include <math.h>
#include <stdio.h>
int main(void){
 vmar_cin_body b[2]={{1,SIZE_MAX,VMAR_CIN_FIXED},{2,0,VMAR_CIN_REVOLUTE}};
 vmar_geo_se3 h[2]={{.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=1},{.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=2}};
 double axes[6]={0,0,0,0,0,1};vmar_dmb_properties p={.frame=2,.present=1,.mass=2,.center={.8,0,0},.central={.15,0,0,0,.15,0,0,0,.2}};
 double q[]={0},v[]={0},tau[]={15.656},g[]={0,-9.81,0},ext[12]={0};ext[8]=3;
 vmar_dmb_model m;vmar_dmb_detail d;vmar_dmb_inverse_detail di;vmar_dmb_forward_result c,r;
 if(vmar_dmb_abi()!=VMAR_DMB_ABI||vmar_dmb_build(b,2,axes,6,h,2,&p,1,&m,&d))return 1;
 if(vmar_dmb_forward(&m,q,1,v,1,tau,1,g,3,ext,12,VMAR_DMB_FORWARD_CRBA,&c,&di)||vmar_dmb_forward(&m,q,1,v,1,tau,1,g,3,ext,12,VMAR_DMB_FORWARD_ABA,&r,&di))return 2;
 if(c.solution||r.solution||fabs(c.a[0]-2)>1e-12||fabs(r.a[0]-2)>1e-12)return 3;
 printf("FWD consumer PASS a_crba=%.12g a_aba=%.12g reference=2 residual=%.17g\n",c.a[0],r.a[0],fmax(c.residual,r.residual));return 0;
}
