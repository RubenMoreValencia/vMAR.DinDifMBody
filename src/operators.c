#include <vmar_dindifmbody/operators.h>
#include <vmar_numalg/numalg.h>
#include <vmar_cinestart/cinestart.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#define N VMAR_DMB_MAX_BODIES
static int finite_vec(const double *x,size_t n){for(size_t i=0;i<n;i++)if(!isfinite(x[i]))return 0;return 1;}
static int add_vec(const double *x,const double *y,double *z,size_t n){double w[36];return vmar_na_add_vec((vmar_na_vec){x,n,1,n},(vmar_na_vec){y,n,1,n},(vmar_na_vec_mut){z,n,1,n},(vmar_na_workspace){w,36});}
static vmar_dmb_status fail(vmar_dmb_inverse_detail *d,size_t i,int c,int g,int na,vmar_dmb_status status){*d=(vmar_dmb_inverse_detail){i,SIZE_MAX,c,g,na};return status;}
static vmar_dmb_status composite(const vmar_dmb_model *m,const double *q,double *M,vmar_dmb_inverse_detail *d){
 double I[N][36],S[N][6]; vmar_geo_se3 edge[N]; unsigned char present[N]; size_t nv=m->dim.nv;
 for(size_t i=0;i<m->n;i++){
  present[i]=(unsigned char)m->physical[i].properties.present;memcpy(I[i],m->physical[i].spatial,sizeof I[i]);
  if(i==m->dim.root)continue;
  size_t k=m->offset[i];int ge=0;
  int c=vmar_cin_joint_pose(m->bodies[i].kind,m->axes+3*i,k==SIZE_MAX?0.:q[k],m->home+i,&edge[i],&ge);
  if(c)return fail(d,i,c,ge,0,VMAR_DMB_CIN);
  if(k!=SIZE_MAX){c=vmar_cin_joint_twist(m->bodies[i].kind,m->axes+3*i,1.,S[i]);if(c)return fail(d,i,c,0,0,VMAR_DMB_CIN);}
 }
 for(size_t j=m->n;j>1;j--){
  size_t i=m->order[j-1],p=m->bodies[i].parent,k=m->offset[i];int ge=0,na=0;
  if(!present[i])continue;
  if(k!=SIZE_MAX){
   double f[6],fp[6];ge=vmar_geo_spatial_momentum(I[i],S[i],f);
   if(!ge)ge=vmar_geo_spatial_power(S[i],f,&M[k*nv+k]);
   if(ge)return fail(d,i,0,ge,0,VMAR_DMB_GEO);
   size_t u=i;
   while(m->bodies[u].parent!=m->dim.root){
    ge=vmar_geo_spatial_force(&edge[u],f,fp);if(ge)return fail(d,u,0,ge,0,VMAR_DMB_GEO);
    memcpy(f,fp,sizeof f);u=m->bodies[u].parent;size_t l=m->offset[u];
    if(l!=SIZE_MAX){ge=vmar_geo_spatial_power(S[u],f,&M[l*nv+k]);if(ge)return fail(d,u,0,ge,0,VMAR_DMB_GEO);M[k*nv+l]=M[l*nv+k];}
   }
  }
  if(p!=m->dim.root){double x[36],z[36];ge=vmar_geo_spatial_inertia_reframe(&edge[i],I[i],x);if(ge)return fail(d,i,0,ge,0,VMAR_DMB_GEO);
   if(present[p]){na=add_vec(x,I[p],z,36);if(na)return fail(d,p,0,0,na,VMAR_DMB_NUMALG);memcpy(I[p],z,sizeof z);}else{memcpy(I[p],x,sizeof x);present[p]=1;}
  }
 }
 return VMAR_DMB_OK;
}
static vmar_dmb_status compute(const vmar_dmb_model *m,const double *q,const double *v,const double *g,const double *ext,size_t ec,vmar_dmb_mass_method method,vmar_dmb_operators_result *z,vmar_dmb_inverse_detail *d){
 size_t nv=m->dim.nv;double zero[N]={0},a[N]={0},gz[3]={0}; vmar_dmb_inverse_result r;vmar_dmb_status s;
 z->nv=nv;
 if(method==VMAR_DMB_CRBA){s=composite(m,q,z->mass,d);if(s)return s;}
 else for(size_t j=0;j<nv;j++){a[j]=1.;s=vmar_dmb_inverse(m,q,nv,zero,nv,a,nv,gz,3,NULL,0,&r,d);a[j]=0.;if(s)return s;for(size_t i=0;i<nv;i++)z->mass[i*nv+j]=r.tau[i];}
 s=vmar_dmb_inverse(m,q,nv,v,nv,zero,nv,gz,3,NULL,0,&r,d);if(s)return s;memcpy(z->b,r.tau,nv*sizeof(double));
 s=vmar_dmb_inverse(m,q,nv,zero,nv,zero,nv,g,3,NULL,0,&r,d);if(s)return s;memcpy(z->G,r.tau,nv*sizeof(double));
 for(size_t i=0;i<nv;i++)z->h[i]=z->b[i]+z->G[i];
 if(ec){s=vmar_dmb_inverse(m,q,nv,zero,nv,zero,nv,gz,3,ext,ec,&r,d);if(s)return s;for(size_t i=0;i<nv;i++)z->external[i]=-r.tau[i];}
 if(!finite_vec(z->mass,nv*nv)||!finite_vec(z->h,nv)||!finite_vec(z->external,nv))return VMAR_DMB_NONFINITE;
 return VMAR_DMB_OK;
}
vmar_dmb_status vmar_dmb_operators(const vmar_dmb_model *m,const double *q,size_t qc,const double *v,size_t vc,const double *g,size_t gc,const double *ext,size_t ec,vmar_dmb_mass_method method,vmar_dmb_operators_result *out,vmar_dmb_inverse_detail *d){
 if(!d)return VMAR_DMB_ARGUMENT;
 *d=(vmar_dmb_inverse_detail){SIZE_MAX,SIZE_MAX,0,0,0};
 if(!m||!out||!m->n||m->n>N||m->dim.root>=m->n||m->dim.nv>=N||m->dim.nv!=m->dim.nq||qc!=m->dim.nq||vc!=qc||(!q&&qc)||(!v&&vc)||!g||gc!=3||(!ext&&ec)||(ec&&ec!=6*m->n)||(method!=VMAR_DMB_CRBA&&method!=VMAR_DMB_RNEA_COLUMNS))return VMAR_DMB_ARGUMENT;
 if(!finite_vec(q,qc)||!finite_vec(v,vc)||!finite_vec(g,gc)||!finite_vec(ext,ec))return VMAR_DMB_NONFINITE;
 vmar_dmb_operators_result *z=calloc(1,sizeof *z);if(!z)return VMAR_DMB_CAPACITY;
 vmar_dmb_status s=compute(m,q,v,g,ext,ec,method,z,d);if(!s)*out=*z;free(z);return s;
}
