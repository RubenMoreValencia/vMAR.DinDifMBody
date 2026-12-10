"""Exact piecewise constant acceleration of two independent rotated prismatic branches.
The reference uses only Cartesian dot products and polynomial motion/work.
"""
from math import sqrt,isfinite
from random import Random
from vmar_dindifmbody import Engine
from oracle_inverse_3d import dot,rot,mv,mm,flat,scale
from oracle_inverse_python import prop

def run():
    rng=Random(5071);e=Engine();ma=ms=0.;entries=0
    def unit():
        a=[rng.uniform(-1,1) for _ in range(3)];return scale(1/sqrt(dot(a,a)),a)
    for case in range(20):
        R0=rot(unit(),rng.uniform(-2,2));H=[rot(unit(),rng.uniform(-2,2)) for _ in range(2)];axes=[unit(),unit()];world=[mv(mm(R0,H[i]),axes[i]) for i in range(2)]
        m=[rng.uniform(.5,3) for _ in range(2)];g=[rng.uniform(-5,5) for _ in range(3)];q0=[rng.uniform(-1,1) for _ in range(2)];v0=[rng.uniform(-1,1) for _ in range(2)]
        args=([1,2,3],[-1,0,0],[0,2,2],[[0,0,0],*axes],[flat(R0)+[0,0,0,999,1],flat(H[0])+[0,0,0,1,2],flat(H[1])+[0,0,0,1,3]],[prop(2,m[0],0,.2),prop(3,m[1],0,.3)])
        efforts=[[rng.uniform(-2,2) for _ in range(2)] for _ in range(10)];forces=[[[rng.uniform(-2,2) for _ in range(3)] for _ in range(2)] for _ in range(10)];ext=[[[0]*6,*[[0,0,0]+f for f in fs]] for fs in forces]
        q=q0[:];v=v0[:];wj=we=0.;ref=[]
        def energy():return sum(.5*m[i]*v[i]**2-m[i]*dot(g,world[i])*q[i] for i in range(2))
        E0=energy()
        for i in range(10):
            ex=[dot(forces[i][j],axes[j]) for j in range(2)];a=[(efforts[i][j]+ex[j])/m[j]+dot(g,world[j]) for j in range(2)]
            if i==0:ref.append(q+v+a+[E0,0,0,0])
            dx=[v[j]*.02+.5*a[j]*.02**2 for j in range(2)];q=[q[j]+dx[j] for j in range(2)];v=[v[j]+a[j]*.02 for j in range(2)];wj+=dot(efforts[i],dx);we+=dot(ex,dx)
            ref.append(q+v+a+[energy(),wj,we,energy()-E0-wj-we])
        for method in ('aba','crba'):
            z=e.trajectory(*args,q0,v0,efforts,g,ext,step=.02,steps=10,method=method)
            idx=[z['columns'].index(k) for k in ('q1','q2','v1','v2','a1','a2','total','joint_work','external_work','work_balance')]
            for row,x in zip(z['rows'],ref):
                for j,y in zip(idx,x):
                    er=abs(row[j]-y);sc=er/max(1.,abs(y));assert isfinite(sc) and sc<=2e-10,(case,method,row[j],y);ma=max(ma,er);ms=max(ms,sc);entries+=1
    print(f'TRAJECTORY 3D Python: cases=20 entries={entries} max_abs={ma:.17g} max_scaled={ms:.17g}')
if __name__=='__main__':run()
