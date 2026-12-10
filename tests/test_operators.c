#include <vmar_dindifmbody/operators.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"MASS-%02d line %d: %s\n",k,__LINE__,#x);return 1;}}while(0)
static vmar_dmb_model m;
static vmar_cin_body b[256];static vmar_geo_se3 home[256];static double ax[768];static vmar_dmb_properties p[256];
static double q[255],v[255],a[255],ext[1536],g[3]={0,-9.81,0};
static vmar_dmb_operators_result c,r,old;
static void setup(size_t n){memset(ax,0,sizeof ax);memset(p,0,sizeof p);for(size_t i=0;i<n;i++){b[i]=(vmar_cin_body){(uint32_t)(i+1),i?i-1:SIZE_MAX,i?VMAR_CIN_REVOLUTE:VMAR_CIN_FIXED};home[i]=(vmar_geo_se3){.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=(uint32_t)(i?i:1),.from_frame=(uint32_t)(i+1)};p[i].frame=(uint32_t)(i+1);if(i){ax[3*i+2]=1.;p[i]=(vmar_dmb_properties){.frame=(uint32_t)(i+1),.present=1,.mass=2.,.center={.8,0,0},.central={.15,0,0,0,.15,0,0,0,.2}};}}}
static int build(size_t n){vmar_dmb_detail d;return vmar_dmb_build(b,n,ax,3*n,home,n,p,n,&m,&d);}
static int eval(vmar_dmb_mass_method method,vmar_dmb_operators_result *out){vmar_dmb_inverse_detail d;int s=vmar_dmb_operators(&m,q,m.dim.nq,v,m.dim.nv,g,3,ext,6*m.n,method,out,&d);if(s)fprintf(stderr,"status=%d body=%zu cin=%d geo=%d na=%d\n",s,d.body,d.cin,d.geo,d.numalg);return s;}
static int eq(double x,double y){return isfinite(x)&&fabs(x-y)<=2e-11*fmax(1.,fabs(y));}
static int compare(void){if(eval(VMAR_DMB_CRBA,&c)||eval(VMAR_DMB_RNEA_COLUMNS,&r)||c.nv!=r.nv)return 0;for(size_t i=0;i<c.nv*c.nv;i++)if(!eq(c.mass[i],r.mass[i]))return 0;return 1;}
int main(int argc,char **argv){if(argc!=2)return 2;int k=atoi(argv[1]);setup(2);
 switch(k){
 case 1:CHECK(build(2)==0&&compare());CHECK(eq(c.mass[0],1.48)&&eq(c.G[0],15.696)&&eq(c.b[0],0));break;
 case 2:{setup(3);home[2].translation[0]=1.1;q[1]=.6;CHECK(build(3)==0&&compare());double A=.4+2*.8*.8+2*(1.21+.64+2*1.1*.8*cos(.6)),B=.2+2*(.64+1.1*.8*cos(.6));CHECK(eq(c.mass[0],A)&&eq(c.mass[1],B)&&eq(c.mass[2],B)&&eq(c.mass[3],1.48));CHECK(c.mass[0]*c.mass[3]-c.mass[1]*c.mass[2]>0);break;}
 case 3:b[1].kind=VMAR_CIN_PRISMATIC;ax[5]=0;ax[4]=1;CHECK(build(2)==0&&compare());CHECK(eq(c.mass[0],2)&&eq(c.G[0],19.62));break;
 case 4:{setup(3);b[2].kind=VMAR_CIN_PRISMATIC;ax[8]=0;ax[6]=1;home[2].translation[0]=1.1;q[1]=.2;v[0]=.9;v[1]=-.7;CHECK(build(3)==0&&compare());double L=2.1;CHECK(eq(c.mass[0],.4+1.28+2*L*L)&&eq(c.mass[1],0)&&eq(c.mass[3],2));CHECK(eq(c.b[0],4*L*v[0]*v[1])&&eq(c.b[1],-2*L*v[0]*v[0]));break;}
 case 5:setup(4);b[3].parent=0;home[3].to_frame=1;b[2].kind=VMAR_CIN_FIXED;ax[8]=0;home[2].translation[0]=1;CHECK(build(4)==0&&compare());CHECK(c.nv==2&&eq(c.mass[0],1.48+.2+2*1.8*1.8)&&eq(c.mass[1],0)&&eq(c.mass[2],0)&&eq(c.mass[3],1.48));break;
 case 6:memset(p[1].center,0,sizeof p[1].center);memset(p[1].central,0,sizeof p[1].central);CHECK(build(2)==0&&compare());CHECK(c.mass[0]==0&&c.nv==1);break;
 case 7:q[0]=.7;v[0]=2.;ext[8]=3;ext[10]=4;CHECK(build(2)==0&&compare());CHECK(eq(c.external[0],3)&&eq(c.G[0],15.696*cos(.7))&&eq(c.h[0],c.b[0]+c.G[0]));break;
 case 8:{setup(3);home[2].translation[0]=1.1;q[0]=.7;q[1]=.3;v[0]=.8;v[1]=-.4;a[0]=.5;a[1]=-.9;ext[14]=1.5;ext[16]=2.;CHECK(build(3)==0&&compare());vmar_dmb_inverse_result z;vmar_dmb_inverse_detail d;CHECK(vmar_dmb_inverse(&m,q,2,v,2,a,2,g,3,ext,18,&z,&d)==0);for(int i=0;i<2;i++)CHECK(eq(c.mass[2*i]*a[0]+c.mass[2*i+1]*a[1]+c.h[i]-c.external[i],z.tau[i]));break;}
 case 9:setup(256);for(int i=1;i<256;i++)p[i].center[0]=0.;CHECK(build(256)==0&&eval(VMAR_DMB_CRBA,&c)==0);CHECK(c.nv==255);for(size_t i=0;i<255;i++)for(size_t j=0;j<255;j++)CHECK(eq(c.mass[i*255+j],.2*(255-(i>j?i:j))));break;
 case 10:setup(1);CHECK(build(1)==0&&compare()&&c.nv==0);break;
 case 11:{CHECK(build(2)==0&&compare());old=c;q[0]=NAN;vmar_dmb_inverse_detail d;CHECK(vmar_dmb_operators(&m,q,1,v,1,g,3,NULL,0,VMAR_DMB_CRBA,&c,&d)==VMAR_DMB_NONFINITE&&memcmp(&c,&old,sizeof c)==0);q[0]=0;CHECK(vmar_dmb_operators(&m,q,1,v,1,g,3,NULL,0,(vmar_dmb_mass_method)8,&c,&d)==VMAR_DMB_ARGUMENT&&memcmp(&c,&old,sizeof c)==0);break;}
 case 12:{int f[2]={2,1},par[2]={1,-1},kind[2]={1,0},diag[5];double axes[6]={0,0,1,0,0,0},h[28]={1,0,0,0,1,0,0,0,1,0,0,0,1,2,1,0,0,0,1,0,0,0,1,0,0,0,1,1},props[15]={2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2},out[5]={777};CHECK(vmar_dmb_operators_flat(2,f,par,kind,axes,6,h,28,props,1,q,1,v,1,g,3,NULL,0,0,out,4,diag)==VMAR_DMB_CAPACITY&&out[0]==777);CHECK(vmar_dmb_operators_flat(2,f,par,kind,axes,6,h,28,props,1,q,1,v,1,g,3,NULL,0,0,out,5,diag)==0&&eq(out[0],1.48)&&eq(out[2],15.696));break;}
 default:return 2;
 }printf("MASS-%02d PASS\n",k);return 0;
}
