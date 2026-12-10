#ifndef VMAR_DMB_INVERSE_H
#define VMAR_DMB_INVERSE_H
#include "physical.h"
#ifdef __cplusplus
extern "C" {
#endif
/* Fixed root. Gravity is physical acceleration in the destination/world frame
 * of home[root]. External wrenches [moment,force] at body origins in their
 * local frames, n*6 in input order; NULL/0 means none. q,v,a in coordinate
 * input order. Output subtree wrenches in local frames, including root support
 * reaction (force exerted on the model). No partial result on failure.
 * Only validated read-only models; disjoint aligned buffers. SI. */
typedef struct { size_t n,nv; double tau[VMAR_DMB_MAX_BODIES-1]; double wrench[6*VMAR_DMB_MAX_BODIES]; } vmar_dmb_inverse_result;
typedef struct { size_t body,entry; int cin,geo,numalg; } vmar_dmb_inverse_detail;
vmar_dmb_status vmar_dmb_inverse(const vmar_dmb_model *model,
 const double *q,size_t qc,const double *v,size_t vc,const double *a,size_t ac,
 const double *gravity,size_t gc,const double *external,size_t ec,
 vmar_dmb_inverse_result *out,vmar_dmb_inverse_detail *detail);
/* Same model transport as build_flat; tau capacity >= nq, wrench >= 6*n.
 * diag=[body,entry,cin,geo,numalg], indices -1 when absent. */
int vmar_dmb_inverse_flat(int n,const int *frames,const int *parents,const int *kinds,
 const double *axes,int axes_c,const double *home,int hc,const double *props,int pc,
 const double *q,int qc,const double *v,int vc,const double *a,int ac,
 const double *gravity,int gc,const double *external,int ec,
 double *tau,int tc,double *wrench,int wc,int diag[5]);
#ifdef __cplusplus
}
#endif
#endif
