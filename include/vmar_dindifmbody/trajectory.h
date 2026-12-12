#ifndef VMAR_DMB_TRAJECTORY_H
#define VMAR_DMB_TRAJECTORY_H
#include "forward.h"
#include "energy.h"
#ifdef __cplusplus
extern "C" {
#endif
#define VMAR_DMB_MAX_STEPS 10000
#define VMAR_DMB_TRAJECTORY_EXTRA 18
/* Model already validated; all buffers disjoint. No outputs on failure except detail.
 * q,v,tau lengths nv; gravity 3; ext 0 or 6*n, local wrench.
 * field returns [v,a], only if unique. */
typedef enum { VMAR_DMB_EULER=1, VMAR_DMB_RK4=2 } vmar_dmb_integrator;
typedef struct { vmar_dmb_inverse_detail dynamic; size_t step; int solution,integrator_status; } vmar_dmb_trajectory_detail;
/* Return 0 to accept a stage; nonzero rejects it and is preserved in detail.
 * The provider must be deterministic and side-effect free. It writes every
 * tau[nv] and external[6*n] value; external wrenches are local angular-linear. */
typedef int (*vmar_dmb_effort_provider)(double t,const double *q,size_t nq,
 const double *v,size_t nv,double *tau,size_t tau_count,double *external,
 size_t external_count,void *context);
typedef struct { vmar_dmb_trajectory_detail trajectory; size_t provider_calls; int provider_status; } vmar_dmb_provider_detail;
vmar_dmb_status vmar_dmb_field(const vmar_dmb_model *m,const double *q,size_t qc,const double *v,size_t vc,const double *tau,size_t tc,const double *g,size_t gc,const double *ext,size_t ec,vmar_dmb_forward_method method,double *dx,size_t dc,vmar_dmb_trajectory_detail *detail);
/* Fixed uniform steps, constant or per-step tau and external loads (row-major).
 * tau length nv or steps*nv; external length 0, 6*n or steps*6*n.
 * Each interval uses its own loads at ALL stages (including right endpoint).
 * Row 0 uses first interval; subsequent rows report left-limit loads of completed interval.
 * State augmented by joint and external work, integrated by the same vmar_step.
 * Row: time, q[nv], v[nv], a[nv], energy[13], Wjoint, Wexternal, E-E0-Wjoint-Wexternal, scaled balance.
 * Capacity >= (steps+1)*(18+3*nv) doubles. No partial trajectory on failure.
 */
vmar_dmb_status vmar_dmb_trajectory(const vmar_dmb_model *m,const double *q,size_t qc,const double *v,size_t vc,const double *tau,size_t tc,const double *g,size_t gc,const double *ext,size_t ec,double t0,double h,size_t steps,vmar_dmb_forward_method method,vmar_dmb_integrator integrator,double *out,size_t oc,vmar_dmb_trajectory_detail *detail);
/* Continuous, stateless stage provider. The callback is evaluated at every
 * Euler/RK4 field stage and at output nodes for energy/power reporting.
 * No partial trajectory is returned on provider or dynamics failure. */
vmar_dmb_status vmar_dmb_trajectory_provider(const vmar_dmb_model *m,
 const double *q,size_t qc,const double *v,size_t vc,const double *g,size_t gc,
 double t0,double h,size_t steps,vmar_dmb_forward_method method,
 vmar_dmb_integrator integrator,vmar_dmb_effort_provider provider,void *context,
 double *out,size_t oc,vmar_dmb_provider_detail *detail);
/* diag: body, entry, cin, geo, numalg, zero-based interval, solution, integrator status. */
int vmar_dmb_trajectory_provider_flat(int n,const int *frames,const int *parents,
 const int *kinds,const double *axes,int axes_c,const double *home,int hc,
 const double *props,int pc,const double *q,int qc,const double *v,int vc,
 const double *g,int gc,double t0,double h,int steps,int method,int integrator,
 vmar_dmb_effort_provider provider,void *context,double *out,int oc,
 int diag[8],size_t *provider_calls,int *provider_status);
int vmar_dmb_trajectory_flat(int n,const int *frames,const int *parents,const int *kinds,const double *axes,int axes_c,const double *home,int hc,const double *props,int pc,const double *q,int qc,const double *v,int vc,const double *tau,int tc,const double *g,int gc,const double *ext,int ec,double t0,double h,int steps,int method,int integrator,double *out,int oc,int diag[8]);
#ifdef __cplusplus
}
#endif
#endif
