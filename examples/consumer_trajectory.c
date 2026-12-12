#include <vmar_dindifmbody/trajectory.h>
#include <math.h>
#include <stdio.h>
static size_t provider_calls;
static int effort_provider(double t,const double *q,size_t nq,const double *v,size_t nv,double *tau,size_t tc,double *ext,size_t ec,void *context){
 (void)t;(void)context;if(nq!=1||nv!=1||tc!=1||ec!=12)return 91;
 provider_calls++;tau[0]=4.+q[0]+2.*v[0];for(size_t i=0;i<ec;i++)ext[i]=0.;return 0;
}
int main(void){
 vmar_cin_body b[2]={{1,SIZE_MAX,VMAR_CIN_FIXED},{2,0,VMAR_CIN_PRISMATIC}};
 vmar_geo_se3 h[2]={{.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=1},{.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=1,.from_frame=2}};
 double axes[6]={0,0,0,1,0,0};vmar_dmb_properties p={.frame=2,.present=1,.mass=2};
 double q=0,v=0,tau=4,g[3]={0},out[11*21];vmar_dmb_model m;vmar_dmb_detail d;vmar_dmb_trajectory_detail dt;
 if(vmar_dmb_abi()!=VMAR_DMB_ABI||vmar_dmb_build(b,2,axes,6,h,2,&p,1,&m,&d))return 1;
 if(vmar_dmb_trajectory(&m,&q,1,&v,1,&tau,1,g,3,NULL,0,0,.1,10,VMAR_DMB_FORWARD_ABA,VMAR_DMB_RK4,out,11*21,&dt))return 2;
 double *last=out+10*21;
 if(fabs(last[1]-1)>1e-12||fabs(last[2]-2)>1e-12||fabs(last[17]-4)>1e-12||fabs(last[19])>1e-12)return 3;
 vmar_dmb_provider_detail pd;double feedback[42];provider_calls=0;
 if(vmar_dmb_trajectory_provider(&m,&q,1,&v,1,g,3,0,.1,1,VMAR_DMB_FORWARD_ABA,VMAR_DMB_RK4,effort_provider,NULL,feedback,42,&pd))return 4;
 if(provider_calls!=6||pd.provider_calls!=6||fabs(feedback[23]-.2105166666666667)>1e-8)return 5;
 printf("DIF consumer PASS q=%.12g v=%.12g W=%.12g balance=%.17g; DMB-H01 PASS calls=%zu\n",last[1],last[2],last[17],last[19],pd.provider_calls);return 0;
}
