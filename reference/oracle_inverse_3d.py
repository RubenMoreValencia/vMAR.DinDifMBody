"""Independent 3D Cartesian Newton-Euler oracle.
Uses COM linear acceleration, world rotational inertia and direct descendant
sums (no spatial algebra or vMAR kinematics in the reference). Standard library.
"""
from math import cos,sin,sqrt,isfinite
from random import Random
from vmar_dindifmbody import Engine

def add(x,y):return [a+b for a,b in zip(x,y)]
def sub(x,y):return [a-b for a,b in zip(x,y)]
def scale(k,x):return [k*a for a in x]
def dot(x,y):return sum(a*b for a,b in zip(x,y))
def cross(x,y):return [x[1]*y[2]-x[2]*y[1],x[2]*y[0]-x[0]*y[2],x[0]*y[1]-x[1]*y[0]]
def tr(A):return [list(r) for r in zip(*A)]
def mv(A,x):return [dot(r,x) for r in A]
def mm(A,B):return [[dot(r,c) for c in tr(B)] for r in A]
def rot(u,t):
    x,y,z=u; c,s=cos(t),sin(t); d=1-c
    return [[c+d*x*x,d*x*y-s*z,d*x*z+s*y],[d*y*x+s*z,c+d*y*y,d*y*z-s*x],[d*z*x-s*y,d*z*y+s*x,c+d*z*z]]
def flat(A):return [x for row in A for x in row]
def zero():return [0.,0.,0.]
def run():
    rng=Random(5032); eng=Engine(); max_abs=max_scaled=0.; entries=0
    def vec(a,b):return [rng.uniform(a,b) for _ in range(3)]
    def unit():
        u=vec(-1,1);return scale(1/sqrt(dot(u,u)),u)
    for case in range(120):
        n=7; parent=[-1]+[rng.randrange(i) for i in range(1,n)]
        kind=[0,1,2,0,1,2,0]; ids=[101+7*i for i in range(n)]
        order=list(range(n));rng.shuffle(order); g=vec(-9,9)
        axes=[unit() if k else zero() for k in kind]
        H=[rot(unit(),rng.uniform(-2,2)) for _ in range(n)]; t=[vec(-1,1) for _ in range(n)]
        qs=[rng.uniform(-1,1) if k else 0 for k in kind]
        vs=[rng.uniform(-2,2) if k else 0 for k in kind]
        accs=[rng.uniform(-2,2) if k else 0 for k in kind]
        props=[]; mass=[]; com=[]; Ic=[]; ext=[vec(-2,2)+vec(-2,2) for _ in range(n)]
        for i,k in enumerate(kind):
            present=bool(k or (i+case)%2)
            m=rng.uniform(.3,4) if present else 0.; c=vec(-.5,.5) if present else zero()
            u=vec(.05,.6) if present else zero(); J=[[sum(u)-u[j] if j==l else 0 for l in range(3)] for j in range(3)]
            mass.append(m);com.append(c);Ic.append(J);props.append([ids[i],int(present),m,*c,*flat(J)])
        rng.shuffle(props)
        R=[H[0]]; P=[t[0]]; omega=[zero()]; alpha=[zero()]; AO=[zero()]; axisW=[zero()]
        for i in range(1,n):
            j=parent[i]; R0=mm(R[j],H[i]); u=mv(R0,axes[i]); axisW.append(u)
            ri=mv(R[j],t[i]);
            if kind[i]==2:ri=add(ri,scale(qs[i],u))
            P.append(add(P[j],ri)); R.append(mm(R0,rot(axes[i],qs[i])) if kind[i]==1 else R0)
            ai=add(AO[j],add(cross(alpha[j],ri),cross(omega[j],cross(omega[j],ri))))
            if kind[i]==2:ai=add(ai,add(scale(2*vs[i],cross(omega[j],u)),scale(accs[i],u)))
            AO.append(ai)
            omega.append(add(omega[j],scale(vs[i],u)) if kind[i]==1 else omega[j][:])
            alpha.append(add(alpha[j],add(scale(accs[i],u),scale(vs[i],cross(omega[j],u)))) if kind[i]==1 else alpha[j][:])
        F=[];N=[]
        for i in range(n):
            rc=mv(R[i],com[i]); ac=add(AO[i],add(cross(alpha[i],rc),cross(omega[i],cross(omega[i],rc))))
            fc=scale(mass[i],sub(ac,g)); Jw=mm(mm(R[i],Ic[i]),tr(R[i])); nc=add(mv(Jw,alpha[i]),cross(omega[i],mv(Jw,omega[i])))
            F.append(sub(fc,mv(R[i],ext[i][3:])))
            N.append(sub(add(nc,cross(rc,fc)),mv(R[i],ext[i][:3])))
        def descendant(i,j):
            while j!=-1 and j!=i:j=parent[j]
            return j==i
        reference=[]; tau=[]
        for i in order:
            f=zero(); moment=zero()
            for j in range(n):
                if descendant(i,j):
                    f=add(f,F[j]);moment=add(moment,add(N[j],cross(sub(P[j],P[i]),F[j])))
            reference.extend(mv(tr(R[i]),moment)+mv(tr(R[i]),f))
            if kind[i]:tau.append(dot(axisW[i],moment if kind[i]==1 else f))
        res=eng.inverse([ids[i] for i in order],[-1 if parent[i]<0 else order.index(parent[i]) for i in order],
            [kind[i] for i in order],[axes[i] for i in order],
            [flat(H[i])+t[i]+[999 if parent[i]<0 else ids[parent[i]],ids[i]] for i in order],props,
            [qs[i] for i in order if kind[i]],[vs[i] for i in order if kind[i]], [accs[i] for i in order if kind[i]],g,[ext[i] for i in order])
        got=[x for row in res['wrenches'] for x in row]+res['tau']; reference+=tau
        assert len(got)==len(reference)==46
        for x,y in zip(got,reference):
            err=abs(x-y); scaled=err/max(1,abs(y)); entries+=1
            assert isfinite(x) and scaled<=2e-11,(case,x,y)
            max_abs=max(max_abs,err);max_scaled=max(max_scaled,scaled)
    print(f'RNEA 3D Python: cases=120 entries={entries} max_abs={max_abs:.17g} max_scaled={max_scaled:.17g}')
if __name__=='__main__':run()
