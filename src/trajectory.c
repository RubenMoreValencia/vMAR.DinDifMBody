#include <vmar_dindifmbody/trajectory.h>
#include <vmar/vmar.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#define N VMAR_DMB_MAX_BODIES
#define X (2*VMAR_DMB_MAX_NV+2)
static void reset(vmar_dmb_trajectory_detail *d){*d=(vmar_dmb_trajectory_detail){.dynamic={SIZE_MAX,SIZE_MAX,0,0,0},.step=SIZE_MAX,.solution=-1,.integrator_status=0};}
static int finite_vec(const double *p,size_t n){if(!p&&n)return 0;for(size_t i=0;i<n;i++)if(!isfinite(p[i]))return 0;return 1;}
static int model_ok(const vmar_dmb_model *m){return m&&m->n&&m->n<=N&&m->dim.nv<N&&m->dim.nv==m->dim.nq&&m->dim.root<m->n;}
static vmar_dmb_status solve(const vmar_dmb_model *m,const double *q,size_t qc,const double *v,size_t vc,const double *tau,size_t tc,const double *g,size_t gc,const double *ext,size_t ec,vmar_dmb_forward_method method,vmar_dmb_forward_result *r,vmar_dmb_trajectory_detail *d){
 vmar_dmb_status s=vmar_dmb_forward(m,q,qc,v,vc,tau,tc,g,gc,ext,ec,method,r,&d->dynamic);
 if(s)return s;
 d->solution=r->solution;
 return r->solution==VMAR_DMB_UNIQUE?VMAR_DMB_OK:VMAR_DMB_NO_UNIQUE;
}
vmar_dmb_status vmar_dmb_field(const vmar_dmb_model *m,const double *q,size_t qc,const double *v,size_t vc,const double *tau,size_t tc,const double *g,size_t gc,const double *ext,size_t ec,vmar_dmb_forward_method method,double *dx,size_t dc,vmar_dmb_trajectory_detail *d){
 if(!d)return VMAR_DMB_ARGUMENT;
 reset(d);
 if(!model_ok(m)||(!dx&&m->dim.nv))return VMAR_DMB_ARGUMENT;
 size_t nv=m->dim.nv;if(dc<2*nv)return VMAR_DMB_CAPACITY;
 vmar_dmb_forward_result r;vmar_dmb_status s=solve(m,q,qc,v,vc,tau,tc,g,gc,ext,ec,method,&r,d);if(s)return s;
 if(nv){memcpy(dx,v,nv*sizeof(double));memcpy(dx+nv,r.a,nv*sizeof(double));}return VMAR_DMB_OK;
}
typedef struct {const vmar_dmb_model *m;const double *tau,*g,*ext;size_t ec;vmar_dmb_forward_method method;vmar_dmb_trajectory_detail *d;vmar_dmb_status status;} context;
static vmar_dmb_status observe(context *c,const double *x,vmar_dmb_forward_result *r,vmar_dmb_energy_result *e){
 size_t n=c->m->dim.nv;
 vmar_dmb_status s=solve(c->m,x,n,x+n,n,c->tau,n,c->g,3,c->ext,c->ec,c->method,r,c->d);if(s)return s;
 return vmar_dmb_energy(c->m,x,n,x+n,n,r->a,n,c->tau,n,c->g,3,c->ext,c->ec,e,&c->d->dynamic);
}
static vmar_status field(double t,const double *x,size_t dim,double *dx,void *ptr){
 (void)t;context *c=ptr;size_t n=c->m->dim.nv;
 if(dim!=2*n+2)return VMAR_ERR_DIMENSION;
 vmar_dmb_forward_result r;vmar_dmb_energy_result e;c->status=observe(c,x,&r,&e);if(c->status)return VMAR_ERR_FIELD;
 if(n){memcpy(dx,x+n,n*sizeof(double));memcpy(dx+n,r.a,n*sizeof(double));}
 dx[2*n]=e.joint_power;dx[2*n+1]=e.external_power;return VMAR_OK;
}
static vmar_dmb_status report(context *c,double time,const double *x,double *row,double *e0,int first){
 size_t n=c->m->dim.nv;vmar_dmb_forward_result r;vmar_dmb_energy_result e;vmar_dmb_status s=observe(c,x,&r,&e);if(s)return s;
 row[0]=time;if(n){memcpy(row+1,x,2*n*sizeof(double));memcpy(row+1+2*n,r.a,n*sizeof(double));}
 if(first)*e0=e.total;
 double wj=x[2*n],we=x[2*n+1],delta=e.total-*e0,res=delta-wj-we;
 double sc=fabs(res)/fmax(1.,fmax(fabs(delta),fmax(fabs(wj),fabs(we))));
 const double fields[]={e.kinetic,e.kinetic_matrix,e.potential,e.total,e.dkinetic,e.dpotential,e.dtotal,e.joint_power,e.external_power,e.gravity_power,e.balance,e.balance_scaled,e.kinetic_scaled,wj,we,res,sc};
 if(!finite_vec(fields,17))return VMAR_DMB_NONFINITE;
 memcpy(row+1+3*n,fields,sizeof fields);return VMAR_DMB_OK;
}
vmar_dmb_status vmar_dmb_trajectory(const vmar_dmb_model *m,const double *q,size_t qc,const double *v,size_t vc,const double *tau,size_t tc,const double *g,size_t gc,const double *ext,size_t ec,double t0,double h,size_t steps,vmar_dmb_forward_method method,vmar_dmb_integrator integrator,double *out,size_t oc,vmar_dmb_trajectory_detail *d){
 if(!d)return VMAR_DMB_ARGUMENT;
 reset(d);
 if(!model_ok(m)||!out||!steps||!isfinite(t0)||!isfinite(h)||h<=0||gc!=3||!g||(!q&&qc)||(!v&&vc)||(!tau&&tc)||(!ext&&ec)||(method!=VMAR_DMB_FORWARD_ABA&&method!=VMAR_DMB_FORWARD_CRBA)||(integrator!=VMAR_DMB_EULER&&integrator!=VMAR_DMB_RK4))return VMAR_DMB_ARGUMENT;
 if(steps>VMAR_DMB_MAX_STEPS)return VMAR_DMB_CAPACITY;
 size_t n=m->dim.nv,ne=6*m->n,width=18+3*n,count=(steps+1)*width,dim=2*n+2;
 if(qc!=n||vc!=n||(tc!=n&&tc!=steps*n)||(ec&&ec!=ne&&ec!=steps*ne))return VMAR_DMB_ARGUMENT;
 if(oc<count)return VMAR_DMB_CAPACITY;
 if(!finite_vec(q,qc)||!finite_vec(v,vc)||!finite_vec(tau,tc)||!finite_vec(g,gc)||!finite_vec(ext,ec))return VMAR_DMB_NONFINITE;
 if(!isfinite(t0+steps*h)||t0+h<=t0)return VMAR_DMB_ARGUMENT;
 double *rows=malloc(count*sizeof(double));if(!rows)return VMAR_DMB_CAPACITY;
 double x[X]={0},work[5*X],e0=0.;if(n){memcpy(x,q,n*sizeof(double));memcpy(x+n,v,n*sizeof(double));}
 context c={m,tau,g,ext,ec?ne:0,method,d,VMAR_DMB_OK};d->step=0;
 vmar_dmb_status s=report(&c,t0,x,rows,&e0,1);
 for(size_t i=0;!s&&i<steps;i++){
  d->step=i;c.tau=n?tau+(tc==n?0:i*n):tau;c.ext=ec?ext+(ec==ne?0:i*ne):NULL;
  double t=t0+i*h,tn=t0+(i+1)*h,dt=tn-t;
  if(!isfinite(dt)||dt<=0){s=VMAR_DMB_ARGUMENT;break;}
  c.status=VMAR_DMB_OK;
  vmar_status vs=vmar_step((vmar_integrator)integrator,t,dt,field,&c,x,dim,work,5*X,x);
  d->integrator_status=vs;
  if(vs){s=c.status?c.status:VMAR_DMB_NONFINITE;break;}
  s=report(&c,tn,x,rows+(i+1)*width,&e0,0);
 }
 if(!s)memcpy(out,rows,count*sizeof(double));
 free(rows);return s;
}
