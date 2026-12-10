#include <vmar_dindifmbody/energy.h>
#include <vmar_cinestart/cinestart.h>
#include <vmar_numalg/numalg.h>
#include <math.h>
#include <stdlib.h>
#define N VMAR_DMB_MAX_BODIES
static int finite_vec(const double *x,size_t n){for(size_t i=0;i<n;i++)if(!isfinite(x[i]))return 0;return 1;}
static int dot(const double *x,const double *y,size_t n,double *out){if(!n){*out=0.;return 0;}return vmar_na_dot((vmar_na_vec){x,n,1,n},(vmar_na_vec){y,n,1,n},out);}
static vmar_dmb_status fail(vmar_dmb_inverse_detail *d,size_t i,int c,int ge,int na,vmar_dmb_status s){*d=(vmar_dmb_inverse_detail){i,SIZE_MAX,c,ge,na};return s;}
vmar_dmb_status vmar_dmb_energy(const vmar_dmb_model *m,const double *q,size_t qc,const double *v,size_t vc,const double *a,size_t ac,const double *tau,size_t tc,const double *g,size_t gc,const double *ext,size_t ec,vmar_dmb_energy_result *out,vmar_dmb_inverse_detail *d){
 if(!d)return VMAR_DMB_ARGUMENT;
 *d=(vmar_dmb_inverse_detail){SIZE_MAX,SIZE_MAX,0,0,0};
 if(!m||!out||!m->n||m->n>N||m->dim.root>=m->n||m->dim.nv>=N||m->dim.nv!=m->dim.nq||qc!=m->dim.nq||vc!=qc||ac!=qc||tc!=qc||(!q&&qc)||(!v&&vc)||(!a&&ac)||(!tau&&tc)||!g||gc!=3||(!ext&&ec)||(ec&&ec!=6*m->n))return VMAR_DMB_ARGUMENT;
 if(!finite_vec(q,qc)||!finite_vec(v,vc)||!finite_vec(a,ac)||!finite_vec(tau,tc)||!finite_vec(g,gc)||!finite_vec(ext,ec))return VMAR_DMB_NONFINITE;
 vmar_cin_motion2_state state[N];vmar_cin_second_detail cd;
 int c=vmar_cin_motion2(m->bodies,m->n,m->axes,3*m->n,m->home,m->n,q,qc,v,vc,a,ac,state,N,&cd);
 if(c)return fail(d,cd.body,c,cd.geo,cd.numalg,VMAR_DMB_CIN);
 vmar_dmb_energy_result z={0};int na=dot(tau,v,vc,&z.joint_power);
 if(na)return fail(d,SIZE_MAX,0,0,na,VMAR_DMB_NUMALG);
 for(size_t i=0;i<m->n;i++){
  const vmar_dmb_physical *p=m->physical+i;const vmar_cin_motion2_state *s=state+i;
  int ge=0;double t=0,dt=0,pot=0,pg=0,pe=0;
  if(p->properties.present){
   double mom[6],pc[3],point_motion[6];
   ge=vmar_geo_spatial_energy(p->spatial,s->velocity,&t);
   if(!ge)ge=vmar_geo_spatial_momentum(p->spatial,s->velocity,mom);
   if(!ge)ge=vmar_geo_spatial_power(s->acceleration,mom,&dt);
   if(!ge)ge=vmar_geo_se3_apply(&s->pose,p->properties.center,pc);
   if(ge)return fail(d,i,0,ge,0,VMAR_DMB_GEO);
   c=vmar_cin_point_acceleration(&s->pose,s->velocity,s->acceleration,p->properties.center,point_motion,&cd);
   if(c)return fail(d,i,c,cd.geo,cd.numalg,VMAR_DMB_CIN);
   na=dot(g,pc,3,&pot);if(!na)na=dot(g,point_motion,3,&pg);
   if(na)return fail(d,i,0,0,na,VMAR_DMB_NUMALG);
   z.kinetic+=t;z.dkinetic+=dt;z.potential-=p->properties.mass*pot;z.gravity_power+=p->properties.mass*pg;
  }
  if(ec){ge=vmar_geo_spatial_power(s->velocity,ext+6*i,&pe);if(ge)return fail(d,i,0,ge,0,VMAR_DMB_GEO);z.external_power+=pe;}
 }
 if(vc){
  vmar_dmb_operators_result *op=malloc(sizeof *op);if(!op)return VMAR_DMB_CAPACITY;
  double gz[3]={0},mv[N],work[N];
  vmar_dmb_status status=vmar_dmb_operators(m,q,qc,v,vc,gz,3,NULL,0,VMAR_DMB_CRBA,op,d);
  if(!status){na=vmar_na_gemv((vmar_na_mat){op->mass,vc,vc,vc,1,vc*vc},(vmar_na_vec){v,vc,1,vc},(vmar_na_vec_mut){mv,vc,1,vc},(vmar_na_workspace){work,vc});if(!na)na=dot(v,mv,vc,&z.kinetic_matrix);}
  free(op);if(status)return status;if(na)return fail(d,SIZE_MAX,0,0,na,VMAR_DMB_NUMALG);z.kinetic_matrix*=.5;
 }
 z.total=z.kinetic+z.potential;z.dpotential=-z.gravity_power;z.dtotal=z.dkinetic+z.dpotential;
 z.balance=z.dtotal-z.joint_power-z.external_power;
 z.balance_scaled=fabs(z.balance)/fmax(1.,fmax(fabs(z.dkinetic),fmax(fabs(z.dpotential),fmax(fabs(z.joint_power),fabs(z.external_power)))));
 z.kinetic_scaled=fabs(z.kinetic-z.kinetic_matrix)/fmax(1.,fmax(fabs(z.kinetic),fabs(z.kinetic_matrix)));
 double values[]={z.kinetic,z.kinetic_matrix,z.potential,z.total,z.dkinetic,z.dpotential,z.dtotal,z.joint_power,z.external_power,z.gravity_power,z.balance,z.balance_scaled,z.kinetic_scaled};
 if(!finite_vec(values,VMAR_DMB_ENERGY_FIELDS))return VMAR_DMB_NONFINITE;
 *out=z;return VMAR_DMB_OK;
}
