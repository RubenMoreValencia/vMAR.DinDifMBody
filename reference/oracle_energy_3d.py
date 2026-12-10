"""Independent Cartesian energy and power reference for 3D trees.
No vMAR kinematics or spatial algebra is used to build the reference."""
from math import sqrt,isfinite
from random import Random
from vmar_dindifmbody import Engine
from oracle_inverse_3d import add,sub,scale,dot,cross,tr,mv,mm,rot,flat,zero

def run():
    rng=Random(5062); e=Engine(); ma=ms=0.; entries=0
    def vec(a,b):return [rng.uniform(a,b) for _ in range(3)]
    def unit():
        u=vec(-1,1);return scale(1/sqrt(dot(u,u)),u)
    def check(got,ref):
        nonlocal ma,ms,entries
        assert len(got)==len(ref)
        for x,y in zip(got,ref):
            er=abs(x-y);sc=er/max(1.,abs(y));entries+=1
            assert isfinite(x) and isfinite(y) and sc<=2e-10,(case,x,y)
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
        R=[H[0]];P=[t[0]];omega=[zero()];alpha=[zero()];AO=[zero()];VO=[zero()];axisW=[zero()]
        for i in range(1,n):
            j=par[i];R0=mm(R[j],H[i]);u=mv(R0,axes[i]);axisW.append(u);ri=mv(R[j],t[i])
            if kind[i]==2:ri=add(ri,scale(qs[i],u))
            P.append(add(P[j],ri));R.append(mm(R0,rot(axes[i],qs[i])) if kind[i]==1 else R0)
            ai=add(AO[j],add(cross(alpha[j],ri),cross(omega[j],cross(omega[j],ri))))
            vi=add(VO[j],cross(omega[j],ri))
            if kind[i]==2:
                ai=add(ai,add(scale(2*vs[i],cross(omega[j],u)),scale(aa[i],u)))
                vi=add(vi,scale(vs[i],u))
            VO.append(vi)
            AO.append(ai);omega.append(add(omega[j],scale(vs[i],u)) if kind[i]==1 else omega[j][:])
            alpha.append(add(alpha[j],add(scale(vs[i],cross(omega[j],u)),scale(aa[i],u))) if kind[i]==1 else alpha[j][:])
        def descendant(i,j):
            while j!=-1 and j!=i:j=par[j]
            return j==i
        joints=[i for i in order if kind[i]];d=len(joints);effort=[0.]*d;T=V=dT=pg=pe=0.
        for i in range(n):
            rc=mv(R[i],com[i]);pc=add(P[i],rc);Jw=mm(mm(R[i],Ic[i]),tr(R[i]))
            ac=add(AO[i],add(cross(alpha[i],rc),cross(omega[i],cross(omega[i],rc))))
            fc=scale(mass[i],ac);nc=add(mv(Jw,alpha[i]),cross(omega[i],mv(Jw,omega[i])))
            fe=mv(R[i],ext[i][3:]);ne=mv(R[i],ext[i][:3]);Jv=[];Ja=[];Jo=[]
            vc=add(VO[i],cross(omega[i],rc))
            T+=.5*(mass[i]*dot(vc,vc)+dot(omega[i],mv(Jw,omega[i])))
            V-=mass[i]*dot(g,pc)
            dT+=dot(vc,fc)+dot(omega[i],mv(Jw,alpha[i]))
            pg+=mass[i]*dot(g,vc)
            pe+=dot(VO[i],fe)+dot(omega[i],ne)
            for j in joints:
                if not descendant(j,i):w=z=o=zero()
                elif kind[j]==1:w=axisW[j];z=cross(w,sub(pc,P[j]));o=cross(w,sub(P[i],P[j]))
                else:w=zero();z=o=axisW[j]
                Jv.append(z);Ja.append(w);Jo.append(o)
            for j in range(d):
                effort[j]+=dot(Jv[j],sub(fc,scale(mass[i],g)))+dot(Ja[j],nc)-dot(Jo[j],fe)-dot(Ja[j],ne)
        args=([ids[i] for i in order],[-1 if par[i]<0 else order.index(par[i]) for i in order],[kind[i] for i in order], [axes[i] for i in order], [flat(H[i])+t[i]+[999 if par[i]<0 else ids[par[i]],ids[i]] for i in order],props)
        q=[qs[i] for i in joints];v=[vs[i] for i in joints];a=[aa[i] for i in joints];loads=[ext[i] for i in order]
        tau=effort
        if case%3==0:tau[0]+=1.7
        pj=dot(tau,v);dV=-pg;de=dT+dV;r=de-pj-pe
        ref=[T,T,V,T+V,dT,dV,de,pj,pe,pg,r,abs(r)/max(1.,abs(dT),abs(dV),abs(pj),abs(pe)),0.]
        z=e.energy(*args,q,v,a,tau,g,loads)
        check(list(z.values()),ref)
    print(f'ENERGY 3D Python: cases=120 entries={entries} max_abs={ma:.17g} max_scaled={ms:.17g}')
if __name__=='__main__':run()
