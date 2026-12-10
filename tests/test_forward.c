#include <vmar_dindifmbody/forward.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"FWD-%02d line %d: %s\n",k,__LINE__,#x);return 1;}}while(0)
static vmar_dmb_model m;
static vmar_cin_body b[256];static vmar_geo_se3 home[256];static double ax[768];static vmar_dmb_properties p[256];
static double q[255],v[255],a[255],tau[255],ext[1536],g[3]={0,-9.81,0};
static vmar_dmb_forward_result c,r,old;
static void setup(size_t n){for(size_t i=0;i<n;i++){b[i]=(vmar_cin_body){(uint32_t)(i+1),i?i-1:SIZE_MAX,i?VMAR_CIN_REVOLUTE:VMAR_CIN_FIXED};home[i]=(vmar_geo_se3){.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=(uint32_t)(i?i:1),.from_frame=(uint32_t)(i+1)};p[i].frame=(uint32_t)(i+1);if(i){ax[3*i+2]=1.;p[i]=(vmar_dmb_properties){.frame=(uint32_t)(i+1),.present=1,.mass=2.,.center={.8,0,0},.central={.15,0,0,0,.15,0,0,0,.2}};}}}
static int build(size_t n){vmar_dmb_detail d;return vmar_dmb_build(b,n,ax,3*n,home,n,p,n,&m,&d);}
static int eval(vmar_dmb_forward_method method,vmar_dmb_forward_result *out){vmar_dmb_inverse_detail d;int s=vmar_dmb_forward(&m,q,m.dim.nq,v,m.dim.nv,tau,m.dim.nv,g,3,ext,6*m.n,method,out,&d);if(s)fprintf(stderr,"status=%d body=%zu cin=%d geo=%d na=%d\n",s,d.body,d.cin,d.geo,d.numalg);return s;}
static int eq(double x,double y){return isfinite(x)&&fabs(x-y)<=2e-9*fmax(1.,fabs(y));}
static int compare(vmar_dmb_solution code,size_t rank){return !eval(VMAR_DMB_FORWARD_CRBA,&c)&&!eval(VMAR_DMB_FORWARD_ABA,&r)&&c.solution==code&&r.solution==code&&c.rank==rank&&r.rank==rank;}
static int recover(void){vmar_dmb_inverse_result z;vmar_dmb_inverse_detail d;size_t n=m.dim.nv;if(vmar_dmb_inverse(&m,q,n,v,n,a,n,g,3,ext,6*m.n,&z,&d))return 0;memcpy(tau,z.tau,n*sizeof(double));if(!compare(VMAR_DMB_UNIQUE,n))return 0;for(size_t i=0;i<n;i++)if(!eq(c.a[i],a[i])||!eq(r.a[i],a[i]))return 0;return 1;}
int main(int argc,char **argv){if(argc!=2)return 2;int k=atoi(argv[1]);setup(2);
 switch(k){
 case 1:tau[0]=15.656;ext[8]=3;CHECK(build(2)==0&&compare(VMAR_DMB_UNIQUE,1)&&eq(c.a[0],2)&&eq(r.a[0],2));break;
 case 2:setup(3);home[2].translation[0]=1.1;q[1]=.6;v[0]=.7;v[1]=-.3;a[0]=.7;a[1]=-1.2;CHECK(build(3)==0&&recover());break;
 case 3:b[1].kind=VMAR_CIN_PRISMATIC;ax[5]=0;ax[4]=1; tau[0]=23.62;CHECK(build(2)==0&&compare(VMAR_DMB_UNIQUE,1)&&eq(c.a[0],2)&&eq(r.a[0],2));break;
 case 4:setup(3);b[2].kind=VMAR_CIN_PRISMATIC;ax[8]=0;ax[6]=1;home[2].translation[0]=1.1;q[1]=.2;v[0]=.9;v[1]=-.7;a[0]=.5;a[1]=.4;CHECK(build(3)==0&&recover());break;
 case 5:setup(4);b[3].parent=0;home[3].to_frame=1;b[2].kind=VMAR_CIN_FIXED;ax[8]=0;home[2].translation[0]=1;ext[14]=4;ext[21]=3;a[0]=.7;a[1]=-.8;CHECK(build(4)==0&&recover());break;
 case 6:memset(p[1].center,0,sizeof p[1].center);memset(p[1].central,0,sizeof p[1].central);CHECK(build(2)==0&&compare(VMAR_DMB_NONUNIQUE,0));CHECK(c.a[0]==0&&r.a[0]==0);tau[0]=1;CHECK(compare(VMAR_DMB_INCOMPATIBLE,0));break;
 case 7:/* rank one with nonzero off-diagonal entries */setup(3);memset(p[1].center,0,sizeof p[1].center);memset(p[1].central,0,sizeof p[1].central);memset(p[2].center,0,sizeof p[2].center);g[1]=0;tau[0]=tau[1]=1;CHECK(build(3)==0&&compare(VMAR_DMB_NONUNIQUE,1));tau[1]=2;CHECK(compare(VMAR_DMB_INCOMPATIBLE,1));break;
 case 8:/* Rotated root, nonzero origin and local loads */home[0].rotation=(vmar_geo_so3){{0,-1,0,1,0,0,0,0,1}};home[0].translation[0]=1.;home[0].to_frame=100;q[0]=.3;v[0]=.7;a[0]=.4;ext[8]=1;ext[10]=2;CHECK(build(2)==0&&recover());break;
 case 9:setup(256);g[1]=0;for(int i=1;i<256;i++){p[i].center[0]=0.;a[i-1]=.001;}CHECK(build(256)==0&&recover());break;
 case 10:setup(1);CHECK(build(1)==0&&compare(VMAR_DMB_UNIQUE,0));break;
 case 11:{CHECK(build(2)==0&&recover());old=c;vmar_dmb_inverse_detail d;q[0]=NAN;CHECK(vmar_dmb_forward(&m,q,1,v,1,tau,1,g,3,NULL,0,VMAR_DMB_FORWARD_ABA,&c,&d)==VMAR_DMB_NONFINITE&&memcmp(&c,&old,sizeof c)==0);q[0]=0;CHECK(vmar_dmb_forward(&m,q,1,v,1,tau,1,g,3,NULL,0,(vmar_dmb_forward_method)8,&c,&d)==VMAR_DMB_ARGUMENT&&memcmp(&c,&old,sizeof c)==0);break;}
 case 12:{int f[2]={2,1},par[2]={1,-1},kind[2]={1,0},diag[5];double axes[6]={0,0,1,0,0,0},h[28]={1,0,0,0,1,0,0,0,1,0,0,0,1,2,1,0,0,0,1,0,0,0,1,0,0,0,1,1},props[15]={2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2},out[6]={777};tau[0]=18.656;CHECK(vmar_dmb_forward_flat(2,f,par,kind,axes,6,h,28,props,1,q,1,v,1,tau,1,g,3,NULL,0,1,out,5,diag)==VMAR_DMB_CAPACITY&&out[0]==777);CHECK(vmar_dmb_forward_flat(2,f,par,kind,axes,6,h,28,props,1,q,1,v,1,tau,1,g,3,NULL,0,1,out,6,diag)==0&&eq(out[0],2)&&out[1]==0);break;}
 case 13:/* Extremely different revolute and prismatic scales, independent branches */setup(3);b[2].parent=0;home[2].to_frame=1;b[2].kind=VMAR_CIN_PRISMATIC;ax[8]=0;ax[6]=1;memset(p[1].center,0,sizeof p[1].center);p[1].central[0]=p[1].central[4]=p[1].central[8]=1e-10; p[2].mass=1e8;g[1]=0;tau[0]=2e-10;tau[1]=3e8;CHECK(build(3)==0&&compare(VMAR_DMB_UNIQUE,2)&&eq(c.a[0],2)&&eq(r.a[0],2)&&eq(c.a[1],3)&&eq(r.a[1],3));break;
 default:return 2;
 }printf("FWD-%02d PASS\n",k);return 0;
}
