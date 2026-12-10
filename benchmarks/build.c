#include <vmar_dindifmbody/physical.h>
#include <time.h>
#include <stdio.h>
static vmar_cin_body b[256];static vmar_geo_se3 h[256];static double ax[768];static vmar_dmb_properties p[256];static vmar_dmb_model m;
int main(void){puts("bodies,repetitions,cpu_seconds,model_bytes");for(size_t n=1;n<=256;n*=4){for(size_t i=0;i<n;i++){b[i]=(vmar_cin_body){(uint32_t)(i+1),i?i-1:SIZE_MAX,i?VMAR_CIN_REVOLUTE:VMAR_CIN_FIXED};h[i]=(vmar_geo_se3){.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=(uint32_t)(i?i:1),.from_frame=(uint32_t)(i+1)};ax[3*i+2]=i?1.:0.;p[i]=(vmar_dmb_properties){.frame=(uint32_t)(i+1),.present=1,.mass=2,.central={1,0,0,0,1,0,0,0,1}};}clock_t a=clock();for(int r=0;r<30;r++){vmar_dmb_detail d;if(vmar_dmb_build(b,n,ax,3*n,h,n,p,n,&m,&d))return 1;}printf("%zu,30,%.9g,%zu\n",n,(double)(clock()-a)/CLOCKS_PER_SEC,sizeof m);}return 0;}
