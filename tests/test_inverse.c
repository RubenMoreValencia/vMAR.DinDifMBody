#include <vmar_dindifmbody/inverse.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"RNEA-%02d line %d: %s\n",k,__LINE__,#x);return 1;}}while(0)
static vmar_dmb_model m;
static vmar_cin_body b[256];static vmar_geo_se3 h[256];static double ax[768];static vmar_dmb_properties p[256];
static double q[255],v[255],a[255],ext[1536],g[3];static vmar_dmb_inverse_result r,old;
static void setup(size_t n){memset(ax,0,sizeof ax);memset(p,0,sizeof p);memset(q,0,sizeof q);memset(v,0,sizeof v);memset(a,0,sizeof a);memset(ext,0,sizeof ext);g[0]=g[2]=0;g[1]=-9.81;for(size_t i=0;i<n;i++){b[i]=(vmar_cin_body){(uint32_t)(i+1),i?i-1:SIZE_MAX,i?VMAR_CIN_REVOLUTE:VMAR_CIN_FIXED};h[i]=(vmar_geo_se3){.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=(uint32_t)(i?i:1),.from_frame=(uint32_t)(i+1)};if(i){ax[3*i+2]=1.;p[i]=(vmar_dmb_properties){.frame=(uint32_t)(i+1),.present=1,.mass=2.,.center={.8,0,0},.central={.15,0,0,0,.15,0,0,0,.2}};}else p[i].frame=1;}}
static int build(size_t n){vmar_dmb_detail d;return vmar_dmb_build(b,n,ax,3*n,h,n,p,n,&m,&d);}
static int eval(void){vmar_dmb_inverse_detail d;int s=vmar_dmb_inverse(&m,q,m.dim.nq,v,m.dim.nv,a,m.dim.nv,g,3,ext,6*m.n,&r,&d);if(s)fprintf(stderr,"status=%d body=%zu cin=%d geo=%d na=%d\n",s,d.body,d.cin,d.geo,d.numalg);return s;}
static int eq(double x,double y){return isfinite(x)&&fabs(x-y)<=2e-11*fmax(1.,fabs(y));}
int main(int argc,char **argv){if(argc!=2)return 2;int k=atoi(argv[1]);setup(2);
 switch(k){
 case 1:CHECK(build(2)==0);q[0]=.7;CHECK(eval()==0);CHECK(eq(r.tau[0],2*.8*9.81*cos(q[0])));break;
 case 2:g[1]=0;a[0]=2.4;v[0]=1.7;CHECK(build(2)==0&&eval()==0);CHECK(eq(r.tau[0],1.48*a[0]));CHECK(eq(r.wrench[6+3],-2*.8*v[0]*v[0]));break;
 case 3:{setup(3);h[2].translation[0]=1.1;q[0]=.3;q[1]=-.6;v[0]=.9;v[1]=-.7;a[0]=.8;a[1]=-.2;CHECK(build(3)==0&&eval()==0);double L=1.1,d=.8,mass=2,J=.2,co=cos(q[1]),si=sin(q[1]);double M11=2*J+mass*d*d+mass*(L*L+d*d+2*L*d*co),M12=J+mass*(d*d+L*d*co),M22=J+mass*d*d;double G2=mass*d*9.81*cos(q[0]+q[1]);CHECK(eq(r.tau[0],M11*a[0]+M12*a[1]-mass*L*d*si*(2*v[0]*v[1]+v[1]*v[1])+mass*(d+L)*9.81*cos(q[0])+G2));CHECK(eq(r.tau[1],M12*a[0]+M22*a[1]+mass*L*d*si*v[0]*v[0]+G2));break;}
 case 4:b[1].kind=VMAR_CIN_PRISMATIC;ax[5]=0;ax[4]=1;a[0]=1.3;CHECK(build(2)==0&&eval()==0);CHECK(eq(r.tau[0],2*(1.3+9.81)));break;
 case 5:{setup(3);b[2].kind=VMAR_CIN_PRISMATIC;ax[8]=0;ax[6]=1;h[2].translation[0]=1.1;q[0]=.3;q[1]=.2;v[0]=.9;v[1]=-.7;a[0]=.8;a[1]=-.2;CHECK(build(3)==0&&eval()==0);double L=1.1+q[1]+.8;CHECK(eq(r.tau[0],(.4+2*.8*.8+2*L*L)*a[0]+4*L*v[0]*v[1]+2*(.8+L)*9.81*cos(q[0])));CHECK(eq(r.tau[1],2*(a[1]-L*v[0]*v[0]+9.81*sin(q[0]))));break;}
 case 6:setup(4);b[3].parent=0;h[3].to_frame=1;b[2].kind=VMAR_CIN_FIXED;ax[8]=0;h[2].translation[0]=1;p[2].center[0]=.5;CHECK(build(4)==0&&eval()==0);CHECK(eq(r.tau[0],2*(.8+1.5)*9.81)&&eq(r.tau[1],2*.8*9.81));CHECK(eq(r.wrench[4],6*9.81));break;
 case 7:g[1]=0;ext[8]=3;ext[10]=4;h[1].translation[0]=2;CHECK(build(2)==0&&eval()==0);CHECK(eq(r.tau[0],-3)&&eq(r.wrench[2],-11)&&eq(r.wrench[4],-4));break;
 case 8:{g[1]=0;g[0]=-9.81;h[0].to_frame=99;h[0].rotation.data[0]=0;h[0].rotation.data[1]=1;h[0].rotation.data[3]=-1;h[0].rotation.data[4]=0;h[0].translation[0]=10;CHECK(build(2)==0&&eval()==0);CHECK(eq(r.tau[0],2*.8*9.81));break;}
 case 9:setup(256);g[1]=0;for(int i=1;i<256;i++)p[i].center[0]=0;a[0]=1;CHECK(build(256)==0&&eval()==0);CHECK(r.nv==255&&eq(r.tau[0],255*.2)&&eq(r.tau[254],.2));break;
 case 10:{setup(1);CHECK(build(1)==0&&eval()==0&&r.nv==0);ext[4]=5;CHECK(eval()==0&&eq(r.wrench[4],-5));p[0]=(vmar_dmb_properties){.frame=1,.present=1,.mass=2,.central={1,0,0,0,1,0,0,0,1}};CHECK(build(1)==0&&eval()==0&&eq(r.wrench[4],19.62-5));break;}
 case 11:{CHECK(build(2)==0&&eval()==0);old=r;vmar_dmb_inverse_detail d;q[0]=NAN;CHECK(vmar_dmb_inverse(&m,q,1,v,1,a,1,g,3,NULL,0,&r,&d)==VMAR_DMB_NONFINITE);CHECK(memcmp(&r,&old,sizeof r)==0);q[0]=0;CHECK(vmar_dmb_inverse(&m,q,0,v,1,a,1,g,3,NULL,0,&r,&d)==VMAR_DMB_ARGUMENT&&memcmp(&r,&old,sizeof r)==0);CHECK(vmar_dmb_inverse(&m,q,1,v,1,a,1,g,3,ext,11,&r,&d)==VMAR_DMB_ARGUMENT);break;}
 case 12:{int frames[2]={2,1},parents[2]={1,-1},kinds[2]={1,0},diag[5];double axes[6]={0,0,1,0,0,0},home[28]={1,0,0,0,1,0,0,0,1,0,0,0,1,2,1,0,0,0,1,0,0,0,1,0,0,0,1,1},props[15]={2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2},t[1]={777},w[12];CHECK(vmar_dmb_inverse_flat(2,frames,parents,kinds,axes,6,home,28,props,1,q,1,v,1,a,1,g,3,NULL,0,t,1,w,11,diag)==VMAR_DMB_CAPACITY&&t[0]==777);CHECK(vmar_dmb_inverse_flat(2,frames,parents,kinds,axes,6,home,28,props,1,q,1,v,1,a,1,g,3,NULL,0,t,1,w,12,diag)==0&&eq(t[0],15.696)&&eq(w[10],19.62));break;}
 default:return 2;
 }printf("RNEA-%02d PASS\n",k);return 0;
}
