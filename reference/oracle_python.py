"""Independent standard-library oracle: spatial inertia via parallel-axis theorem."""
import math, random
from vmar_dindifmbody import Engine

def expected(m,c,I):
    K=[[0,-c[2],c[1]],[c[2],0,-c[0]],[-c[1],c[0],0]]
    return [[(I[3*i+j]+m*sum(K[i][k]*K[j][k] for k in range(3))) if i<3 and j<3 else m*K[i][j-3] if i<3 else -m*K[i-3][j] if j<3 else m*(i==j) for j in range(6)] for i in range(6)]

def pose(to,fr):return [1,0,0,0,1,0,0,0,1,0,0,0,to,fr]
def run():
    rng=random.Random(5020);e=Engine();err=0.;count=0;scaled=0.
    for _ in range(300):
        m=10**rng.uniform(-2,2); c=[rng.uniform(-2,2) for _ in range(3)]
        # Physical tensor from rotated diagonal covariance S; Ic=trace(S)Id-S.
        a,b,d=[rng.uniform(0.05,4) for _ in range(3)];t=rng.uniform(-math.pi,math.pi);u=math.cos(t);v=math.sin(t)
        S=[a*u*u+b*v*v,(a-b)*u*v,0,(a-b)*u*v,a*v*v+b*u*u,0,0,0,d]
        I=[(a+b+d if i%4==0 else 0)-x for i,x in enumerate(S)]
        got=e.build([10,20],[-1,0],[0,1],[[0,0,0],[0,0,1]],[pose(10,10),pose(10,20)],[[20,1,m,*c,*I]])
        assert got['nq']==1 and not got['bodies'][0]['present']
        for row,ref in zip(got['bodies'][1]['spatial'],expected(m,c,I)):
            for x,y in zip(row,ref):
                delta=abs(x-y);err=max(err,delta);scaled=max(scaled,delta/max(1,abs(y)));count+=1
                if delta>2e-12*max(1,abs(y)):raise AssertionError((x,y))
    print(f"PHY-15 Python: cases=300 entries={count} max_abs={err:.17g} max_scaled={scaled:.17g}")
if __name__=='__main__':run()
