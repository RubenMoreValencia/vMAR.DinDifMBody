#include <vmar_dindifmbody/operators.h>
#include <math.h>
#include <stdio.h>
static vmar_dmb_model m;
static vmar_dmb_operators_result c,r;
int main(void){
 vmar_cin_body b[2]={{1,SIZE_MAX,VMAR_CIN_FIXED},{2,0,VMAR_CIN_REVOLUTE}};
 vmar_geo_se3 h[2]={{.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=1},{.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=2}};
 double axes[6]={0,0,0,0,0,1};vmar_dmb_properties p={.frame=2,.present=1,.mass=2,.center={.8,0,0},.central={.15,0,0,0,.15,0,0,0,.2}};
 double q[1]={0},v[1]={0},g[3]={0,-9.81,0},ext[12]={0};ext[8]=3;vmar_dmb_detail d;vmar_dmb_inverse_detail di;
 if(vmar_dmb_abi()!=VMAR_DMB_ABI||vmar_dmb_build(b,2,axes,6,h,2,&p,1,&m,&d))return 1;
 if(vmar_dmb_operators(&m,q,1,v,1,g,3,ext,12,VMAR_DMB_CRBA,&c,&di)||vmar_dmb_operators(&m,q,1,v,1,g,3,ext,12,VMAR_DMB_RNEA_COLUMNS,&r,&di))return 2;
 double tau=c.mass[0]*2+c.h[0]-c.external[0];if(fabs(c.mass[0]-1.48)>1e-12||fabs(c.mass[0]-r.mass[0])>1e-12||fabs(tau-15.656)>1e-12)return 3;
 printf("MASS consumer PASS M=%.12g G=%.12g external=%.12g reconstructed_tau=%.12g\n",c.mass[0],c.G[0],c.external[0],tau);return 0;
}
