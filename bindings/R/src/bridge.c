#include <R.h>
#include <R_ext/Rdynload.h>
#include <R_ext/Visibility.h>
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
static const R_CMethodDef methods[]={{"dmb_r_build",(DL_FUNC)&dmb_r_build,14},{"dmb_r_inverse",(DL_FUNC)&dmb_r_inverse,19},{"dmb_r_operators",(DL_FUNC)&dmb_r_operators,18},{"dmb_r_forward",(DL_FUNC)&dmb_r_forward,19},{"dmb_r_energy",(DL_FUNC)&dmb_r_energy,19},{"dmb_r_trajectory",(DL_FUNC)&dmb_r_trajectory,24},{NULL,NULL,0}};
void attribute_visible R_init_vMAR_DinDifMBody(DllInfo *dll){R_registerRoutines(dll,methods,NULL,NULL,NULL);R_useDynamicSymbols(dll,FALSE);}
