#include <vmar_dindifmbody/forward.h>
#include <stdio.h>
#include <math.h>
#include <time.h>
static vmar_dmb_model model;
static vmar_cin_body b[256];static vmar_geo_se3 h[256];static double axes[768];static vmar_dmb_properties props[256];
static double q[255],v[255],a[255];
int main(void){const size_t sizes[]={1,4,16,64,256};double g[3]={0,0,0};
 puts("bodies,coordinates,method,repetitions,cpu_seconds,result_bytes,max_scaled_acceleration,max_rnea_residual,min_scaled_pivot");
 for(size_t s=0;s<sizeof sizes/sizeof sizes[0];s++){
  size_t n=sizes[s];unsigned reps=n<=16?20:n<=64?5:3;
  for(size_t i=0;i<n;i++){
   b[i]=(vmar_cin_body){(uint32_t)(i+1),i?i-1:SIZE_MAX,i?VMAR_CIN_REVOLUTE:VMAR_CIN_FIXED};
   h[i]=(vmar_geo_se3){.rotation={{1,0,0,0,1,0,0,0,1}},.translation={i?.1:0.,0,0},.to_frame=(uint32_t)(i?i:1),.from_frame=(uint32_t)(i+1)};
   axes[3*i+2]=i?1.:0.;props[i]=(vmar_dmb_properties){.frame=(uint32_t)(i+1),.present=i?1:0,.mass=i?1.:0.,.center={i?.05:0.,0,0},.central={i?.01:0.,0,0,0,i?.01:0.,0,0,0,i?.01:0.}};
   if(i){q[i-1]=.01;v[i-1]=.002;a[i-1]=.001;}
  }
  vmar_dmb_detail d;vmar_dmb_inverse_detail di;vmar_dmb_inverse_result inv;vmar_dmb_forward_result z;
  if(vmar_dmb_build(b,n,axes,3*n,h,n,props,n,&model,&d)||vmar_dmb_inverse(&model,q,n-1,v,n-1,a,n-1,g,3,NULL,0,&inv,&di))return 1;
  for(int method=0;method<=1;method++){
   double err=0,rs=0,pi=1.;clock_t start=clock();
   for(unsigned j=0;j<reps;j++){
    int status=vmar_dmb_forward(&model,q,n-1,v,n-1,inv.tau,n-1,g,3,NULL,0,(vmar_dmb_forward_method)method,&z,&di);
    if(status||z.solution){fprintf(stderr,"n=%zu method=%d status=%d solution=%d residual=%g\n",n,method,status,z.solution,z.residual);return 2;}
    for(size_t k=0;k<n-1;k++)err=fmax(err,fabs(z.a[k]-a[k])/fmax(1.,fabs(a[k])));
    rs=fmax(rs,z.residual);pi=fmin(pi,z.min_pivot);
   }
   clock_t end=clock();if(start==(clock_t)-1||end==(clock_t)-1||err>2e-8||rs>2e-10)return 3;
   printf("%zu,%zu,%s,%u,%.9f,%zu,%.17g,%.17g,%.17g\n",n,n-1,method?"aba":"crba",reps,(double)(end-start)/CLOCKS_PER_SEC,sizeof z,err,rs,pi);
  }
 }
 return 0;
}
