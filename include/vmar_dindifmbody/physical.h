#ifndef VMAR_DINDIFMBODY_PHYSICAL_H
#define VMAR_DINDIFMBODY_PHYSICAL_H
#include <vmar_cinestart/fk.h>
#include <vmar_geoalgspa/spatial.h>
#ifdef __cplusplus
extern "C" {
#endif
#define VMAR_DMB_MAX_BODIES VMAR_CIN_MAX_BODIES
#define VMAR_DMB_ABI 1000
/* All lengths in elements. SI, row-major, angular-linear. */
typedef enum { VMAR_DMB_OK=0, VMAR_DMB_ARGUMENT=1, VMAR_DMB_CAPACITY=2,
 VMAR_DMB_CIN=3, VMAR_DMB_ASSOCIATION=4, VMAR_DMB_PHYSICAL=5,
 VMAR_DMB_GEO=6, VMAR_DMB_REFERENCE=7, VMAR_DMB_NUMALG=8, VMAR_DMB_NONFINITE=9, VMAR_DMB_NO_UNIQUE=10, VMAR_DMB_PROVIDER=11 } vmar_dmb_status;
typedef struct { uint32_t frame; int present; double mass,center[3],central[9]; } vmar_dmb_properties;
typedef struct { vmar_dmb_properties properties; double spatial[36]; } vmar_dmb_physical;
typedef struct { size_t body,entry; int cin,geo; } vmar_dmb_detail;
/* Caller owns storage. Treat a successfully constructed model as read-only.
 * No external pointers or dynamic allocations retained. */
typedef struct {
 size_t n; vmar_cin_dimensions dim;
 vmar_cin_body bodies[VMAR_DMB_MAX_BODIES];
 size_t order[VMAR_DMB_MAX_BODIES],offset[VMAR_DMB_MAX_BODIES];
 double axes[3*VMAR_DMB_MAX_BODIES]; vmar_geo_se3 home[VMAR_DMB_MAX_BODIES];
 vmar_dmb_physical physical[VMAR_DMB_MAX_BODIES];
} vmar_dmb_model;
int vmar_dmb_abi(void);
/* Fixed geometric references explicitly present=0 with all zero parameters.
 * Only root may be omitted; every other frame must be associated once.
 * Moving bodies require present=1 and m>0. Validates FK at q=0 using CinEstArt.
 * Data outputs unchanged on failure; detail always updated if nonnull.
 * All buffers valid, aligned, nonoverlapping. */
vmar_dmb_status vmar_dmb_build(const vmar_cin_body *b,size_t n,const double *axes,size_t ac,
 const vmar_geo_se3 *home,size_t hc,const vmar_dmb_properties *p,size_t pc,
 vmar_dmb_model *out,vmar_dmb_detail *detail);
/* Reads a validated model by frame. No transformation for geometric references. */
vmar_dmb_status vmar_dmb_get(const vmar_dmb_model *model,uint32_t frame,vmar_dmb_physical *out);
vmar_dmb_status vmar_dmb_reframe(const vmar_dmb_model *model,uint32_t frame,const vmar_geo_se3 *t,double *out,size_t oc,vmar_dmb_detail *detail);
/* Flat transport: int32 frame IDs >0; parents -1=root; kind 0/1/2.
 * home rows [R9,t3,to,from]; properties rows [frame,present,m,c3,Ic9].
 * output rows [present,m,c3,Ic9,I36] (50 doubles per body), in input order.
 * meta=[root,nq,nv]; offsets -1=fixed; order/offset capacities >=n.
 * diag=[body,entry,cin,geo] (indices -1 when absent). */
int vmar_dmb_build_flat(int n,const int *frames,const int *parents,const int *kinds,
 const double *axes,int ac,const double *home,int hc,const double *props,int pc,
 double *out,int oc,int *order,int *offset,int cap,int meta[3],int diag[4]);
#ifdef __cplusplus
}
#endif
#endif
