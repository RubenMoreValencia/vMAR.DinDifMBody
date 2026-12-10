"""Independent RR/RP equations and independent classical RK4 reference.
All states and accumulated work checked, not only final endpoints.
Same grid and piecewise-constant load semantics, no vMAR calls in reference.
"""
from math import sin,cos,isfinite
from random import Random
from vmar_dindifmbody import Engine
from oracle_inverse_python import pose,prop

def rk4(f,x,h):
    k1=f(x);k2=f([a+h*b/2 for a,b in zip(x,k1)]);k3=f([a+h*b/2 for a,b in zip(x,k2)]);k4=f([a+h*b for a,b in zip(x,k3)])
    return [a+h*(b+2*c+2*d+e)/6 for a,b,c,d,e in zip(x,k1,k2,k3,k4)]

def run():
    e=Engine();rng=Random(5070);ma=ms=0.;entries=0
    for case in range(30):
        m1,m2=[rng.uniform(.5,3) for _ in range(2)];d1,d2,L=[rng.uniform(.3,1.2) for _ in range(3)];J1,J2=[rng.uniform(.15,.8) for _ in range(2)]
        g=rng.uniform(0,10);q=[rng.uniform(-1,1) for _ in range(2)];v=[rng.uniform(-1,1) for _ in range(2)]
        kind=1 if case%2==0 else 2;axis=[0,0,1] if kind==1 else [1,0,0]
        args=([1,2,3],[-1,0,1],[0,1,kind],[[0,0,0],[0,0,1],axis],[pose(1,1),pose(1,2),pose(2,3,L)],[prop(2,m1,d1,J1),prop(3,m2,d2,J2)])
        efforts=[[rng.uniform(-2,2),rng.uniform(-2,2)] for _ in range(10)];loads=[[rng.uniform(-1,1) for _ in range(4)] for _ in range(10)]
        ext=[[[0]*6,[0,0,n1,0,0,0],[0,0,n2,fx,fy,0]] for n1,n2,fx,fy in loads]
        def f(x,tau,load):
            q1,q2,v1,v2,*_=x;n1,n2,fx,fy=load
            if kind==1:
                co,si=cos(q2),sin(q2);A=J1+J2+m1*d1*d1+m2*(L*L+d2*d2+2*L*d2*co);B=J2+m2*(d2*d2+L*d2*co);D=J2+m2*d2*d2
                b1=-m2*L*d2*si*(2*v1*v2+v2*v2);b2=m2*L*d2*si*v1*v1;G2=m2*d2*g*cos(q1+q2);G1=(m1*d1+m2*L)*g*cos(q1)+G2;ex1=n1+n2+L*(sin(q2)*fx+cos(q2)*fy);ex2=n2
            else:
                rad=L+q2+d2;A=J1+J2+m1*d1*d1+m2*rad*rad;B=0;D=m2;b1=2*m2*rad*v1*v2;b2=-m2*rad*v1*v1;G1=(m1*d1+m2*rad)*g*cos(q1);G2=m2*g*sin(q1);ex1=n1+n2+(L+q2)*fy;ex2=fx
            r1=tau[0]+ex1-b1-G1;r2=tau[1]+ex2-b2-G2;det=A*D-B*B
            return [v1,v2,(D*r1-B*r2)/det,(A*r2-B*r1)/det,tau[0]*v1+tau[1]*v2,ex1*v1+ex2*v2]
        ref=[q+v+[0.,0.]]
        for i in range(10): ref.append(rk4(lambda x:f(x,efforts[i],loads[i]),ref[-1],.01))
        for method in ('aba','crba'):
            z=e.trajectory(*args,q,v,efforts,[0,-g,0],ext,step=.01,steps=10,method=method)
            cols=z['columns'];idx=[cols.index(k) for k in ('q1','q2','v1','v2','joint_work','external_work')]
            for row,x in zip(z['rows'],ref):
                for j,y in zip(idx,x):
                    er=abs(row[j]-y);sc=er/max(1.,abs(y));assert isfinite(sc) and sc<=2e-10,(case,method,row[j],y);ma=max(ma,er);ms=max(ms,sc);entries+=1
    print(f'TRAJECTORY planar Python: cases=30 entries={entries} max_abs={ma:.17g} max_scaled={ms:.17g}')
if __name__=='__main__':run()
