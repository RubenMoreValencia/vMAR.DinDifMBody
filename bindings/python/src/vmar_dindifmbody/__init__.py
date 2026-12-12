"""MP-F5-Final: native engine binding, without mathematical fallback."""
import ctypes as C
import os
from pathlib import Path

__version__ = "1.1.0"

class PhysicalError(ValueError):
    def __init__(self, status, detail):
        self.status, self.detail = status, tuple(detail)
        super().__init__(f"DinDifMBody status={status}, detail={self.detail}")

class Engine:
    def __init__(self, library=None):
        path = library or os.environ.get("VMAR_DMB_LIBRARY")
        if not path:
            raise RuntimeError("Set VMAR_DMB_LIBRARY to the installed native library")
        self.library = Path(path).resolve(strict=True)
        self._lib = C.CDLL(str(self.library))
        self._lib.vmar_dmb_abi.argtypes = []
        self._lib.vmar_dmb_abi.restype = C.c_int
        if self._lib.vmar_dmb_abi() != 1000:
            raise RuntimeError("DinDifMBody ABI mismatch")
        I, D = C.POINTER(C.c_int), C.POINTER(C.c_double)
        self._build = self._lib.vmar_dmb_build_flat
        self._build.argtypes = [C.c_int,I,I,I,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,I,I,C.c_int,I,I]
        self._build.restype = C.c_int
        self._inverse = self._lib.vmar_dmb_inverse_flat
        self._inverse.argtypes = [C.c_int,I,I,I,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,I]
        self._inverse.restype = C.c_int
        self._operators = self._lib.vmar_dmb_operators_flat
        self._operators.argtypes = [C.c_int,I,I,I,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,C.c_int,D,C.c_int,I]
        self._operators.restype = C.c_int
        self._forward = self._lib.vmar_dmb_forward_flat
        self._forward.argtypes = [C.c_int,I,I,I,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,C.c_int,D,C.c_int,I]
        self._forward.restype = C.c_int
        self._energy = self._lib.vmar_dmb_energy_flat
        self._energy.argtypes = [C.c_int,I,I,I,D,C.c_int,D,C.c_int,D,C.c_int] + [D,C.c_int]*7 + [I]
        self._energy.restype = C.c_int
        self._trajectory = self._lib.vmar_dmb_trajectory_flat
        self._trajectory.argtypes = [C.c_int,I,I,I,D,C.c_int,D,C.c_int,D,C.c_int] + [D,C.c_int]*5 + [C.c_double,C.c_double,C.c_int,C.c_int,C.c_int,D,C.c_int,I]
        self._trajectory.restype = C.c_int
        Provider = C.CFUNCTYPE(C.c_int,C.c_double,D,C.c_size_t,D,C.c_size_t,D,C.c_size_t,D,C.c_size_t,C.c_void_p)
        self._Provider = Provider
        self._trajectory_provider = self._lib.vmar_dmb_trajectory_provider_flat
        self._trajectory_provider.argtypes = [C.c_int,I,I,I,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,D,C.c_int,C.c_double,C.c_double,C.c_int,C.c_int,C.c_int,Provider,C.c_void_p,D,C.c_int,I,C.POINTER(C.c_size_t),I]
        self._trajectory_provider.restype = C.c_int

    def build(self, frames, parents, kinds, axes, home, properties):
        """Body indices zero-based; -1 root/fixed offset. Rows axes3/home14/props15.
        Returns dict with body records (spatial row-major 6x6), order and dimensions.
        """
        n,f,par,k,a,h,p,pc = self._transport(frames, parents, kinds, axes, home, properties)
        out,order,offset,meta,diag = (C.c_double*(50*n))(),(C.c_int*n)(),(C.c_int*n)(),(C.c_int*3)(),(C.c_int*4)()
        status = self._build(n,f,par,k,a,len(a),h,len(h),p,pc,out,len(out),order,offset,n,meta,diag)
        if status:
            raise PhysicalError(status,diag)
        records=[]
        for i in range(n):
            x=list(out[50*i:50*(i+1)])
            records.append(dict(frame=frames[i],present=bool(x[0]),mass=x[1],center=x[2:5],central=[x[5+3*j:8+3*j] for j in range(3)],spatial=[x[14+6*j:20+6*j] for j in range(6)]))
        return dict(bodies=records,order=list(order),offset=list(offset),root=meta[0],nq=meta[1],nv=meta[2])

    @staticmethod
    def _transport(frames, parents, kinds, axes, home, properties):
        n = len(frames)
        if not 1 <= n <= 256 or len(parents) != n or len(kinds) != n:
            raise ValueError("body dimensions")
        def integers(xs):
            if any(type(x) is not int or not -(2**31) <= x < 2**31 for x in xs):
                raise ValueError("integer transport outside int32")
            return (C.c_int * len(xs))(*xs)
        def flat(rows, width, count):
            if len(rows) != count or any(len(r) != width for r in rows):
                raise ValueError(f"expected {count} x {width}")
            return (C.c_double * (count*width))(*(x for r in rows for x in r))
        pc = len(properties)
        if pc > n:
            raise ValueError("too many property rows")
        a,h,p = flat(axes,3,n),flat(home,14,n),flat(properties,15,pc)
        return n,integers(frames),integers(parents),integers(kinds),a,h,p,pc

    def inverse(self, frames, parents, kinds, axes, home, properties, q, v, a,
                gravity=(0.,0.,0.), external=None):
        """RNEA: gravity in world; external local wrenches [moment,force].
        Returns generalized tau, subtree wrenches and root support reaction.
        All joint vectors use input order (not traversal order)."""
        n,f,par,k,ax,h,p,pc = self._transport(frames, parents, kinds, axes, home, properties)
        nq = sum(x in (1,2) for x in kinds)
        def vec(xs, count):
            if len(xs) != count:
                raise ValueError(f"expected vector length {count}")
            return (C.c_double * count)(*xs)
        q,v,a,g = vec(q,nq),vec(v,nq),vec(a,nq),vec(gravity,3)
        if external is None:
            ext = (C.c_double * 0)()
        else:
            if len(external)!=n or any(len(row)!=6 for row in external):
                raise ValueError("external must be n x 6")
            ext = (C.c_double * (6*n))(*(x for row in external for x in row))
        tau,w,diag = (C.c_double*nq)(),(C.c_double*(6*n))(),(C.c_int*5)()
        status = self._inverse(n,f,par,k,ax,len(ax),h,len(h),p,pc,q,len(q),v,len(v),a,len(a),g,3,ext,len(ext),tau,len(tau),w,len(w),diag)
        if status:
            raise PhysicalError(status,diag)
        wr = [list(w[6*i:6*i+6]) for i in range(n)]
        return dict(tau=list(tau), wrenches=wr, root_reaction=wr[list(parents).index(-1)])

    def operators(self, frames, parents, kinds, axes, home, properties, q, v,
                  gravity=(0.,0.,0.), external=None, method="crba"):
        """M, b, G, h=b+G, external (positive applied effort). No solve.
        M is row-major, joint vectors in input order. method='crba' or 'rnea'."""
        if method not in ("crba", "rnea"):
            raise ValueError("method must be crba or rnea")
        n,f,par,k,ax,h,p,pc = self._transport(frames, parents, kinds, axes, home, properties)
        nq = sum(x in (1,2) for x in kinds)
        def vec(xs, count):
            if len(xs) != count:
                raise ValueError(f"expected vector length {count}")
            return (C.c_double * count)(*xs)
        q,v,g = vec(q,nq),vec(v,nq),vec(gravity,3)
        if external is None:
            ext = (C.c_double * 0)()
        else:
            if len(external)!=n or any(len(row)!=6 for row in external):
                raise ValueError("external must be n x 6")
            ext = (C.c_double * (6*n))(*(x for row in external for x in row))
        mm = nq*nq
        out,diag = (C.c_double*(mm+4*nq))(),(C.c_int*5)()
        status = self._operators(n,f,par,k,ax,len(ax),h,len(h),p,pc,q,len(q),v,len(v),g,3,ext,len(ext),int(method=="rnea"),out,len(out),diag)
        if status:
            raise PhysicalError(status,diag)
        result = dict(M=[list(out[i*nq:(i+1)*nq]) for i in range(nq)])
        result.update({key:list(out[mm+i*nq:mm+(i+1)*nq]) for i,key in enumerate(("b","G","h","external"))})
        return result

    def forward(self, frames, parents, kinds, axes, home, properties, q, v, tau,
                gravity=(0.,0.,0.), external=None, method="aba"):
        """Forward dynamics (ABA or CRBA+Cholesky). a=None when not unique.
        Numerical rank, minimum scaled pivot (not condition number), RNEA
        residual and compatibility residual describe the classification."""
        if method not in ("aba", "crba"):
            raise ValueError("method must be aba or crba")
        n,f,par,k,ax,h,p,pc = self._transport(frames, parents, kinds, axes, home, properties)
        nq = sum(x in (1,2) for x in kinds)
        def vec(xs, count):
            if len(xs) != count:
                raise ValueError(f"expected vector length {count}")
            return (C.c_double * count)(*xs)
        q,v,t,g = vec(q,nq),vec(v,nq),vec(tau,nq),vec(gravity,3)
        if external is None:
            ext = (C.c_double * 0)()
        else:
            if len(external)!=n or any(len(row)!=6 for row in external):
                raise ValueError("external must be n x 6")
            ext = (C.c_double * (6*n))(*(x for row in external for x in row))
        out,diag = (C.c_double*(nq+5))(),(C.c_int*5)()
        status = self._forward(n,f,par,k,ax,len(ax),h,len(h),p,pc,q,nq,v,nq,t,nq,g,3,ext,len(ext),int(method=="aba"),out,len(out),diag)
        if status:
            raise PhysicalError(status,diag)
        code = int(out[nq])
        return dict(a=list(out[:nq]) if code==0 else None, solution=("unique","nonunique","incompatible","unresolved")[code], rank=int(out[nq+1]), min_pivot=out[nq+2], residual=out[nq+3] if code==0 else None, compatibility=out[nq+4] if code in (1,2) else None)

    def energy(self, frames, parents, kinds, axes, home, properties, q, v, a, tau, gravity=(0,0,0), external=None):
        """Instantaneous energies, rates and powers; independent supplied a and tau.
        Nonzero balance is a diagnostic, not an exception or an integration.
        External wrenches are local to body origins. SI; potential zero at world origin.
        """
        n,f,par,k,ax,h,p,pc = self._transport(frames, parents, kinds, axes, home, properties)
        nq = sum(x in (1,2) for x in kinds)
        def vec(xs,count):
            if len(xs)!=count: raise ValueError(f"expected vector length {count}")
            return (C.c_double*count)(*xs)
        q,v,a,tau,g = vec(q,nq),vec(v,nq),vec(a,nq),vec(tau,nq),vec(gravity,3)
        if external is None: ext=(C.c_double*0)()
        else:
            if len(external)!=n or any(len(row)!=6 for row in external): raise ValueError("external must be n x 6")
            ext=(C.c_double*(6*n))(*(x for row in external for x in row))
        out,diag=(C.c_double*13)(),(C.c_int*5)()
        status=self._energy(n,f,par,k,ax,len(ax),h,len(h),p,pc,q,nq,v,nq,a,nq,tau,nq,g,3,ext,len(ext),out,13,diag)
        if status: raise PhysicalError(status,diag)
        return dict(zip(("kinetic","kinetic_matrix","potential","total","dkinetic","dpotential","dtotal","joint_power","external_power","gravity_power","balance","balance_scaled","kinetic_scaled"),out))

    def field(self, frames, parents, kinds, axes, home, properties, q, v, tau,
              gravity=(0,0,0), external=None, method="aba"):
        """Derivative [v,a]. Nonunique forward classifications have derivative=None."""
        z=self.forward(frames,parents,kinds,axes,home,properties,q,v,tau,gravity,external,method)
        z['derivative']=list(v)+z['a'] if z['a'] is not None else None
        return z

    def trajectory(self, frames, parents, kinds, axes, home, properties, q, v, tau,
                   gravity=(0,0,0), external=None, t0=0., step=.01, steps=100,
                   method="aba", integrator="rk4"):
        """Uniform grid: constant tau or steps x nv; external n x 6 or steps x n x 6.
        Inputs held constant over each interval incl. endpoint stages. Rows report
        completed interval loads (initial row uses first interval). Integrated work
        uses same Euler/RK4 stages. Returns columns and rows; no partial output on error.
        """
        if type(steps) is not int or not 1<=steps<=10000: raise ValueError("steps must be integer 1..10000")
        if method not in ('aba','crba') or integrator not in ('euler','rk4'): raise ValueError('invalid method or integrator')
        n,f,par,k,ax,h,p,pc=self._transport(frames,parents,kinds,axes,home,properties)
        nv=sum(x in (1,2) for x in kinds)
        def vec(xs,count):
            if len(xs)!=count: raise ValueError(f'expected vector length {count}')
            return (C.c_double*count)(*xs)
        q,v,g=vec(q,nv),vec(v,nv),vec(gravity,3)
        if len(tau) and hasattr(tau[0],'__len__'):
            if len(tau)!=steps or any(len(row)!=nv for row in tau): raise ValueError('tau schedule must be steps x nv')
            t=vec([x for row in tau for x in row],steps*nv)
        else: t=vec(tau,nv)
        def loads(xs):
            if len(xs)!=n or any(len(row)!=6 for row in xs): raise ValueError('external must be n x 6')
            return [x for row in xs for x in row]
        if external is None: ext=vec([],0)
        elif len(external) and len(external[0]) and hasattr(external[0][0],'__len__'):
            if len(external)!=steps: raise ValueError('external schedule must have steps entries')
            ext=vec([x for block in external for x in loads(block)],steps*n*6)
        else: ext=vec(loads(external),n*6)
        width=18+3*nv; out=(C.c_double*((steps+1)*width))();diag=(C.c_int*8)()
        status=self._trajectory(n,f,par,k,ax,len(ax),h,len(h),p,pc,q,nv,v,nv,t,len(t),g,3,ext,len(ext),t0,step,steps,int(method=='aba'),2 if integrator=='rk4' else 1,out,len(out),diag)
        if status: raise PhysicalError(status,diag)
        cols=['time']+[f'{name}{i+1}' for name in ('q','v','a') for i in range(nv)]+['kinetic','kinetic_matrix','potential','total','dkinetic','dpotential','dtotal','joint_power','external_power','gravity_power','balance','balance_scaled','kinetic_scaled','joint_work','external_work','work_balance','work_balance_scaled']
        return dict(columns=cols,rows=[list(out[i*width:(i+1)*width]) for i in range(steps+1)])

    def trajectory_provider(self, frames, parents, kinds, axes, home, properties, q, v, provider,
                           gravity=(0.,0.,0.), t0=0., step=.01, steps=100,
                           method="aba", integrator="rk4"):
        """Integrate with a pure provider(t, q, v) returning (tau, external).
        external is None or n rows of six local angular-linear wrench values.
        The provider may be called repeatedly at the same state for output rows.
        """
        if not callable(provider): raise TypeError("provider must be callable")
        if type(steps) is not int or not 1<=steps<=10000: raise ValueError("steps must be integer 1..10000")
        if method not in ('aba','crba') or integrator not in ('euler','rk4'): raise ValueError('invalid method or integrator')
        n,f,par,k,ax,h,p,pc=self._transport(frames,parents,kinds,axes,home,properties)
        nv=sum(x in (1,2) for x in kinds)
        def vec(xs,count):
            if len(xs)!=count: raise ValueError(f'expected vector length {count}')
            return (C.c_double*count)(*xs)
        q,v,g=vec(q,nv),vec(v,nv),vec(gravity,3)
        callback_error=[]
        def invoke(t,qp,nq,vp,nvc,tp,nt,ep,ne,context):
            try:
                effort,loads=provider(t,list(qp[:nq]),list(vp[:nvc]))
                if len(effort)!=nt: raise ValueError(f"provider tau must have length {nt}")
                for i,value in enumerate(effort): tp[i]=value
                if loads is not None:
                    if len(loads)!=n or any(len(row)!=6 for row in loads): raise ValueError(f"provider external must be {n} x 6 or None")
                    flat=[value for row in loads for value in row]
                    for i,value in enumerate(flat): ep[i]=value
                return 0
            except BaseException as exc:
                callback_error.append(exc)
                return 1
        cb=self._Provider(invoke)
        width=18+3*nv;out=(C.c_double*((steps+1)*width))();diag=(C.c_int*8)();calls=C.c_size_t();provider_status=C.c_int()
        status=self._trajectory_provider(n,f,par,k,ax,len(ax),h,len(h),p,pc,q,nv,v,nv,g,3,t0,step,steps,int(method=='aba'),2 if integrator=='rk4' else 1,cb,None,out,len(out),diag,C.byref(calls),C.byref(provider_status))
        if status:
            if callback_error: raise callback_error[0]
            raise PhysicalError(status,tuple(diag)+(calls.value,provider_status.value))
        cols=['time']+[f'{name}{i+1}' for name in ('q','v','a') for i in range(nv)]+['kinetic','kinetic_matrix','potential','total','dkinetic','dpotential','dtotal','joint_power','external_power','gravity_power','balance','balance_scaled','kinetic_scaled','joint_work','external_work','work_balance','work_balance_scaled']
        return dict(columns=cols,rows=[list(out[i*width:(i+1)*width]) for i in range(steps+1)],provider_calls=calls.value)
