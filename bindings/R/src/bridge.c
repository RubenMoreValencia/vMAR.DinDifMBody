#include <R.h>
#include <R_ext/Rdynload.h>
#include <R_ext/Visibility.h>
#include <Rinternals.h>
#include <math.h>
#include <string.h>
#include <vmar_dindifmbody/trajectory.h>
#include <vmar_dindifmbody/energy.h>
#include <vmar_dindifmbody/forward.h>
static void dmb_r_build(int *n,int *f,int *p,int *k,double *axes,double *home,double *props,int *pc,double *out,int *order,int *offset,int *meta,int *diag,int *status){
 if(vmar_dmb_abi()!=VMAR_DMB_ABI){*status=1;return;}
 *status=vmar_dmb_build_flat(*n,f,p,k,axes,3*(*n),home,14*(*n),props,*pc,out,50*(*n),order,offset,*n,meta,diag);
}
static void dmb_r_inverse(int *n,int *f,int *p,int *k,double *axes,double *home,double *props,int *pc,double *q,double *v,double *a,int *nq,double *g,double *ext,int *ec,double *tau,double *wrench,int *diag,int *status){
 if(vmar_dmb_abi()!=VMAR_DMB_ABI){*status=1;return;}
 *status=vmar_dmb_inverse_flat(*n,f,p,k,axes,3*(*n),home,14*(*n),props,*pc,q,*nq,v,*nq,a,*nq,g,3,ext,*ec,tau,*nq,wrench,6*(*n),diag);
}
static void dmb_r_operators(int *n,int *f,int *p,int *k,double *axes,double *home,double *props,int *pc,double *q,double *v,int *nq,double *g,double *ext,int *ec,int *method,double *out,int *diag,int *status){
 if(vmar_dmb_abi()!=VMAR_DMB_ABI){*status=1;return;}
 *status=vmar_dmb_operators_flat(*n,f,p,k,axes,3*(*n),home,14*(*n),props,*pc,q,*nq,v,*nq,g,3,ext,*ec,*method,out,(*nq)*(*nq)+4*(*nq),diag);
}
static void dmb_r_forward(int *n,int *f,int *p,int *k,double *axes,double *home,double *props,int *pc,double *q,double *v,double *tau,int *nq,double *g,double *ext,int *ec,int *method,double *out,int *diag,int *status){
 if(vmar_dmb_abi()!=VMAR_DMB_ABI){*status=1;return;}
 *status=vmar_dmb_forward_flat(*n,f,p,k,axes,3*(*n),home,14*(*n),props,*pc,q,*nq,v,*nq,tau,*nq,g,3,ext,*ec,*method,out,*nq+5,diag);
}
static void dmb_r_energy(int *n,int *f,int *p,int *k,double *axes,double *home,double *props,int *pc,double *q,double *v,double *a,double *tau,int *nq,double *g,double *ext,int *ec,double *out,int *diag,int *status){
 if(vmar_dmb_abi()!=VMAR_DMB_ABI){*status=1;return;}
 *status=vmar_dmb_energy_flat(*n,f,p,k,axes,3*(*n),home,14*(*n),props,*pc,q,*nq,v,*nq,a,*nq,tau,*nq,g,3,ext,*ec,out,13,diag);
}
static void dmb_r_trajectory(int *n,int *f,int *p,int *k,double *axes,double *home,double *props,int *pc,double *q,double *v,double *tau,int *nq,int *tc,double *g,double *ext,int *ec,double *t0,double *h,int *steps,int *method,int *integrator,double *out,int *diag,int *status){
 if(vmar_dmb_abi()!=VMAR_DMB_ABI){*status=1;return;}
 *status=vmar_dmb_trajectory_flat(*n,f,p,k,axes,3*(*n),home,14*(*n),props,*pc,q,*nq,v,*nq,tau,*tc,g,3,ext,*ec,*t0,*h,*steps,*method,*integrator,out,(*steps+1)*(18+3*(*nq)),diag);
}

typedef struct {SEXP fn;SEXP env;size_t nq,ne;} dmb_r_provider_context;
static int dmb_r_provider(double t,const double *q,size_t nq,const double *v,size_t nv,double *tau,size_t nt,double *ext,size_t ne,void *ptr){
 dmb_r_provider_context *c=ptr;if(nq!=c->nq||nv!=c->nq||nt!=c->nq||ne!=c->ne)return 91;
 int error=0;SEXP time=PROTECT(ScalarReal(t));SEXP qr=PROTECT(allocVector(REALSXP,(R_xlen_t)nq));SEXP vr=PROTECT(allocVector(REALSXP,(R_xlen_t)nv));
 if(nq){memcpy(REAL(qr),q,nq*sizeof(double));memcpy(REAL(vr),v,nv*sizeof(double));}
 SEXP call=PROTECT(lang4(c->fn,time,qr,vr));SEXP ans=PROTECT(R_tryEval(call,c->env,&error));
 if(error||TYPEOF(ans)!=VECSXP||XLENGTH(ans)<2){UNPROTECT(5);return error?92:93;}
 SEXP traw=VECTOR_ELT(ans,0);if((TYPEOF(traw)!=REALSXP&&TYPEOF(traw)!=INTSXP)||XLENGTH(traw)!=(R_xlen_t)nt){UNPROTECT(5);return 94;}
 SEXP tr=PROTECT(coerceVector(traw,REALSXP));for(size_t i=0;i<nt;i++)tau[i]=REAL(tr)[i];
 SEXP eraw=VECTOR_ELT(ans,1);if(eraw!=R_NilValue){if((TYPEOF(eraw)!=REALSXP&&TYPEOF(eraw)!=INTSXP)||XLENGTH(eraw)!=(R_xlen_t)ne){UNPROTECT(6);return 95;}SEXP er=PROTECT(coerceVector(eraw,REALSXP));for(size_t i=0;i<ne;i++)ext[i]=REAL(er)[i];UNPROTECT(1);}
 UNPROTECT(6);return 0;
}
static SEXP dmb_r_trajectory_provider_call(SEXP n_,SEXP frames_,SEXP parents_,SEXP kinds_,SEXP axes_,SEXP home_,SEXP props_,SEXP q_,SEXP v_,SEXP g_,SEXP t0_,SEXP h_,SEXP steps_,SEXP method_,SEXP integrator_,SEXP provider_){
 int n=asInteger(n_),steps=asInteger(steps_);size_t nv=(size_t)XLENGTH(q_),width=18+3*nv,count=(size_t)(steps+1)*width;SEXP out=PROTECT(allocVector(REALSXP,(R_xlen_t)count));int diag[8]={-1,-1,0,0,0,-1,-1,0};size_t calls=0;int provider_status=0;
 dmb_r_provider_context pc={provider_,R_GlobalEnv,nv,(size_t)(6*n)};
 int status=vmar_dmb_trajectory_provider_flat(n,INTEGER(frames_),INTEGER(parents_),INTEGER(kinds_),REAL(axes_),(int)XLENGTH(axes_),REAL(home_),(int)XLENGTH(home_),REAL(props_),(int)XLENGTH(props_)/15,REAL(q_),(int)XLENGTH(q_),REAL(v_),(int)XLENGTH(v_),REAL(g_),(int)XLENGTH(g_),asReal(t0_),asReal(h_),steps,asInteger(method_),asInteger(integrator_),dmb_r_provider,&pc,REAL(out),(int)count,diag,&calls,&provider_status);
 if(status){UNPROTECT(1);Rf_error("DinDifMBody status=%d; body/entry/cin/geo/numalg/step/solution/integrator=%d/%d/%d/%d/%d/%d/%d/%d; provider_calls=%llu; provider_status=%d",status,diag[0],diag[1],diag[2],diag[3],diag[4],diag[5],diag[6],diag[7],(unsigned long long)calls,provider_status);}
 SEXP result=PROTECT(allocVector(VECSXP,2));SEXP names=PROTECT(allocVector(STRSXP,2));SET_VECTOR_ELT(result,0,out);SET_VECTOR_ELT(result,1,ScalarReal((double)calls));SET_STRING_ELT(names,0,mkChar("values"));SET_STRING_ELT(names,1,mkChar("provider_calls"));setAttrib(result,R_NamesSymbol,names);UNPROTECT(3);return result;
}

static const R_CMethodDef methods[]={{"dmb_r_build",(DL_FUNC)&dmb_r_build,14},{"dmb_r_inverse",(DL_FUNC)&dmb_r_inverse,19},{"dmb_r_operators",(DL_FUNC)&dmb_r_operators,18},{"dmb_r_forward",(DL_FUNC)&dmb_r_forward,19},{"dmb_r_energy",(DL_FUNC)&dmb_r_energy,19},{"dmb_r_trajectory",(DL_FUNC)&dmb_r_trajectory,24},{NULL,NULL,0}};
static const R_CallMethodDef call_methods[]={{"dmb_r_trajectory_provider_call",(DL_FUNC)&dmb_r_trajectory_provider_call,16},{NULL,NULL,0}};
void attribute_visible R_init_vMAR_DinDifMBody(DllInfo *dll){R_registerRoutines(dll,methods,call_methods,NULL,NULL);R_useDynamicSymbols(dll,FALSE);}
