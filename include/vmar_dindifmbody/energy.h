#ifndef VMAR_DMB_ENERGY_H
#define VMAR_DMB_ENERGY_H
#include "operators.h"
#ifdef __cplusplus
extern "C" {
#endif
#define VMAR_DMB_ENERGY_FIELDS 13
/* Instantaneous observation at supplied q,v,a,tau, not an integration or solve.
 * Local external wrenches at body origins; uniform gravity in world frame.
 * Potential zero at world origin, includes physical fixed/root bodies.
 * Residual signed dE-P_joint-P_external, scaled by max(1,abs(dT),abs(dV),
 * abs(P_joint),abs(P_external)); kinetic discrepancy scaled similarly.
 * Off-dynamics states and singular models allowed. No partial output on error.
 * Caller-owned disjoint buffers; model must be previously validated. */
typedef struct { double kinetic,kinetic_matrix,potential,total,dkinetic,dpotential,dtotal,
 joint_power,external_power,gravity_power,balance,balance_scaled,kinetic_scaled; } vmar_dmb_energy_result;
vmar_dmb_status vmar_dmb_energy(const vmar_dmb_model *m,const double *q,size_t qc,
 const double *v,size_t vc,const double *a,size_t ac,const double *tau,size_t tc,
 const double *g,size_t gc,const double *ext,size_t ec,vmar_dmb_energy_result *out,vmar_dmb_inverse_detail *d);
/* Flat output: 13 doubles in the field order above. */
int vmar_dmb_energy_flat(int n,const int *frames,const int *parents,const int *kinds,
 const double *axes,int axes_c,const double *home,int hc,const double *props,int pc,
 const double *q,int qc,const double *v,int vc,const double *a,int ac,const double *tau,int tc,
 const double *g,int gc,const double *ext,int ec,double *out,int oc,int diag[5]);
#ifdef __cplusplus
}
#endif
#endif
