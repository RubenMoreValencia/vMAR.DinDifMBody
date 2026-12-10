#ifndef VMAR_DMB_FORWARD_H
#define VMAR_DMB_FORWARD_H
#include "operators.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef enum { VMAR_DMB_FORWARD_CRBA=0, VMAR_DMB_FORWARD_ABA=1 } vmar_dmb_forward_method;
/* OK means completed numerical classification; a is valid only for UNIQUE. */
typedef enum { VMAR_DMB_UNIQUE=0, VMAR_DMB_NONUNIQUE=1, VMAR_DMB_INCOMPATIBLE=2, VMAR_DMB_UNRESOLVED=3 } vmar_dmb_solution;
typedef struct { size_t nv,rank; vmar_dmb_solution solution; double min_pivot,residual,compatibility; double a[VMAR_DMB_MAX_NV]; } vmar_dmb_forward_result;
vmar_dmb_status vmar_dmb_forward(const vmar_dmb_model *m,const double *q,size_t qc,const double *v,size_t vc,const double *tau,size_t tc,const double *g,size_t gc,const double *ext,size_t ec,vmar_dmb_forward_method method,vmar_dmb_forward_result *out,vmar_dmb_inverse_detail *detail);
/* out [a(nv), classification, rank, min_pivot, RNEA residual, compatibility]; capacity nv+5. */
int vmar_dmb_forward_flat(int n,const int *frames,const int *parents,const int *kinds,const double *axes,int ac,const double *home,int hc,const double *props,int pc,const double *q,int qc,const double *v,int vc,const double *tau,int tc,const double *g,int gc,const double *ext,int ec,int method,double *out,int oc,int diag[5]);
#ifdef __cplusplus
}
#endif
#endif
