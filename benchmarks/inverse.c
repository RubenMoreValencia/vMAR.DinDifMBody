#include <vmar_dindifmbody/inverse.h>
#include <stdio.h>
#include <time.h>
static vmar_dmb_model model;
static vmar_dmb_inverse_result result;
static vmar_cin_body b[256];static vmar_geo_se3 h[256];static double axes[768];static vmar_dmb_properties props[256];
static double q[255],v[255],a[255];
int main(void){const size_t sizes[]={1,4,16,64,256};const unsigned reps=30;double g[3]={0,-9.81,0};
 puts("bodies,coordinates,repetitions,cpu_seconds,result_bytes");
 for(size_t s=0;s<sizeof sizes/sizeof sizes[0];s++){
  size_t n=sizes[s];
  for(size_t i=0;i<n;i++){
   b[i]=(vmar_cin_body){(uint32_t)(i+1),i?i-1:SIZE_MAX,i?VMAR_CIN_REVOLUTE:VMAR_CIN_FIXED};
   h[i]=(vmar_geo_se3){.rotation={{1,0,0,0,1,0,0,0,1}},.translation={i?.1:0.,0,0},.to_frame=(uint32_t)(i?i:1),.from_frame=(uint32_t)(i+1)};
   axes[3*i+2]=i?1.:0.;props[i]=(vmar_dmb_properties){.frame=(uint32_t)(i+1),.present=i?1:0,.mass=i?1.:0.,.center={i?.05:0.,0,0},.central={i?.01:0.,0,0,0,i?.01:0.,0,0,0,i?.01:0.}};
   if(i){q[i-1]=.01;v[i-1]=.02;a[i-1]=.03;}
  }
  vmar_dmb_detail d;vmar_dmb_inverse_detail di;
  if(vmar_dmb_build(b,n,axes,3*n,h,n,props,n,&model,&d))return 1;
  clock_t start=clock();
  for(unsigned i=0;i<reps;i++)if(vmar_dmb_inverse(&model,q,n-1,v,n-1,a,n-1,g,3,NULL,0,&result,&di))return 2;
  clock_t end=clock();if(start==(clock_t)-1||end==(clock_t)-1)return 3;
  printf("%zu,%zu,%u,%.9f,%zu\n",n,n-1,reps,(double)(end-start)/CLOCKS_PER_SEC,sizeof result);
 }
 return 0;
}
