#include <vmar_dindifmbody/physical.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"PHY-%d line %d: %s\n",k,__LINE__,#x);return 1;}}while(0)
static vmar_dmb_model m,old;
static vmar_cin_body b[256];static vmar_geo_se3 h[256];static double ax[768];static vmar_dmb_properties p[256];
static void setup(size_t n){memset(ax,0,sizeof ax);memset(p,0,sizeof p);for(size_t i=0;i<n;i++){b[i]=(vmar_cin_body){(uint32_t)(i+1),i?i-1:SIZE_MAX,i?VMAR_CIN_REVOLUTE:VMAR_CIN_FIXED};h[i]=(vmar_geo_se3){.rotation={{1,0,0,0,1,0,0,0,1}},.to_frame=(uint32_t)(i?i:1),.from_frame=(uint32_t)(i+1)};if(i)ax[3*i+2]=1.;p[i]=(vmar_dmb_properties){.frame=(uint32_t)(i+1),.present=1,.mass=2.,.central={1,0,0,0,1,0,0,0,1}};}}
static int build(size_t n,size_t np,vmar_dmb_detail *d){return vmar_dmb_build(b,n,ax,3*n,h,n,p,np,&m,d);}
static int close_to(double a,double b0){return isfinite(a)&&fabs(a-b0)<=2e-12*fmax(1.,fabs(b0));}
static int oracle(const vmar_dmb_properties *v,const double *a){double c[3];memcpy(c,v->center,sizeof c);double K[9]={0,-c[2],c[1],c[2],0,-c[0],-c[1],c[0],0};for(int i=0;i<6;i++)for(int j=0;j<6;j++){double e=0;if(i<3&&j<3){e=v->central[3*i+j];for(int l=0;l<3;l++)e+=v->mass*K[3*i+l]*K[3*j+l];}else if(i<3)e=v->mass*K[3*i+j-3];else if(j<3)e=-v->mass*K[3*(i-3)+j];else e=(i==j?v->mass:0);if(!close_to(a[6*i+j],e))return 0;}return 1;}
int main(int argc,char **argv){if(argc!=2)return 2;int k=atoi(argv[1]);vmar_dmb_detail d;setup(2);vmar_dmb_physical r;double out[36];
 switch(k){
 case 1: setup(1);CHECK(build(1,0,&d)==0);CHECK(m.dim.nq==0&&m.dim.root==0&&!m.physical[0].properties.present);CHECK(build(1,1,&d)==0&&m.physical[0].properties.present);break;
 case 2: CHECK(build(2,2,&d)==0);CHECK(vmar_dmb_get(&m,2,&r)==0&&oracle(&p[1],r.spatial));break;
 case 3: memset(p[1].central,0,sizeof p[1].central);p[1].center[1]=-.8;CHECK(build(2,2,&d)==0&&oracle(&p[1],m.physical[1].spatial));break;
 case 4: p[1].central[0]=0;p[1].central[4]=p[1].central[8]=2.*3.*3./12.;CHECK(build(2,2,&d)==0&&oracle(&p[1],m.physical[1].spatial));break;
 case 5: p[1].central[0]=p[1].central[4]=p[1].central[8]=.4*2.*.3*.3;CHECK(build(2,2,&d)==0&&oracle(&p[1],m.physical[1].spatial));break;
 case 6: p[1].center[0]=.6;p[1].center[1]=-.2;p[1].center[2]=.4;CHECK(build(2,2,&d)==0&&oracle(&p[1],m.physical[1].spatial));break;
 case 7: {p[1].center[0]=.5;p[1].central[0]=1.;p[1].central[4]=2.;p[1].central[8]=2.5;CHECK(build(2,2,&d)==0);vmar_geo_se3 t={.rotation={{0,-1,0,1,0,0,0,0,1}},.translation={.2,.3,.4},.from_frame=2,.to_frame=99};CHECK(vmar_dmb_reframe(&m,2,&t,out,36,&d)==0);vmar_dmb_properties q=p[1];q.center[0]=.2;q.center[1]=.8;q.center[2]=.4;q.central[0]=2.;q.central[4]=1.;CHECK(oracle(&q,out));t.from_frame=1;CHECK(vmar_dmb_reframe(&m,2,&t,out,36,&d)==VMAR_DMB_ASSOCIATION);break;}
 case 8: setup(4);b[1].kind=VMAR_CIN_FIXED;ax[5]=0;b[2].kind=VMAR_CIN_PRISMATIC;CHECK(build(4,4,&d)==0&&m.dim.nv==2&&m.offset[1]==SIZE_MAX);p[1]=(vmar_dmb_properties){.frame=2};CHECK(build(4,4,&d)==0);CHECK(vmar_dmb_reframe(&m,2,h+1,out,36,&d)==VMAR_DMB_REFERENCE);break;
 case 9: setup(5);b[3].parent=0;h[3].to_frame=1;CHECK(build(5,5,&d)==0&&m.dim.nq==4&&m.order[0]==0);break;
 case 10: {setup(3);vmar_cin_body tmp=b[0];b[0]=b[2];b[2]=tmp;b[0].parent=1;b[1].parent=2;vmar_geo_se3 ht=h[0];h[0]=h[2];h[2]=ht;ax[2]=1;ax[8]=0;vmar_dmb_properties pp=p[0];p[0]=p[1];p[1]=pp;CHECK(build(3,3,&d)==0&&m.dim.root==2&&m.offset[0]==0&&m.offset[1]==1&&m.physical[0].properties.frame==3);break;}
 case 11: setup(256);CHECK(build(256,256,&d)==0&&m.dim.nq==255&&m.order[255]==255);CHECK(oracle(&p[255],m.physical[255].spatial));CHECK(vmar_dmb_build(b,257,ax,768,h,256,p,256,&m,&d)==VMAR_DMB_CAPACITY);break;
 case 12: {p[1].mass=0;CHECK(build(2,2,&d)==VMAR_DMB_PHYSICAL);p[1].mass=-1;CHECK(build(2,2,&d)==VMAR_DMB_PHYSICAL);p[1].mass=NAN;CHECK(build(2,2,&d)==VMAR_DMB_PHYSICAL);setup(2);p[1].central[8]=3;CHECK(build(2,2,&d)==VMAR_DMB_PHYSICAL);setup(2);p[1].central[1]=.3;CHECK(build(2,2,&d)==VMAR_DMB_PHYSICAL);setup(2);p[1].central[0]=-1;CHECK(build(2,2,&d)==VMAR_DMB_PHYSICAL);setup(2);p[1].frame=1;CHECK(build(2,2,&d)==VMAR_DMB_ASSOCIATION);p[1].frame=99;CHECK(build(2,2,&d)==VMAR_DMB_ASSOCIATION);setup(2);CHECK(build(2,1,&d)==VMAR_DMB_ASSOCIATION);p[1]=(vmar_dmb_properties){.frame=2};CHECK(build(2,2,&d)==VMAR_DMB_REFERENCE);setup(2);h[1].from_frame=3;CHECK(build(2,2,&d)==VMAR_DMB_CIN);setup(2);ax[5]=2;CHECK(build(2,2,&d)==VMAR_DMB_CIN);setup(2);b[1].parent=1;CHECK(build(2,2,&d)==VMAR_DMB_CIN);break;}
 case 13: CHECK(build(2,2,&d)==0);memcpy(&old,&m,sizeof m);p[1].mass=-1;CHECK(build(2,2,&d)!=0&&memcmp(&m,&old,sizeof m)==0);for(int j=0;j<36;j++)out[j]=777.;CHECK(vmar_dmb_reframe(&m,2,h+1,out,35,&d)==VMAR_DMB_CAPACITY);for(int j=0;j<36;j++)CHECK(out[j]==777.);
 {int f[2]={1,2},par[2]={-1,0},kind[2]={0,1},order[2]={77,77},offset[2]={77,77},meta[3]={77,77,77},diag[4];double home[28]={1,0,0,0,1,0,0,0,1,0,0,0,1,1,1,0,0,0,1,0,0,0,1,0,0,0,1,2},prop[15]={2,1,-2,0,0,0,1,0,0,0,1,0,0,0,1},flat[100];for(int j=0;j<100;j++)flat[j]=777.;CHECK(vmar_dmb_build_flat(2,f,par,kind,ax,6,home,28,prop,1,flat,100,order,offset,2,meta,diag)==VMAR_DMB_PHYSICAL);for(int j=0;j<100;j++)CHECK(flat[j]==777.);CHECK(order[0]==77&&offset[1]==77&&meta[2]==77);prop[2]=2;CHECK(vmar_dmb_build_flat(2,f,par,kind,ax,6,home,28,prop,1,flat,99,order,offset,2,meta,diag)==VMAR_DMB_CAPACITY);CHECK(vmar_dmb_build_flat(2,f,par,kind,ax,6,home,28,prop,1,flat,100,order,offset,2,meta,diag)==0&&meta[1]==1&&flat[51]==2.);}
 break;
 default:return 2;
 }printf("PHY-%02d PASS\n",k);return 0;
}
