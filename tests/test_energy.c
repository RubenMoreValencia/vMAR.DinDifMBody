#include <vmar_dindifmbody/energy.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"ENE-%02d line %d: %s\n",k,__LINE__,#x);return 1;}}while(0)
static vmar_dmb_model m;
static vmar_cin_body b[256];static vmar_geo_se3 home[256];static double ax[768];static vmar_dmb_properties p[256];
static double q[255],v[255],a[255],tau[255],ext[1536],g[3]={0,-9.81,0};
static vmar_dmb_energy_result r,old;
static void setup(size_t n){for(size_t i=0;i<n;i++){b[i]=(vmar_cin_body){(uint32_t)(i+1),i?i-1:SIZE_MAX,i?VMAR_CIN_REVOLUTE:VMAR_CIN_FIXED};home[i]=(vmar_geo_se3){.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=(uint32_t)(i?i:1),.from_frame=(uint32_t)(i+1)};p[i].frame=(uint32_t)(i+1);if(i){ax[3*i+2]=1.;p[i]=(vmar_dmb_properties){.frame=(uint32_t)(i+1),.present=1,.mass=2.,.center={.8,0,0},.central={.15,0,0,0,.15,0,0,0,.2}};}}}
static int build(size_t n){vmar_dmb_detail d;return vmar_dmb_build(b,n,ax,3*n,home,n,p,n,&m,&d);}
static int eval(void){vmar_dmb_inverse_detail d;int s=vmar_dmb_energy(&m,q,m.dim.nq,v,m.dim.nv,a,m.dim.nv,tau,m.dim.nv,g,3,ext,6*m.n,&r,&d);if(s)fprintf(stderr,"status=%d body=%zu cin=%d geo=%d na=%d\n",s,d.body,d.cin,d.geo,d.numalg);return s;}
static int eq(double x,double y){return isfinite(x)&&fabs(x-y)<=2e-10*fmax(1.,fabs(y));}
static int on_shell(void){vmar_dmb_inverse_result z;vmar_dmb_inverse_detail d;size_t nv=m.dim.nv;if(vmar_dmb_inverse(&m,q,nv,v,nv,a,nv,g,3,ext,6*m.n,&z,&d))return 0;memcpy(tau,z.tau,nv*sizeof(double));return !eval()&&r.balance_scaled<=2e-10&&r.kinetic_scaled<=2e-10;}
int main(int argc,char **argv){if(argc!=2)return 2;int k=atoi(argv[1]);setup(2);v[0]=2;a[0]=2;tau[0]=15.656;ext[8]=3;
 switch(k){
 case 1:CHECK(build(2)==0&&!eval());CHECK(eq(r.kinetic,2.96)&&eq(r.kinetic_matrix,2.96)&&eq(r.dkinetic,5.92)&&eq(r.dtotal,37.312)&&eq(r.joint_power,31.312)&&eq(r.external_power,6)&&eq(r.gravity_power,-31.392)&&eq(r.balance,0));break;
 case 2:setup(3);home[2].translation[0]=1.1;q[1]=.6;v[1]=-.3;a[1]=-.7;CHECK(build(3)==0&&on_shell());CHECK(r.kinetic>0&&eq(r.kinetic,r.kinetic_matrix));break;
 case 3:q[0]=.5;home[0].to_frame=999;home[0].translation[1]=2;CHECK(build(2)==0&&!eval());CHECK(eq(r.potential,2*9.81*(2+.8*sin(.5)))&&eq(r.dpotential,2*9.81*.8*cos(.5)*2));break;
 case 4:{q[0]=.6;CHECK(build(2)==0&&!eval());double dV=r.dpotential;double eps=1e-5;q[0]+=.5*eps;CHECK(!eval());double hi=r.potential;q[0]-=eps;CHECK(!eval());CHECK(fabs((hi-r.potential)/eps*v[0]-dV)<1e-7);break;}
 case 5:CHECK(build(2)==0&&!eval());tau[0]+=4;CHECK(!eval()&&eq(r.balance,-8)&&eq(r.joint_power,39.312)&&r.balance_scaled>0.1);break;
 case 6:ext[7]=2;ext[10]=7;CHECK(build(2)==0&&on_shell());CHECK(eq(r.external_power,6));break;
 case 7:{CHECK(build(2)==0&&!eval());old=r;home[0].rotation=(vmar_geo_so3){{0,-1,0,1,0,0,0,0,1}};g[0]=9.81;g[1]=0;home[0].to_frame=999;home[0].translation[0]=3;CHECK(build(2)==0&&!eval());CHECK(eq(r.kinetic,old.kinetic)&&eq(r.dtotal,old.dtotal)&&eq(r.external_power,old.external_power)&&eq(r.potential-old.potential,-2*9.81*3));break;}
 case 8:setup(4);b[3].parent=0;home[3].to_frame=1;b[2].kind=VMAR_CIN_FIXED;ax[8]=0;home[2].translation[0]=1;v[1]=.7;a[1]=-.8;ext[14]=4;ext[21]=3;CHECK(build(4)==0&&on_shell());break;
 case 9:tau[0]=0;memset(ext,0,sizeof ext);q[0]=.4;a[0]=-2*9.81*.8*cos(.4)/1.48;CHECK(build(2)==0&&!eval()&&eq(r.dtotal,0)&&eq(r.balance,0));break;
 case 10:memset(p[1].center,0,sizeof p[1].center);memset(p[1].central,0,sizeof p[1].central);tau[0]=0;memset(ext,0,sizeof ext);CHECK(build(2)==0&&!eval()&&eq(r.kinetic,0)&&eq(r.dtotal,0)&&eq(r.balance,0));break;
 case 11:setup(256);g[1]=0;for(int i=1;i<256;i++){p[i].center[0]=0.;v[i-1]=.001;a[i-1]=.002;}CHECK(build(256)==0&&on_shell());break;
 case 12:{CHECK(build(2)==0&&!eval());old=r;vmar_dmb_inverse_detail d;q[0]=NAN;CHECK(vmar_dmb_energy(&m,q,1,v,1,a,1,tau,1,g,3,NULL,0,&r,&d)==VMAR_DMB_NONFINITE&&memcmp(&r,&old,sizeof r)==0);int f[1]={1},pa[1]={-1},ki[1]={0},diag[5];double ax0[3]={0},h[14]={1,0,0,0,1,0,0,0,1,0,2,0,999,1},pr[15]={1,1,2,0,0,0,.2,0,0,0,.2,0,0,0,.2},out[13]={777};CHECK(vmar_dmb_energy_flat(1,f,pa,ki,ax0,3,h,14,pr,1,NULL,0,NULL,0,NULL,0,NULL,0,g,3,NULL,0,out,12,diag)==VMAR_DMB_CAPACITY&&out[0]==777);CHECK(vmar_dmb_energy_flat(1,f,pa,ki,ax0,3,h,14,pr,1,NULL,0,NULL,0,NULL,0,NULL,0,g,3,NULL,0,out,13,diag)==0&&eq(out[2],39.24)&&eq(out[0],0)&&eq(out[10],0));break;}
 default:return 2;
 }printf("ENE-%02d PASS\n",k);return 0;
}
