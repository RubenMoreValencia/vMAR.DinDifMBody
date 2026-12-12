#include <vmar_dindifmbody/trajectory.h>
#include <vmar_dindifmbody/energy.h>
#include <vmar_dindifmbody/forward.h>
#include <vmar_dindifmbody/operators.h>
#include <math.h>
#include <string.h>
#include <limits.h>
int vmar_dmb_abi(void){return VMAR_DMB_ABI;}
static size_t locate(const vmar_dmb_model *m,uint32_t f){for(size_t i=0;i<m->n;i++)if(m->bodies[i].frame==f)return i;return SIZE_MAX;}
static int zero_properties(const vmar_dmb_properties *p){if(p->mass!=0.)return 0;for(int j=0;j<3;j++)if(p->center[j]!=0.)return 0;for(int j=0;j<9;j++)if(p->central[j]!=0.)return 0;return 1;}
vmar_dmb_status vmar_dmb_build(const vmar_cin_body *b,size_t n,const double *axes,size_t ac,const vmar_geo_se3 *home,size_t hc,const vmar_dmb_properties *p,size_t pc,vmar_dmb_model *out,vmar_dmb_detail *d){
 if(!d)return VMAR_DMB_ARGUMENT;
 *d=(vmar_dmb_detail){SIZE_MAX,SIZE_MAX,0,0};
 if(!b||!axes||!home||!out||!n||(!p&&pc))return VMAR_DMB_ARGUMENT;
 if(n>VMAR_DMB_MAX_BODIES||pc>n)return VMAR_DMB_CAPACITY;
 if(ac!=3*n||hc!=n)return VMAR_DMB_ARGUMENT;
 vmar_dmb_model z={0}; z.n=n;
 d->cin=vmar_cin_topology(b,n,z.order,z.offset,n,&z.dim);
 if(d->cin)return VMAR_DMB_CIN;
 double q[VMAR_DMB_MAX_BODIES]={0}; vmar_geo_se3 poses[VMAR_DMB_MAX_BODIES]; vmar_cin_fk_detail fk;
 d->cin=vmar_cin_fk(b,n,axes,ac,home,hc,z.dim.nq?q:NULL,z.dim.nq,poses,n,&fk);
 if(d->cin){d->body=fk.body;d->geo=fk.geo;return VMAR_DMB_CIN;}
 memcpy(z.bodies,b,n*sizeof *b);memcpy(z.axes,axes,ac*sizeof *axes);memcpy(z.home,home,hc*sizeof *home);
 unsigned char seen[VMAR_DMB_MAX_BODIES]={0};
 for(size_t i=0;i<n;i++)z.physical[i].properties.frame=b[i].frame;
 for(size_t j=0;j<pc;j++){
  size_t i=locate(&z,p[j].frame);d->body=i;d->entry=j;
  if(i==SIZE_MAX||seen[i])return VMAR_DMB_ASSOCIATION;
  seen[i]=1;
  if(p[j].present==0){if(b[i].kind!=VMAR_CIN_FIXED||!zero_properties(p+j))return VMAR_DMB_REFERENCE;}
  else if(p[j].present==1){
   d->geo=vmar_geo_spatial_inertia(p[j].mass,p[j].center,p[j].central,z.physical[i].spatial);
   if(d->geo)return VMAR_DMB_PHYSICAL;
   d->geo=vmar_geo_spatial_inertia_check(z.physical[i].spatial);
   if(d->geo)return VMAR_DMB_GEO;
  }else return VMAR_DMB_ARGUMENT;
  z.physical[i].properties=p[j];
 }
 d->entry=SIZE_MAX;
 for(size_t i=0;i<n;i++)if(i!=z.dim.root&&!seen[i]){d->body=i;return VMAR_DMB_ASSOCIATION;}
 *out=z;*d=(vmar_dmb_detail){SIZE_MAX,SIZE_MAX,0,0};return VMAR_DMB_OK;
}
vmar_dmb_status vmar_dmb_get(const vmar_dmb_model *m,uint32_t f,vmar_dmb_physical *out){if(!m||!out||!m->n||m->n>VMAR_DMB_MAX_BODIES)return VMAR_DMB_ARGUMENT;size_t i=locate(m,f);if(i==SIZE_MAX)return VMAR_DMB_ASSOCIATION;*out=m->physical[i];return VMAR_DMB_OK;}
vmar_dmb_status vmar_dmb_reframe(const vmar_dmb_model *m,uint32_t f,const vmar_geo_se3 *t,double *out,size_t oc,vmar_dmb_detail *d){
 if(!d)return VMAR_DMB_ARGUMENT;
 *d=(vmar_dmb_detail){SIZE_MAX,SIZE_MAX,0,0};
 if(!m||!t||!out||!m->n||m->n>VMAR_DMB_MAX_BODIES)return VMAR_DMB_ARGUMENT;
 if(oc<36)return VMAR_DMB_CAPACITY;
 size_t i=locate(m,f);d->body=i;if(i==SIZE_MAX)return VMAR_DMB_ASSOCIATION;
 if(t->from_frame!=f||!t->to_frame)return VMAR_DMB_ASSOCIATION;
 if(!m->physical[i].properties.present)return VMAR_DMB_REFERENCE;
 d->geo=vmar_geo_spatial_inertia_reframe(t,m->physical[i].spatial,out);if(d->geo)return VMAR_DMB_GEO;
 d->body=SIZE_MAX;return VMAR_DMB_OK;
}
static int frame_double(double x){return isfinite(x)&&x>=1.&&x<=4294967295.&&trunc(x)==x;}
static int decode_model(int n,const int *frames,const int *parents,const int *kinds,const double *axes,int ac,const double *home,int hc,const double *props,int pc,vmar_dmb_model *model,int diag[4]){
 if(!diag)return VMAR_DMB_ARGUMENT;
 diag[0]=diag[1]=-1;diag[2]=diag[3]=0;
 if(n<=0||pc<0||!frames||!parents||!kinds||!axes||!home||(!props&&pc)||!model)return VMAR_DMB_ARGUMENT;
 if(n>(int)VMAR_DMB_MAX_BODIES||pc>n)return VMAR_DMB_CAPACITY;
 if(ac!=3*n||hc!=14*n)return VMAR_DMB_ARGUMENT;
 vmar_cin_body b[VMAR_DMB_MAX_BODIES]; vmar_geo_se3 h[VMAR_DMB_MAX_BODIES];vmar_dmb_properties p[VMAR_DMB_MAX_BODIES];
 for(int i=0;i<n;i++){const double *x=home+14*i;if(frames[i]<=0||parents[i]<-1||kinds[i]<0||kinds[i]>2||!frame_double(x[12])||!frame_double(x[13])){diag[0]=i;return VMAR_DMB_ARGUMENT;}b[i]=(vmar_cin_body){(uint32_t)frames[i],parents[i]==-1?SIZE_MAX:(size_t)parents[i],(vmar_cin_kind)kinds[i]};memcpy(h[i].rotation.data,x,9*sizeof(double));memcpy(h[i].translation,x+9,3*sizeof(double));h[i].to_frame=(uint32_t)x[12];h[i].from_frame=(uint32_t)x[13];}
 for(int j=0;j<pc;j++){const double *x=props+15*j;if(!frame_double(x[0])||(x[1]!=0.&&x[1]!=1.)){diag[1]=j;return VMAR_DMB_ARGUMENT;}p[j].frame=(uint32_t)x[0];p[j].present=(int)x[1];p[j].mass=x[2];memcpy(p[j].center,x+3,3*sizeof(double));memcpy(p[j].central,x+6,9*sizeof(double));}
 vmar_dmb_detail d;int s=vmar_dmb_build(b,(size_t)n,axes,(size_t)ac,h,(size_t)n,p,(size_t)pc,model,&d);
 diag[0]=d.body==SIZE_MAX?-1:(int)d.body;diag[1]=d.entry==SIZE_MAX?-1:(int)d.entry;diag[2]=d.cin;diag[3]=d.geo;return s;
}
int vmar_dmb_build_flat(int n,const int *frames,const int *parents,const int *kinds,const double *axes,int ac,const double *home,int hc,const double *props,int pc,double *out,int oc,int *order,int *offset,int cap,int meta[3],int diag[4]){
 if(!diag)return VMAR_DMB_ARGUMENT;
 diag[0]=diag[1]=-1;diag[2]=diag[3]=0;
 if(n<=0||pc<0||!frames||!parents||!kinds||!axes||!home||(!props&&pc)||!out||!order||!offset||!meta)return VMAR_DMB_ARGUMENT;
 if(n>(int)VMAR_DMB_MAX_BODIES||pc>n||oc<50*n||cap<n)return VMAR_DMB_CAPACITY;
 vmar_dmb_model m;int s=decode_model(n,frames,parents,kinds,axes,ac,home,hc,props,pc,&m,diag);if(s)return s;
 for(int i=0;i<n;i++){double *x=out+50*i;const vmar_dmb_physical *v=m.physical+i;x[0]=v->properties.present;x[1]=v->properties.mass;memcpy(x+2,v->properties.center,3*sizeof(double));memcpy(x+5,v->properties.central,9*sizeof(double));memcpy(x+14,v->spatial,36*sizeof(double));order[i]=(int)m.order[i];offset[i]=m.offset[i]==SIZE_MAX?-1:(int)m.offset[i];}
 meta[0]=(int)m.dim.root;meta[1]=(int)m.dim.nq;meta[2]=(int)m.dim.nv;return 0;
}

int vmar_dmb_inverse_flat(int n,const int *frames,const int *parents,const int *kinds,const double *axes,int axes_c,const double *home,int hc,const double *props,int pc,const double *q,int qc,const double *v,int vc,const double *a,int ac,const double *g,int gc,const double *ext,int ec,double *tau,int tc,double *wrench,int wc,int diag[5]){
 if(!diag)return VMAR_DMB_ARGUMENT;
 diag[0]=diag[1]=-1;diag[2]=diag[3]=diag[4]=0;
 if(n<=0||qc<0||vc<0||ac<0||gc<0||ec<0||tc<0||wc<0||(!tau&&tc)||!wrench)return VMAR_DMB_ARGUMENT;
 if(n>(int)VMAR_DMB_MAX_BODIES||wc<6*n)return VMAR_DMB_CAPACITY;
 vmar_dmb_model m;int s=decode_model(n,frames,parents,kinds,axes,axes_c,home,hc,props,pc,&m,diag);if(s)return s;
 if((size_t)tc<m.dim.nv||(!tau&&m.dim.nv))return VMAR_DMB_CAPACITY;
 vmar_dmb_inverse_result r;vmar_dmb_inverse_detail d;
 s=vmar_dmb_inverse(&m,q,(size_t)qc,v,(size_t)vc,a,(size_t)ac,g,(size_t)gc,ext,(size_t)ec,&r,&d);
 diag[0]=d.body==SIZE_MAX?-1:(int)d.body;diag[1]=d.entry==SIZE_MAX?-1:(int)d.entry;diag[2]=d.cin;diag[3]=d.geo;diag[4]=d.numalg;
 if(s)return s;
 if(r.nv)memcpy(tau,r.tau,r.nv*sizeof(double));
 memcpy(wrench,r.wrench,6*r.n*sizeof(double));return 0;
}

int vmar_dmb_operators_flat(int n,const int *frames,const int *parents,const int *kinds,const double *axes,int ac,const double *home,int hc,const double *props,int pc,const double *q,int qc,const double *v,int vc,const double *g,int gc,const double *ext,int ec,int method,double *out,int oc,int diag[5]){
 if(!diag)return VMAR_DMB_ARGUMENT;
 diag[0]=diag[1]=-1;diag[2]=diag[3]=diag[4]=0;
 if(n<=0||qc<0||vc<0||gc<0||ec<0||oc<0||(!out&&oc))return VMAR_DMB_ARGUMENT;
 vmar_dmb_model m;int s=decode_model(n,frames,parents,kinds,axes,ac,home,hc,props,pc,&m,diag);if(s)return s;
 size_t nv=m.dim.nv,mm=nv*nv;if((size_t)oc<mm+4*nv||(!out&&nv))return VMAR_DMB_CAPACITY;
 vmar_dmb_operators_result r;vmar_dmb_inverse_detail d;
 s=vmar_dmb_operators(&m,q,(size_t)qc,v,(size_t)vc,g,(size_t)gc,ext,(size_t)ec,(vmar_dmb_mass_method)method,&r,&d);
 diag[0]=d.body==SIZE_MAX?-1:(int)d.body;diag[1]=d.entry==SIZE_MAX?-1:(int)d.entry;diag[2]=d.cin;diag[3]=d.geo;diag[4]=d.numalg;
 if(s)return s;
 if(nv){memcpy(out,r.mass,mm*sizeof(double));memcpy(out+mm,r.b,nv*sizeof(double));memcpy(out+mm+nv,r.G,nv*sizeof(double));memcpy(out+mm+2*nv,r.h,nv*sizeof(double));memcpy(out+mm+3*nv,r.external,nv*sizeof(double));}return 0;
}

int vmar_dmb_forward_flat(int n,const int *frames,const int *parents,const int *kinds,const double *axes,int ac,const double *home,int hc,const double *props,int pc,const double *q,int qc,const double *v,int vc,const double *tau,int tc,const double *g,int gc,const double *ext,int ec,int method,double *out,int oc,int diag[5]){
 if(!diag)return VMAR_DMB_ARGUMENT;
 diag[0]=diag[1]=-1;diag[2]=diag[3]=diag[4]=0;
 if(n<=0||qc<0||vc<0||tc<0||gc<0||ec<0||oc<0||!out)return VMAR_DMB_ARGUMENT;
 vmar_dmb_model m;int s=decode_model(n,frames,parents,kinds,axes,ac,home,hc,props,pc,&m,diag);if(s)return s;
 size_t nv=m.dim.nv;if((size_t)oc<nv+5)return VMAR_DMB_CAPACITY;
 vmar_dmb_forward_result r;vmar_dmb_inverse_detail d;
 s=vmar_dmb_forward(&m,q,(size_t)qc,v,(size_t)vc,tau,(size_t)tc,g,(size_t)gc,ext,(size_t)ec,(vmar_dmb_forward_method)method,&r,&d);
 diag[0]=d.body==SIZE_MAX?-1:(int)d.body;diag[1]=d.entry==SIZE_MAX?-1:(int)d.entry;diag[2]=d.cin;diag[3]=d.geo;diag[4]=d.numalg;
 if(s)return s;
 if(nv)memcpy(out,r.a,nv*sizeof(double));
 out[nv]=r.solution;out[nv+1]=(double)r.rank;out[nv+2]=r.min_pivot;out[nv+3]=r.residual;out[nv+4]=r.compatibility;return 0;
}

int vmar_dmb_energy_flat(int n,const int *frames,const int *parents,const int *kinds,const double *axes,int axes_c,const double *home,int hc,const double *props,int pc,const double *q,int qc,const double *v,int vc,const double *a,int ac,const double *tau,int tc,const double *g,int gc,const double *ext,int ec,double *out,int oc,int diag[5]){
 if(!diag)return VMAR_DMB_ARGUMENT;
 diag[0]=diag[1]=-1;diag[2]=diag[3]=diag[4]=0;
 if(n<=0||qc<0||vc<0||ac<0||tc<0||gc<0||ec<0||oc<0||!out)return VMAR_DMB_ARGUMENT;
 if(oc<VMAR_DMB_ENERGY_FIELDS)return VMAR_DMB_CAPACITY;
 vmar_dmb_model m;int s=decode_model(n,frames,parents,kinds,axes,axes_c,home,hc,props,pc,&m,diag);if(s)return s;
 vmar_dmb_energy_result r;vmar_dmb_inverse_detail d;
 s=vmar_dmb_energy(&m,q,(size_t)qc,v,(size_t)vc,a,(size_t)ac,tau,(size_t)tc,g,(size_t)gc,ext,(size_t)ec,&r,&d);
 diag[0]=d.body==SIZE_MAX?-1:(int)d.body;diag[1]=d.entry==SIZE_MAX?-1:(int)d.entry;diag[2]=d.cin;diag[3]=d.geo;diag[4]=d.numalg;if(s)return s;
 const double vals[]={r.kinetic,r.kinetic_matrix,r.potential,r.total,r.dkinetic,r.dpotential,r.dtotal,r.joint_power,r.external_power,r.gravity_power,r.balance,r.balance_scaled,r.kinetic_scaled};memcpy(out,vals,sizeof vals);return 0;
}

int vmar_dmb_trajectory_flat(int n,const int *frames,const int *parents,const int *kinds,const double *axes,int axes_c,const double *home,int hc,const double *props,int pc,const double *q,int qc,const double *v,int vc,const double *tau,int tc,const double *g,int gc,const double *ext,int ec,double t0,double h,int steps,int method,int integrator,double *out,int oc,int diag[8]){
 if(!diag)return VMAR_DMB_ARGUMENT;
 diag[0]=diag[1]=diag[5]=diag[6]=-1;diag[2]=diag[3]=diag[4]=diag[7]=0;
 if(qc<0||vc<0||tc<0||gc<0||ec<0||steps<=0||oc<0)return VMAR_DMB_ARGUMENT;
 vmar_dmb_model m;int s=decode_model(n,frames,parents,kinds,axes,axes_c,home,hc,props,pc,&m,diag);if(s)return s;
 vmar_dmb_trajectory_detail d;
 s=vmar_dmb_trajectory(&m,q,(size_t)qc,v,(size_t)vc,tau,(size_t)tc,g,(size_t)gc,ext,(size_t)ec,t0,h,(size_t)steps,(vmar_dmb_forward_method)method,(vmar_dmb_integrator)integrator,out,(size_t)oc,&d);
 diag[0]=d.dynamic.body==SIZE_MAX?-1:(int)d.dynamic.body;diag[1]=d.dynamic.entry==SIZE_MAX?-1:(int)d.dynamic.entry;diag[2]=d.dynamic.cin;diag[3]=d.dynamic.geo;diag[4]=d.dynamic.numalg;diag[5]=d.step==SIZE_MAX?-1:(int)d.step;diag[6]=d.solution;diag[7]=d.integrator_status;return s;
}

int vmar_dmb_trajectory_provider_flat(int n,const int *frames,const int *parents,const int *kinds,const double *axes,int axes_c,const double *home,int hc,const double *props,int pc,const double *q,int qc,const double *v,int vc,const double *g,int gc,double t0,double h,int steps,int method,int integrator,vmar_dmb_effort_provider provider,void *context,double *out,int oc,int diag[8],size_t *provider_calls,int *provider_status){
 if(!diag||!provider_calls||!provider_status)return VMAR_DMB_ARGUMENT;
 diag[0]=diag[1]=diag[5]=diag[6]=-1;diag[2]=diag[3]=diag[4]=diag[7]=0;*provider_calls=0;*provider_status=0;
 if(qc<0||vc<0||gc<0||steps<=0||oc<0||!provider)return VMAR_DMB_ARGUMENT;
 vmar_dmb_model m;int s=decode_model(n,frames,parents,kinds,axes,axes_c,home,hc,props,pc,&m,diag);if(s)return s;
 vmar_dmb_provider_detail d;
 s=vmar_dmb_trajectory_provider(&m,q,(size_t)qc,v,(size_t)vc,g,(size_t)gc,t0,h,(size_t)steps,(vmar_dmb_forward_method)method,(vmar_dmb_integrator)integrator,provider,context,out,(size_t)oc,&d);
 diag[0]=d.trajectory.dynamic.body==SIZE_MAX?-1:(int)d.trajectory.dynamic.body;diag[1]=d.trajectory.dynamic.entry==SIZE_MAX?-1:(int)d.trajectory.dynamic.entry;diag[2]=d.trajectory.dynamic.cin;diag[3]=d.trajectory.dynamic.geo;diag[4]=d.trajectory.dynamic.numalg;diag[5]=d.trajectory.step==SIZE_MAX?-1:(int)d.trajectory.step;diag[6]=d.trajectory.solution;diag[7]=d.trajectory.integrator_status;*provider_calls=d.provider_calls;*provider_status=d.provider_status;return s;
}
