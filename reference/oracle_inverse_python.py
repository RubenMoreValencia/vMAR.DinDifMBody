"""Independent closed-form Lagrange reference for planar RR and RP systems."""
from math import cos, sin, isfinite
from random import Random
from vmar_dindifmbody import Engine

def pose(to,fr,x=0): return [1,0,0,0,1,0,0,0,1,x,0,0,to,fr]
def prop(f,m,d,J): return [f,1,m,d,0,0,J,0,0,0,J,0,0,0,J]
def run():
    rng=Random(5030); e=Engine(); max_abs=max_scaled=0.; entries=0
    for case in range(300):
        m1,m2=[rng.uniform(.3,5) for _ in range(2)]
        d1,d2,L=[rng.uniform(.1,2) for _ in range(3)]
        J1,J2=[rng.uniform(.03,1) for _ in range(2)]
        q1,q2,v1,v2,a1,a2=[rng.uniform(-2,2) for _ in range(6)]
        g=rng.uniform(0,12)
        if case%2==0:
            kind=1; axis=[0,0,1]; c,s=cos(q2),sin(q2)
            A=J1+J2+m1*d1*d1+m2*(L*L+d2*d2+2*L*d2*c)
            B=J2+m2*(d2*d2+L*d2*c); D=J2+m2*d2*d2
            G=m2*d2*g*cos(q1+q2)
            ref=[A*a1+B*a2-m2*L*d2*s*(2*v1*v2+v2*v2)+(m1*d1+m2*L)*g*cos(q1)+G,
                 B*a1+D*a2+m2*L*d2*s*v1*v1+G]
        else:
            kind=2; axis=[1,0,0]; r=L+q2+d2
            ref=[(J1+J2+m1*d1*d1+m2*r*r)*a1+2*m2*r*v1*v2+(m1*d1+m2*r)*g*cos(q1),
                 m2*(a2-r*v1*v1+g*sin(q1))]
        got=e.inverse([1,2,3],[-1,0,1],[0,1,kind],[[0,0,0],[0,0,1],axis],
                      [pose(1,1),pose(1,2),pose(2,3,L)],[prop(2,m1,d1,J1),prop(3,m2,d2,J2)],
                      [q1,q2],[v1,v2],[a1,a2],[0,-g,0])['tau']
        for x,y in zip(got,ref):
            err=abs(x-y); scaled=err/max(1,abs(y)); entries+=1
            assert isfinite(x) and scaled<=2e-11,(case,x,y)
            max_abs=max(max_abs,err); max_scaled=max(max_scaled,scaled)
    print(f'RNEA Python: cases=300 entries={entries} max_abs={max_abs:.17g} max_scaled={max_scaled:.17g}')
if __name__=='__main__': run()
