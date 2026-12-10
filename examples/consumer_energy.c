#include <vmar_dindifmbody/energy.h>
#include <math.h>
#include <stdio.h>
int main(void){
 vmar_cin_body b[2]={{1,SIZE_MAX,VMAR_CIN_FIXED},{2,0,VMAR_CIN_REVOLUTE}};
 vmar_geo_se3 h[2]={{.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=1},{.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=2}};
 double axes[6]={0,0,0,0,0,1};vmar_dmb_properties p={.frame=2,.present=1,.mass=2,.center={.8,0,0},.central={.15,0,0,0,.15,0,0,0,.2}};
 double q[]={0},v[]={2},a[]={2},tau[]={15.656},g[]={0,-9.81,0},ext[12]={0};ext[8]=3;
 vmar_dmb_model m;vmar_dmb_detail d;vmar_dmb_inverse_detail di;vmar_dmb_energy_result r;
 if(vmar_dmb_abi()!=VMAR_DMB_ABI||vmar_dmb_build(b,2,axes,6,h,2,&p,1,&m,&d))return 1;
 if(vmar_dmb_energy(&m,q,1,v,1,a,1,tau,1,g,3,ext,12,&r,&di))return 2;
 if(fabs(r.kinetic-2.96)>1e-12||fabs(r.dtotal-37.312)>1e-12||r.balance_scaled>2e-10||r.kinetic_scaled>2e-10)return 3;
 printf("ENE consumer PASS T=%.12g dE=%.12g P=%.12g balance=%.17g\n",r.kinetic,r.dtotal,r.joint_power+r.external_power,r.balance);return 0;
}
