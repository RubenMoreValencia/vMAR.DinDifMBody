"""Independent RR/RP analytic energy, rates and powers, with off-dynamics samples."""
from math import sin, cos, isfinite
from random import Random
from vmar_dindifmbody import Engine
from oracle_inverse_python import pose, prop

def run():
    rng=Random(5060); e=Engine(); ma=ms=0.; entries=0
    for case in range(300):
        m1,m2=[rng.uniform(.3,5) for _ in range(2)]
        d1,d2,L=[rng.uniform(.1,2) for _ in range(3)]
        J1,J2=[rng.uniform(.03,1) for _ in range(2)]
        q1,q2,v1,v2,a1,a2=[rng.uniform(-2,2) for _ in range(6)]
        g=rng.uniform(0,12); n1,n2,fx,fy=[rng.uniform(-3,3) for _ in range(4)]
        if case%2==0:
            kind=1; axis=[0,0,1]; co,si=cos(q2),sin(q2)
            A=J1+J2+m1*d1*d1+m2*(L*L+d2*d2+2*L*d2*co)
            B=J2+m2*(d2*d2+L*d2*co); D=J2+m2*d2*d2
            Ad=-2*m2*L*d2*si*v2; Bd=-m2*L*d2*si*v2
            b=[-m2*L*d2*si*(2*v1*v2+v2*v2),m2*L*d2*si*v1*v1]
            G2=m2*d2*g*cos(q1+q2); G=[(m1*d1+m2*L)*g*cos(q1)+G2,G2]
            V=(m1*d1+m2*L)*g*sin(q1)+m2*d2*g*sin(q1+q2)
            ex=[n1+n2+L*(sin(q2)*fx+cos(q2)*fy),n2]
        else:
            kind=2;axis=[1,0,0];rad=L+q2+d2
            A=J1+J2+m1*d1*d1+m2*rad*rad;B=0.;D=m2
            Ad=2*m2*rad*v2;Bd=0.
            b=[2*m2*rad*v1*v2,-m2*rad*v1*v1];G=[(m1*d1+m2*rad)*g*cos(q1),m2*g*sin(q1)]
            V=(m1*d1+m2*rad)*g*sin(q1)
            ex=[n1+n2+(L+q2)*fy,fx]
        T=.5*(A*v1*v1+2*B*v1*v2+D*v2*v2)
        dT=v1*(A*a1+B*a2)+v2*(B*a1+D*a2)+.5*Ad*v1*v1+Bd*v1*v2
        dV=G[0]*v1+G[1]*v2; pe=ex[0]*v1+ex[1]*v2
        tau=[A*a1+B*a2+b[0]+G[0]-ex[0],B*a1+D*a2+b[1]+G[1]-ex[1]]
        if case%3==0:tau[0]+=1.7
        pj=tau[0]*v1+tau[1]*v2; r=dT+dV-pj-pe
        ref=[T,T,V,T+V,dT,dV,dT+dV,pj,pe,-dV,r,abs(r)/max(1.,abs(dT),abs(dV),abs(pj),abs(pe)),0.]
        args=([1,2,3],[-1,0,1],[0,1,kind],[[0,0,0],[0,0,1],axis],
              [pose(1,1),pose(1,2),pose(2,3,L)],[prop(2,m1,d1,J1),prop(3,m2,d2,J2)])
        z=e.energy(*args,[q1,q2],[v1,v2],[a1,a2],tau,[0,-g,0],[[0]*6,[0,0,n1,0,0,0],[0,0,n2,fx,fy,0]])
        for x,y in zip(z.values(),ref):
            er=abs(x-y);sc=er/max(1.,abs(y));entries+=1
            assert isfinite(x) and isfinite(y) and sc<=2e-10,(case,x,y,z)
            ma=max(ma,er);ms=max(ms,sc)
    print(f'ENERGY planar Python: cases=300 entries={entries} max_abs={ma:.17g} max_scaled={ms:.17g}')
if __name__=='__main__':run()
