#include <vmar_dindifmbody/forward.h>
#include <vmar_numalg/numalg.h>
#include <vmar_cinestart/cinestart.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#define N VMAR_DMB_MAX_BODIES
#define TOL 1e-12
#define RES_TOL 2e-10
static int finite_vec(const double*x,size_t n){for(size_t i=0;i<n;i++)if(!isfinite(x[i]))return 0;return 1;}
static vmar_na_mat mat(const double*x,size_t n,size_t p){return (vmar_na_mat){x,n,p,p,1,n*p};}
static vmar_na_mat_mut mut(double*x,size_t n,size_t p){return (vmar_na_mat_mut){x,n,p,p,1,n*p};}
static vmar_na_vec vec(const double*x,size_t n){return (vmar_na_vec){x,n,1,n};}
static vmar_na_vec_mut vm(double*x,size_t n){return (vmar_na_vec_mut){x,n,1,n};}
static int axpy(double k,const double*x,const double*y,double*z,size_t n){double w[36];return vmar_na_axpy(k,vec(x,n),vec(y,n),vm(z,n),(vmar_na_workspace){w,36});}
static int mv(const double*A,const double*x,double*y){double w[6];return vmar_na_gemv(mat(A,6,6),vec(x,6),vm(y,6),(vmar_na_workspace){w,6});}
static vmar_dmb_status fail(vmar_dmb_inverse_detail*d,size_t i,int c,int g,int na,vmar_dmb_status s){*d=(vmar_dmb_inverse_detail){i,SIZE_MAX,c,g,na};return s;}
/* Diagonal equilibration B = D^-1 M D^-1; QR projection only classifies. */
static vmar_dmb_status dense(const vmar_dmb_model*m,const double*q,const double*v,const double*t,const double*g,const double*ext,size_t ec,vmar_dmb_forward_result*z,vmar_dmb_inverse_detail*d,int classify_only){
 size_t n=m->dim.nv,nn=n*n,wd,wi; int na=0;vmar_dmb_status s=VMAR_DMB_OK;
 vmar_dmb_operators_result*o=malloc(sizeof *o); if(!o)return VMAR_DMB_CAPACITY;
 s=vmar_dmb_operators(m,q,n,v,n,g,3,ext,ec,VMAR_DMB_CRBA,o,d);if(s){free(o);return s;}
 na=vmar_nab_workspace_required(n,n,1,&wd,&wi);if(na){free(o);return fail(d,SIZE_MAX,0,0,na,VMAR_DMB_NUMALG);}
 double *buf=calloc(2*nn+wd+5*n,sizeof(double));size_t *ib=calloc(wi+n,sizeof(size_t));
 if(!buf||!ib){free(buf);free(ib);free(o);return VMAR_DMB_CAPACITY;}
 double *B=buf,*L=B+nn,*w=L+nn,*scale=w+wd,*rhs=scale+n,*x=rhs+n,*qt=x+n,*proj=qt+n;
 vmar_na_work work={{w,wd},ib,wi};size_t *perm=ib+wi;
 for(size_t i=0;i<n;i++){double di=o->mass[i*n+i];if(di<0){z->solution=VMAR_DMB_UNRESOLVED;goto done;}scale[i]=di>0?sqrt(di):1.;rhs[i]=(t[i]+o->external[i]-o->h[i])/scale[i];}
 for(size_t i=0;i<n;i++)for(size_t j=i;j<n;j++){double u=(o->mass[i*n+j]/scale[i])/scale[j]; B[i*n+j]=B[j*n+i]=u;}
 if(!finite_vec(B,nn)||!finite_vec(rhs,n)){s=VMAR_DMB_NONFINITE;goto done;}
 na=vmar_nab_cholesky(mat(B,n,n),mut(L,n,n),work);z->min_pivot=1.;
 if(!na){for(size_t i=0;i<n;i++)z->min_pivot=fmin(z->min_pivot,L[i*n+i]*L[i*n+i]);
  if(z->min_pivot>TOL){z->rank=n;if(classify_only){z->solution=VMAR_DMB_UNRESOLVED;goto done;}
   na=vmar_nab_cholesky_solve(mat(L,n,n),mat(rhs,n,1),mut(x,n,1),work);if(na)goto error;
   for(size_t i=0;i<n;i++)z->a[i]=x[i]/scale[i];
   goto done;}}
 else if(na!=VMAR_NA_ERR_NOT_POSDEF)goto error;
 z->min_pivot=0.;
 na=vmar_nab_qrcp(mat(B,n,n),mut(L,n,n),vm(qt,n),(vmar_na_perm_mut){perm,n,n},work);if(na)goto error;
 vmar_na_rank_info rank;vmar_na_rank_policy policy={TOL,TOL};
 na=vmar_nab_qr_rank(mat(L,n,n),policy,&rank);if(na)goto error;
 z->rank=rank.rank;
 if(rank.rank==n){z->solution=VMAR_DMB_UNRESOLVED;goto done;}
 if(rank.rank){
  /* First r pivoted QR columns have full numerical rank. */
  na=vmar_nab_project((vmar_na_mat){L,n,rank.rank,n,1,nn},vec(qt,rank.rank),policy,mat(rhs,n,1),mut(proj,n,1),work);if(na)goto error;
 }
 {double r=0.,den=1.;for(size_t i=0;i<n;i++){r=fmax(r,fabs(rhs[i]-proj[i]));den=fmax(den,fabs(rhs[i]));}z->compatibility=r/den;z->solution=z->compatibility<=RES_TOL?VMAR_DMB_NONUNIQUE:VMAR_DMB_INCOMPATIBLE;}
 goto done;
error:s=fail(d,SIZE_MAX,0,0,na,VMAR_DMB_NUMALG);
done: free(buf);free(ib);free(o);return s;
}
/* Articulated inertia is a general symmetric form; use dual spatial maps,
 * not rigid-body inertia validation. */
static int congruence(const vmar_geo_se3*edge,const vmar_geo_se3*inv,const double*A,double*out,int*na){
 for(size_t j=0;j<6;j++){double e[6]={0},x[6],y[6],f[6];e[j]=1.;int ge=vmar_geo_spatial_motion(inv,e,x);if(ge)return ge;*na=mv(A,x,y);if(*na)return 0;ge=vmar_geo_spatial_force(edge,y,f);if(ge)return ge;for(size_t i=0;i<6;i++)out[i*6+j]=f[i];}
 for(size_t i=0;i<6;i++)for(size_t j=i+1;j<6;j++){double x=.5*out[i*6+j]+.5*out[j*6+i];out[i*6+j]=out[j*6+i]=x;}
 return 0;
}
static vmar_dmb_status aba(const vmar_dmb_model*m,const double*q,const double*v,const double*t,const double*g,const double*ext,size_t ec,vmar_dmb_forward_result*z,vmar_dmb_inverse_detail*d){
 double A[N][36],C[N][36],P[N][6],S[N][6],U[N][6],c[N][6],acc[N][6],pivot[N],u[N],zero[N]={0};
 vmar_geo_se3 edge[N],inv[N];vmar_cin_motion2_state state[N];vmar_cin_second_detail cd;
 size_t n=m->dim.nv,root=m->dim.root;int ge=0,na=0,ci=vmar_cin_motion2(m->bodies,m->n,m->axes,3*m->n,m->home,m->n,q,n,v,n,zero,n,state,N,&cd);
 if(ci)return fail(d,cd.body,ci,cd.geo,cd.numalg,VMAR_DMB_CIN);
 z->min_pivot=1.;
 for(size_t i=0;i<m->n;i++){
  memcpy(A[i],m->physical[i].spatial,sizeof A[i]);memcpy(C[i],A[i],sizeof C[i]);
  double mom[6],bias[6];na=mv(A[i],state[i].velocity,mom);if(na)return fail(d,i,0,0,na,VMAR_DMB_NUMALG);
  ge=vmar_geo_spatial_cross_force(state[i].velocity,mom,bias);if(ge)return fail(d,i,0,ge,0,VMAR_DMB_GEO);
  if(ec){na=axpy(-1.,ext+6*i,bias,P[i],6);if(na)return fail(d,i,0,0,na,VMAR_DMB_NUMALG);}else memcpy(P[i],bias,sizeof bias);
  if(i==root)continue;
  size_t k=m->offset[i];ci=vmar_cin_joint_pose(m->bodies[i].kind,m->axes+3*i,k==SIZE_MAX?0.:q[k],m->home+i,&edge[i],&ge);
  if(ci)return fail(d,i,ci,ge,0,VMAR_DMB_CIN);
  ge=vmar_geo_se3_inverse(&edge[i],&inv[i]);if(ge)return fail(d,i,0,ge,0,VMAR_DMB_GEO);
  memset(c[i],0,sizeof c[i]);if(k!=SIZE_MAX){double jv[6];ci=vmar_cin_joint_twist(m->bodies[i].kind,m->axes+3*i,1.,S[i]);if(!ci)ci=vmar_cin_joint_twist(m->bodies[i].kind,m->axes+3*i,v[k],jv);if(ci)return fail(d,i,ci,0,0,VMAR_DMB_CIN);ge=vmar_geo_spatial_cross_motion(state[i].velocity,jv,c[i]);if(ge)return fail(d,i,0,ge,0,VMAR_DMB_GEO);}
 }
 for(size_t j=m->n;j>1;j--){size_t i=m->order[j-1],p=m->bodies[i].parent,k=m->offset[i];double B[36],pa[6],ac[6];
  memcpy(B,A[i],sizeof B);
  if(k!=SIZE_MAX){double w[6],ref,proj,outer[36],tmp[36],work[36];
   na=mv(A[i],S[i],U[i]);if(!na)na=mv(C[i],S[i],w);if(!na)na=vmar_na_dot(vec(S[i],6),vec(w,6),&ref);if(!na)na=vmar_na_dot(vec(S[i],6),vec(U[i],6),&pivot[i]);if(!na)na=vmar_na_dot(vec(S[i],6),vec(P[i],6),&proj);if(na)return fail(d,i,0,0,na,VMAR_DMB_NUMALG);
   if(!(ref>0&&pivot[i]>0&&pivot[i]/ref>TOL))return dense(m,q,v,t,g,ext,ec,z,d,1);
   z->min_pivot=fmin(z->min_pivot,pivot[i]/ref);u[i]=t[k]-proj;
   double norm[6];na=vmar_na_scale_vec(1./sqrt(pivot[i]),vec(U[i],6),vm(norm,6),(vmar_na_workspace){work,36});
   if(!na)na=vmar_na_outer(vec(norm,6),vec(norm,6),mut(outer,6,6),(vmar_na_workspace){work,36});
   if(!na)na=axpy(-1.,outer,A[i],tmp,36);
   if(na)return fail(d,i,0,0,na,VMAR_DMB_NUMALG);
   memcpy(B,tmp,sizeof B);
  }
  na=mv(B,c[i],ac);if(!na)na=axpy(1.,ac,P[i],pa,6);if(na)return fail(d,i,0,0,na,VMAR_DMB_NUMALG);
  if(k!=SIZE_MAX){double tmp[6];na=axpy(u[i]/pivot[i],U[i],pa,tmp,6);if(na)return fail(d,i,0,0,na,VMAR_DMB_NUMALG);memcpy(pa,tmp,sizeof pa);}
  if(p!=root){double T[36],sum[36],fp[6],ps[6];ge=congruence(&edge[i],&inv[i],B,T,&na);if(ge||na)return fail(d,i,0,ge,na,ge?VMAR_DMB_GEO:VMAR_DMB_NUMALG);na=axpy(1.,T,A[p],sum,36);if(na)return fail(d,p,0,0,na,VMAR_DMB_NUMALG);memcpy(A[p],sum,sizeof sum);
   ge=congruence(&edge[i],&inv[i],C[i],T,&na);if(ge||na)return fail(d,i,0,ge,na,ge?VMAR_DMB_GEO:VMAR_DMB_NUMALG);na=axpy(1.,T,C[p],sum,36);if(na)return fail(d,p,0,0,na,VMAR_DMB_NUMALG);memcpy(C[p],sum,sizeof sum);
   ge=vmar_geo_spatial_force(&edge[i],pa,fp);if(ge)return fail(d,i,0,ge,0,VMAR_DMB_GEO);na=axpy(1.,fp,P[p],ps,6);if(na)return fail(d,p,0,0,na,VMAR_DMB_NUMALG);memcpy(P[p],ps,sizeof ps);
  }
 }
 {vmar_geo_se3 world_inv;double grav[6]={0,0,0,-g[0],-g[1],-g[2]};ge=vmar_geo_se3_inverse(&state[root].pose,&world_inv);if(!ge)ge=vmar_geo_spatial_motion(&world_inv,grav,acc[root]);if(ge)return fail(d,root,0,ge,0,VMAR_DMB_GEO);}
 for(size_t j=1;j<m->n;j++){size_t i=m->order[j],p=m->bodies[i].parent,k=m->offset[i];double ap[6],a0[6];ge=vmar_geo_spatial_motion(&inv[i],acc[p],ap);if(ge)return fail(d,i,0,ge,0,VMAR_DMB_GEO);na=axpy(1.,c[i],ap,a0,6);if(na)return fail(d,i,0,0,na,VMAR_DMB_NUMALG);
  if(k!=SIZE_MAX){double t0;na=vmar_na_dot(vec(U[i],6),vec(a0,6),&t0);if(na)return fail(d,i,0,0,na,VMAR_DMB_NUMALG);z->a[k]=(u[i]-t0)/pivot[i];na=axpy(z->a[k],S[i],a0,acc[i],6);if(na)return fail(d,i,0,0,na,VMAR_DMB_NUMALG);}else memcpy(acc[i],a0,sizeof a0);
 }
 z->rank=n;return VMAR_DMB_OK;
}
vmar_dmb_status vmar_dmb_forward(const vmar_dmb_model*m,const double*q,size_t qc,const double*v,size_t vc,const double*t,size_t tc,const double*g,size_t gc,const double*ext,size_t ec,vmar_dmb_forward_method method,vmar_dmb_forward_result*out,vmar_dmb_inverse_detail*d){
 if(!d)return VMAR_DMB_ARGUMENT;
 *d=(vmar_dmb_inverse_detail){SIZE_MAX,SIZE_MAX,0,0,0};
 if(!m||!out||!m->n||m->n>N||m->dim.root>=m->n||m->dim.nv>=N||m->dim.nv!=m->dim.nq||qc!=m->dim.nq||vc!=qc||tc!=qc||(!q&&qc)||(!v&&vc)||(!t&&tc)||!g||gc!=3||(!ext&&ec)||(ec&&ec!=6*m->n)||(method!=VMAR_DMB_FORWARD_CRBA&&method!=VMAR_DMB_FORWARD_ABA))return VMAR_DMB_ARGUMENT;
 if(!finite_vec(q,qc)||!finite_vec(v,vc)||!finite_vec(t,tc)||!finite_vec(g,3)||!finite_vec(ext,ec))return VMAR_DMB_NONFINITE;
 vmar_dmb_forward_result z={.nv=qc,.min_pivot=1.};if(!qc){*out=z;return VMAR_DMB_OK;}
 vmar_dmb_status s=method==VMAR_DMB_FORWARD_CRBA?dense(m,q,v,t,g,ext,ec,&z,d,0):aba(m,q,v,t,g,ext,ec,&z,d);if(s)return s;
 if(z.solution==VMAR_DMB_UNIQUE){if(!finite_vec(z.a,qc))return VMAR_DMB_NONFINITE;vmar_dmb_inverse_result check;s=vmar_dmb_inverse(m,q,qc,v,vc,z.a,qc,g,3,ext,ec,&check,d);if(s)return s;
  for(size_t i=0;i<qc;i++){double r=fabs(check.tau[i]-t[i])/fmax(1.,fabs(t[i]));z.residual=fmax(z.residual,r);}if(!isfinite(z.residual)||z.residual>RES_TOL)z.solution=VMAR_DMB_UNRESOLVED;}
 if(z.solution!=VMAR_DMB_UNIQUE)memset(z.a,0,sizeof z.a);
 *out=z;return VMAR_DMB_OK;
}
