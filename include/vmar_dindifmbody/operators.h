#ifndef VMAR_DMB_OPERATORS_H
#define VMAR_DMB_OPERATORS_H
#include "inverse.h"
#ifdef __cplusplus
extern "C" {
#endif
#define VMAR_DMB_MAX_NV (VMAR_DMB_MAX_BODIES-1)
typedef enum { VMAR_DMB_CRBA=0, VMAR_DMB_RNEA_COLUMNS=1 } vmar_dmb_mass_method;
/* Matrix packed row-major nv*nv, not fixed stride. b velocity only, G gravity,
 * h=b+G; external is positive generalized applied load. tau=M*a+h-external.
 * PSD permitted, including singular ideal bodies. No solve or regularization.
 * Validated read-only model; disjoint caller-owned buffers; atomic output. */
typedef struct { size_t nv; double mass[VMAR_DMB_MAX_NV*VMAR_DMB_MAX_NV];
 double b[VMAR_DMB_MAX_NV], G[VMAR_DMB_MAX_NV], h[VMAR_DMB_MAX_NV], external[VMAR_DMB_MAX_NV]; } vmar_dmb_operators_result;
vmar_dmb_status vmar_dmb_operators(const vmar_dmb_model *m,const double *q,size_t qc,
 const double *v,size_t vc,const double *g,size_t gc,const double *ext,size_t ec,
 vmar_dmb_mass_method method,vmar_dmb_operators_result *out,vmar_dmb_inverse_detail *d);
/* output packed [M row-major, b, G, h, external], capacity >= nv*nv+4*nv. */
int vmar_dmb_operators_flat(int n,const int *frames,const int *parents,const int *kinds,
 const double *axes,int ac,const double *home,int hc,const double *props,int pc,
 const double *q,int qc,const double *v,int vc,const double *g,int gc,
 const double *ext,int ec,int method,double *out,int oc,int diag[5]);
#ifdef __cplusplus
}
#endif
#endif
