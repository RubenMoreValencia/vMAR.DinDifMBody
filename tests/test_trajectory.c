#include <vmar_dindifmbody/trajectory.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"DIF-%02d line %d: %s (status=%d step=%zu solution=%d)\n",k,__LINE__,#x,s,d.step,d.solution);return 1;}}while(0)
static vmar_dmb_model m;
static vmar_cin_body b[256];static vmar_geo_se3 home[256];static double ax[768];static vmar_dmb_properties p[256];
static double q[255],v[255],tau[255],g[3],ext[1536];
static vmar_dmb_trajectory_detail d;
static double rows[800*21],other[800*21];
static void setup(size_t n){for(size_t i=0;i<n;i++){b[i]=(vmar_cin_body){(uint32_t)(i+1),i?i-1:SIZE_MAX,i?VMAR_CIN_REVOLUTE:VMAR_CIN_FIXED};home[i]=(vmar_geo_se3){.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=(uint32_t)(i?i:1),.from_frame=(uint32_t)(i+1)};p[i].frame=(uint32_t)(i+1);if(i){ax[3*i+2]=1.;p[i]=(vmar_dmb_properties){.frame=(uint32_t)(i+1),.present=1,.mass=2.,.center={.8,0,0},.central={.15,0,0,0,.15,0,0,0,.2}};}}}
static int build(size_t n){vmar_dmb_detail x;return vmar_dmb_build(b,n,ax,3*n,home,n,p,n,&m,&x);}
static int run(size_t steps,double h,int method,int integ,double *out,size_t cap){size_t n=m.dim.nv;return vmar_dmb_trajectory(&m,q,n,v,n,tau,n,g,3,ext,6*m.n,0,h,steps,method,integ,out,cap,&d);}
static int eq(double x,double y,double tol){return isfinite(x)&&fabs(x-y)<=tol*fmax(1.,fabs(y));}
typedef struct {size_t calls;int reject;int bad_output;} provider_context;
static int feedback(double t,const double *x,size_t nq,const double *vel,size_t nv,double *effort,size_t ec,double *loads,size_t lc,void *ptr){
 provider_context *c=ptr;c->calls++;if(c->reject)return c->reject;
 if(nq!=nv||ec!=nv||lc!=6*m.n||!isfinite(t))return 91;
 for(size_t i=0;i<nv;i++)effort[i]=4.+x[i]+2.*vel[i];
 if(c->bad_output&&ec)effort[0]=NAN;
 memset(loads,0,lc*sizeof(double));return 0;
}
int main(int argc,char **argv){if(argc!=2)return 2;int k=atoi(argv[1]),s=0;setup(2);v[0]=2;tau[0]=2.96;const size_t width=21;
 switch(k){
 case 1:{CHECK(build(2)==0);double dx[2]={0};s=vmar_dmb_field(&m,q,1,v,1,tau,1,g,3,NULL,0,VMAR_DMB_FORWARD_ABA,dx,2,&d);CHECK(!s&&eq(dx[0],2,1e-12)&&eq(dx[1],2,1e-12));break;}
 case 2: b[1].kind=VMAR_CIN_PRISMATIC;ax[5]=0;ax[3]=1;tau[0]=4;CHECK(build(2)==0);s=run(10,.1,1,2,rows,sizeof rows/sizeof *rows);CHECK(!s);CHECK(eq(rows[10*width+1],3,1e-12)&&eq(rows[10*width+2],4,1e-12)&&eq(rows[10*width+19],0,1e-12));break;
 case 3:{g[1]=-9.81;q[0]=-.8;v[0]=0;tau[0]=0;CHECK(build(2)==0);s=run(20,.1,1,2,rows,sizeof rows/sizeof *rows);CHECK(!s);s=run(40,.05,1,2,other,sizeof other/sizeof *other);CHECK(!s);double e1=fabs(rows[20*width+19]),e2=fabs(other[40*width+19]);CHECK(e1>e2*8&&e2<1e-3);break;}
 case 4:g[1]=-9.81;q[0]=-.5;v[0]=0;tau[0]=0;CHECK(build(2)==0);s=run(200,.01,1,2,rows,sizeof rows/sizeof *rows);CHECK(!s);for(size_t i=0;i<=200;i++)CHECK(fabs(rows[i*width+19])<1e-5);break;
 case 5:setup(3);home[2].translation[0]=.8;q[1]=.2;v[1]=.4;tau[1]=.5;g[1]=-9.81;CHECK(build(3)==0);s=run(20,.01,1,2,rows,sizeof rows/sizeof *rows);CHECK(!s);s=run(20,.01,0,2,other,sizeof other/sizeof *other);CHECK(!s);for(int i=0;i<21*24;i++)CHECK(eq(rows[i],other[i],2e-10));break;
 case 6:setup(3);b[2].kind=VMAR_CIN_PRISMATIC;ax[8]=0;ax[6]=1;home[2].translation[0]=.8;q[1]=.2;v[1]=.4;tau[1]=.5;g[1]=-9.81;CHECK(build(3)==0);s=run(20,.01,1,2,rows,sizeof rows/sizeof *rows);CHECK(!s);CHECK(fabs(rows[20*24+22])<1e-5);break;
 case 7:tau[0]=0;ext[8]=2.96;CHECK(build(2)==0);s=run(10,.1,1,2,rows,sizeof rows/sizeof *rows);CHECK(!s);CHECK(eq(rows[10*width+1],3,1e-12)&&eq(rows[10*width+18],8.88,1e-12)&&eq(rows[10*width+19],0,1e-12));break;
 case 8:{v[0]=0;double schedule[]={0,0,2.96,2.96};CHECK(build(2)==0);s=vmar_dmb_trajectory(&m,q,1,v,1,schedule,4,g,3,NULL,0,0,.25,4,1,2,rows,sizeof rows/sizeof *rows,&d);CHECK(!s&&eq(rows[2*width+2],0,1e-12)&&eq(rows[3*width+2],.5,1e-12)&&eq(rows[4*width+1],.25,1e-12)&&eq(rows[4*width+2],1,1e-12)&&eq(rows[4*width+19],0,1e-12));break;}
 case 9:{CHECK(build(2)==0);s=run(1,.1,1,1,rows,sizeof rows/sizeof *rows);CHECK(!s&&eq(rows[width+1],.2,1e-12)&&eq(rows[width+2],2.2,1e-12));s=run(1,.1,1,2,rows,sizeof rows/sizeof *rows);CHECK(!s&&eq(rows[width+1],.21,1e-12)&&eq(rows[width+2],2.2,1e-12));break;}
 case 10:memset(p[1].center,0,sizeof p[1].center);memset(p[1].central,0,sizeof p[1].central);tau[0]=0;CHECK(build(2)==0);rows[0]=777;s=run(1,.1,1,2,rows,sizeof rows/sizeof *rows);CHECK(s==VMAR_DMB_NO_UNIQUE&&d.solution==VMAR_DMB_NONUNIQUE&&rows[0]==777);tau[0]=1;s=run(1,.1,1,2,rows,sizeof rows/sizeof *rows);CHECK(s==VMAR_DMB_NO_UNIQUE&&d.solution==VMAR_DMB_INCOMPATIBLE&&rows[0]==777);
  setup(3);memset(p[1].center,0,sizeof p[1].center);memset(p[1].central,0,sizeof p[1].central);
  memset(p[2].center,0,sizeof p[2].center);memset(p[2].central,0,sizeof p[2].central);
  b[2].kind=VMAR_CIN_PRISMATIC;ax[8]=0;ax[6]=1;q[0]=0;q[1]=.1;v[0]=0;v[1]=-1;tau[0]=tau[1]=0;
  CHECK(build(3)==0);s=run(1,.2,1,2,rows,sizeof rows/sizeof *rows);CHECK(s==VMAR_DMB_NO_UNIQUE&&d.solution==VMAR_DMB_NONUNIQUE&&d.step==0&&d.integrator_status==5&&rows[0]==777);break;
 case 11:{setup(256);for(int i=1;i<256;i++){b[i].parent=0;home[i].to_frame=1;p[i].center[0]=0.;v[i-1]=.001;tau[i-1]=.0004;}CHECK(build(256)==0);s=run(1,.01,1,2,rows,sizeof rows/sizeof *rows);CHECK(!s&&eq(rows[783+1+255],.00102,1e-11));break;}
 case 12:{CHECK(build(1)==0);s=run(2,.1,1,2,rows,sizeof rows/sizeof *rows);CHECK(!s&&eq(rows[36],.2,1e-12)&&rows[36+16]==0);CHECK(build(2)==0);rows[0]=777;s=run(1,.1,1,2,rows,1);CHECK(s==VMAR_DMB_CAPACITY&&rows[0]==777);q[0]=NAN;s=run(1,.1,1,2,rows,sizeof rows/sizeof *rows);CHECK(s==VMAR_DMB_NONFINITE&&rows[0]==777);break;}
 case 13:{b[1].kind=VMAR_CIN_PRISMATIC;ax[5]=0;ax[3]=1;v[0]=0;CHECK(build(2)==0);provider_context pc={0};vmar_dmb_provider_detail pd;double out[21*2]={0};s=vmar_dmb_trajectory_provider(&m,q,1,v,1,g,3,0,.1,1,VMAR_DMB_FORWARD_ABA,VMAR_DMB_RK4,feedback,&pc,out,42,&pd);CHECK(!s&&pc.calls==6&&pd.provider_calls==6&&pd.provider_status==0);CHECK(eq(out[21+1],.0103458333333333,1e-8)&&eq(out[21+2],.2105166666666667,1e-8));break;}
 case 14:{b[1].kind=VMAR_CIN_PRISMATIC;ax[5]=0;ax[3]=1;v[0]=0;CHECK(build(2)==0);provider_context pc={.reject=42};vmar_dmb_provider_detail pd;double out[42];for(size_t i=0;i<42;i++)out[i]=777.;s=vmar_dmb_trajectory_provider(&m,q,1,v,1,g,3,0,.1,1,VMAR_DMB_FORWARD_ABA,VMAR_DMB_RK4,feedback,&pc,out,42,&pd);CHECK(s==VMAR_DMB_PROVIDER&&pc.calls==1&&pd.provider_calls==1&&pd.provider_status==42&&out[0]==777.);break;}
 case 15:{b[1].kind=VMAR_CIN_PRISMATIC;ax[5]=0;ax[3]=1;v[0]=0;CHECK(build(2)==0);provider_context pc={.bad_output=1};vmar_dmb_provider_detail pd;double out[42];for(size_t i=0;i<42;i++)out[i]=777.;s=vmar_dmb_trajectory_provider(&m,q,1,v,1,g,3,0,.1,1,VMAR_DMB_FORWARD_ABA,VMAR_DMB_RK4,feedback,&pc,out,42,&pd);CHECK(s==VMAR_DMB_NONFINITE&&pc.calls==1&&pd.provider_calls==1&&pd.provider_status==0&&out[0]==777.);break;}
 default:return 2;
 }printf("DIF-%02d PASS\n",k);return 0;
}
