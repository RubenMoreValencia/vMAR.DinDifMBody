#include <vmar_dindifmbody/inverse.h>
#include <vmar_cinestart/cinestart.h>
#include <vmar_numalg/numalg.h>
#include <math.h>
#include <string.h>
#define N VMAR_DMB_MAX_BODIES
static int finite_values(const double *x,size_t n){for(size_t j=0;j<n;j++)if(!isfinite(x[j]))return 0;return 1;}
static vmar_na_status axpy(double k,const double *x,const double *y,double *z){double w[6];return vmar_na_axpy(k,(vmar_na_vec){x,6,1,6},(vmar_na_vec){y,6,1,6},(vmar_na_vec_mut){z,6,1,6},(vmar_na_workspace){w,6});}
static vmar_dmb_status fail(vmar_dmb_inverse_detail *d,size_t i,int c,int g,int na,vmar_dmb_status status){*d=(vmar_dmb_inverse_detail){i,SIZE_MAX,c,g,na};return status;}
vmar_dmb_status vmar_dmb_inverse(const vmar_dmb_model *m,const double *q,size_t qc,const double *v,size_t vc,const double *a,size_t ac,const double *g,size_t gc,const double *ext,size_t ec,vmar_dmb_inverse_result *out,vmar_dmb_inverse_detail *d){
 if(!d)return VMAR_DMB_ARGUMENT;
 *d=(vmar_dmb_inverse_detail){SIZE_MAX,SIZE_MAX,0,0,0};
 if(!m||!out||!m->n||m->n>N||m->dim.root>=m->n||m->dim.nv>=N||m->dim.nv!=m->dim.nq||!g||gc!=3||(!q&&qc)||(!v&&vc)||(!a&&ac)||(!ext&&ec))return VMAR_DMB_ARGUMENT;
 if(qc!=m->dim.nq||vc!=qc||ac!=qc||(ec!=0&&ec!=6*m->n))return VMAR_DMB_ARGUMENT;
 if(!finite_values(q,qc)||!finite_values(v,vc)||!finite_values(a,ac)||!finite_values(g,3)||!finite_values(ext,ec))return VMAR_DMB_NONFINITE;
 vmar_cin_motion2_state state[N];vmar_cin_second_detail cd;
 int c=vmar_cin_motion2(m->bodies,m->n,m->axes,3*m->n,m->home,m->n,q,qc,v,vc,a,ac,state,N,&cd);
 if(c)return fail(d,cd.body,c,cd.geo,cd.numalg,VMAR_DMB_CIN);
 vmar_dmb_inverse_result z={.n=m->n,.nv=m->dim.nv};
 double gravity[6]={0,0,0,g[0],g[1],g[2]};
 for(size_t i=0;i<m->n;i++){
  double *f=z.wrench+6*i;int ge=0,na=0;
  if(m->physical[i].properties.present){
   vmar_geo_se3 inv; double gl[6],acc[6],mom[6],inertial[6],bias[6];
   ge=vmar_geo_se3_inverse(&state[i].pose,&inv);
   if(!ge)ge=vmar_geo_spatial_motion(&inv,gravity,gl);
   if(ge)return fail(d,i,0,ge,0,VMAR_DMB_GEO);
   na=axpy(-1.,gl,state[i].acceleration,acc);
   if(na)return fail(d,i,0,0,na,VMAR_DMB_NUMALG);
   ge=vmar_geo_spatial_momentum(m->physical[i].spatial,state[i].velocity,mom);
   if(!ge)ge=vmar_geo_spatial_momentum(m->physical[i].spatial,acc,inertial);
   if(!ge)ge=vmar_geo_spatial_cross_force(state[i].velocity,mom,bias);
   if(ge)return fail(d,i,0,ge,0,VMAR_DMB_GEO);
   na=axpy(1.,bias,inertial,f);
   if(na)return fail(d,i,0,0,na,VMAR_DMB_NUMALG);
  }
  if(ec){double tmp[6];na=axpy(-1.,ext+6*i,f,tmp);if(na)return fail(d,i,0,0,na,VMAR_DMB_NUMALG);memcpy(f,tmp,sizeof tmp);}
 }
 for(size_t j=m->n;j>1;j--){
  size_t i=m->order[j-1],p=m->bodies[i].parent,k=m->offset[i];
  double *f=z.wrench+6*i;int ge=0,na=0;
  if(k!=SIZE_MAX){double s[6];c=vmar_cin_joint_twist(m->bodies[i].kind,m->axes+3*i,1.,s);if(c)return fail(d,i,c,0,0,VMAR_DMB_CIN);ge=vmar_geo_spatial_power(s,f,z.tau+k);if(ge)return fail(d,i,0,ge,0,VMAR_DMB_GEO);}
  vmar_geo_se3 edge;double fp[6],tmp[6];
  c=vmar_cin_joint_pose(m->bodies[i].kind,m->axes+3*i,k==SIZE_MAX?0.:q[k],m->home+i,&edge,&ge);
  if(c)return fail(d,i,c,ge,0,VMAR_DMB_CIN);
  ge=vmar_geo_spatial_force(&edge,f,fp);if(ge)return fail(d,i,0,ge,0,VMAR_DMB_GEO);
  na=axpy(1.,fp,z.wrench+6*p,tmp);if(na)return fail(d,i,0,0,na,VMAR_DMB_NUMALG);
  memcpy(z.wrench+6*p,tmp,sizeof tmp);
 }
 if(!finite_values(z.tau,z.nv)||!finite_values(z.wrench,6*z.n))return VMAR_DMB_NONFINITE;
 *out=z;return VMAR_DMB_OK;
}
