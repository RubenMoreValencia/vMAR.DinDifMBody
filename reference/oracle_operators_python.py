"""Independent analytical mass/bias/load reference for planar RR and RP."""
from math import sin, cos, isfinite
from random import Random
from vmar_dindifmbody import Engine
from oracle_inverse_python import pose, prop

def run():
    rng=Random(5040); e=Engine(); ma=ms=0.; entries=0
    def check(got,ref):
        nonlocal ma,ms,entries
        assert len(got)==len(ref)
        for x,y in zip(got,ref):
            er=abs(x-y); sc=er/max(1.,abs(y)); entries+=1
            assert isfinite(x) and isfinite(y) and sc<=2e-11,(case,x,y)
            ma=max(ma,er);ms=max(ms,sc)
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
            b=[-m2*L*d2*si*(2*v1*v2+v2*v2),m2*L*d2*si*v1*v1]
            G2=m2*d2*g*cos(q1+q2); G=[(m1*d1+m2*L)*g*cos(q1)+G2,G2]
            ex=[n1+n2+L*(sin(q2)*fx+cos(q2)*fy),n2]
        else:
            kind=2;axis=[1,0,0];rad=L+q2+d2
            A=J1+J2+m1*d1*d1+m2*rad*rad;B=0.;D=m2
            b=[2*m2*rad*v1*v2,-m2*rad*v1*v1];G=[(m1*d1+m2*rad)*g*cos(q1),m2*g*sin(q1)]
            ex=[n1+n2+(L+q2)*fy,fx]
        M=[A,B,B,D];h=[b[i]+G[i] for i in range(2)]; ref=M+b+G+h+ex
        args=([1,2,3],[-1,0,1],[0,1,kind],[[0,0,0],[0,0,1],axis],
              [pose(1,1),pose(1,2),pose(2,3,L)],[prop(2,m1,d1,J1),prop(3,m2,d2,J2)])
        q=[q1,q2];v=[v1,v2];a=[a1,a2];ext=[[0]*6,[0,0,n1,0,0,0],[0,0,n2,fx,fy,0]]
        for method in ('crba','rnea'):
            z=e.operators(*args,q,v,[0,-g,0],ext,method)
            check([x for row in z['M'] for x in row]+z['b']+z['G']+z['h']+z['external'],ref)
            assert z['M'][0][0]>0 and z['M'][0][0]*z['M'][1][1]-z['M'][0][1]*z['M'][1][0]>0
        # Actual reconstructed operator output vs independent RNEA call.
        z=e.operators(*args,q,v,[0,-g,0],ext)
        got=[sum(z['M'][i][j]*a[j] for j in range(2))+z['h'][i]-z['external'][i] for i in range(2)]
        check(got,e.inverse(*args,q,v,a,[0,-g,0],ext)['tau'])
    print(f'MASS planar Python: cases=300 entries={entries} max_abs={ma:.17g} max_scaled={ms:.17g}')
if __name__=='__main__': run()
