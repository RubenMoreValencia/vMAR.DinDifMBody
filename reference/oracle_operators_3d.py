"""Independent Cartesian Jacobian mass and Newton-Euler bias on 3D trees.
No vMAR kinematics or spatial algebra is used to build the reference."""
from math import sqrt,isfinite
from random import Random
from vmar_dindifmbody import Engine
from oracle_inverse_3d import add,sub,scale,dot,cross,tr,mv,mm,rot,flat,zero

def run():
    rng=Random(5042); e=Engine(); ma=ms=0.; entries=0
    def vec(a,b):return [rng.uniform(a,b) for _ in range(3)]
    def unit():
        u=vec(-1,1);return scale(1/sqrt(dot(u,u)),u)
    def check(got,ref):
        nonlocal ma,ms,entries
        assert len(got)==len(ref)
        for x,y in zip(got,ref):
            er=abs(x-y);sc=er/max(1.,abs(y));entries+=1
            assert isfinite(x) and isfinite(y) and sc<=2e-11,(case,x,y)
            ma=max(ma,er);ms=max(ms,sc)
    for case in range(120):
        n=7;par=[-1]+[rng.randrange(i) for i in range(1,n)];kind=[0,1,2,0,1,2,0];ids=[101+7*i for i in range(n)]
        order=list(range(n));rng.shuffle(order);g=vec(-9,9)
        axes=[unit() if k else zero() for k in kind]; H=[rot(unit(),rng.uniform(-2,2)) for _ in range(n)];t=[vec(-1,1) for _ in range(n)]
        qs=[rng.uniform(-1,1) if k else 0 for k in kind];vs=[rng.uniform(-2,2) if k else 0 for k in kind]; aa=[rng.uniform(-2,2) if k else 0 for k in kind]
        props=[];mass=[];com=[];Ic=[];ext=[vec(-2,2)+vec(-2,2) for _ in range(n)]
        for i,k in enumerate(kind):
            present=bool(k or (i+case)%2);m=rng.uniform(.3,4) if present else 0.;c=vec(-.5,.5) if present else zero()
            u=vec(.05,.6) if present else zero();D=[[sum(u)-u[j] if j==l else 0 for l in range(3)] for j in range(3)]
            U=rot(unit(),rng.uniform(-2,2));J=mm(mm(U,D),tr(U))
            mass.append(m);com.append(c);Ic.append(J);props.append([ids[i],int(present),m,*c,*flat(J)])
        rng.shuffle(props)
        R=[H[0]];P=[t[0]];omega=[zero()];alpha=[zero()];AO=[zero()];axisW=[zero()]
        for i in range(1,n):
            j=par[i];R0=mm(R[j],H[i]);u=mv(R0,axes[i]);axisW.append(u);ri=mv(R[j],t[i])
            if kind[i]==2:ri=add(ri,scale(qs[i],u))
            P.append(add(P[j],ri));R.append(mm(R0,rot(axes[i],qs[i])) if kind[i]==1 else R0)
            ai=add(AO[j],add(cross(alpha[j],ri),cross(omega[j],cross(omega[j],ri))))
            if kind[i]==2:ai=add(ai,scale(2*vs[i],cross(omega[j],u)))
            AO.append(ai);omega.append(add(omega[j],scale(vs[i],u)) if kind[i]==1 else omega[j][:])
            alpha.append(add(alpha[j],scale(vs[i],cross(omega[j],u))) if kind[i]==1 else alpha[j][:])
        def descendant(i,j):
            while j!=-1 and j!=i:j=par[j]
            return j==i
        joints=[i for i in order if kind[i]];d=len(joints);M=[[0.]*d for _ in joints];b=[0.]*d;G=[0.]*d;ex=[0.]*d
        for i in range(n):
            rc=mv(R[i],com[i]);pc=add(P[i],rc);Jw=mm(mm(R[i],Ic[i]),tr(R[i]))
            ac=add(AO[i],add(cross(alpha[i],rc),cross(omega[i],cross(omega[i],rc))))
            fc=scale(mass[i],ac);nc=add(mv(Jw,alpha[i]),cross(omega[i],mv(Jw,omega[i])))
            fe=mv(R[i],ext[i][3:]);ne=mv(R[i],ext[i][:3]);Jv=[];Ja=[];Jo=[]
            for j in joints:
                if not descendant(j,i):w=z=o=zero()
                elif kind[j]==1:w=axisW[j];z=cross(w,sub(pc,P[j]));o=cross(w,sub(P[i],P[j]))
                else:w=zero();z=o=axisW[j]
                Jv.append(z);Ja.append(w);Jo.append(o)
            for j in range(d):
                b[j]+=dot(Jv[j],fc)+dot(Ja[j],nc)
                G[j]-=dot(Jv[j],scale(mass[i],g))
                ex[j]+=dot(Jo[j],fe)+dot(Ja[j],ne)
                for k in range(d):M[j][k]+=mass[i]*dot(Jv[j],Jv[k])+dot(Ja[j],mv(Jw,Ja[k]))
        h=add(b,G);ref=flat(M)+b+G+h+ex
        args=([ids[i] for i in order],[-1 if par[i]<0 else order.index(par[i]) for i in order],[kind[i] for i in order], [axes[i] for i in order], [flat(H[i])+t[i]+[999 if par[i]<0 else ids[par[i]],ids[i]] for i in order],props)
        q=[qs[i] for i in joints];v=[vs[i] for i in joints];a=[aa[i] for i in joints];loads=[ext[i] for i in order]
        for method in ('crba','rnea'):
            z=e.operators(*args,q,v,g,loads,method)
            check(flat(z['M'])+z['b']+z['G']+z['h']+z['external'],ref)
        z=e.operators(*args,q,v,g,loads)
        check(sub(add(mv(z['M'],a),z['h']),z['external']),e.inverse(*args,q,v,a,g,loads)['tau'])
    print(f'MASS 3D Python: cases=120 entries={entries} max_abs={ma:.17g} max_scaled={ms:.17g}')
if __name__=='__main__':run()
