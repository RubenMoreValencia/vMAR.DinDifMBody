import pytest
from vmar_dindifmbody import Engine, PhysicalError
from test_inverse import args

def test_forward_both_methods():
    e=Engine()
    for method in ('aba','crba'):
        z=e.forward(*args(),[0],[0],[15.656],[0,-9.81,0],[[0]*6,[0,0,3,0,0,0]],method)
        assert z['solution']=='unique' and z['rank']==1
        assert z['a']==pytest.approx([2]); assert z['residual']<=2e-10

def test_singular_classification():
    t=list(args());t[-1]=[[2,1,2]+[0]*12]
    for method in ('aba','crba'):
        for torque,code in [(0,'nonunique'),(1,'incompatible')]:
            z=Engine().forward(*t,[0],[0],[torque],method=method)
            assert z['a'] is None and z['solution']==code and z['rank']==0

def test_rank_one_and_invalid():
    p=[1,0,0,0,1,0,0,0,1,0,0,0]
    args3=([1,2,3],[-1,0,1],[0,1,1],[[0,0,0],[0,0,1],[0,0,1]],[p+[1,1],p+[1,2],p+[2,3]],[[2,1,2]+[0]*12,[3,1,2,0,0,0,.2,0,0,0,.2,0,0,0,.2]])
    e=Engine()
    for method in ('aba','crba'):
        for tau,code in [([1,1],'nonunique'),([1,2],'incompatible')]:
            z=e.forward(*args3,[0,0],[0,0],tau,method=method)
            assert z['solution']==code and z['rank']==1 and z['a'] is None
    with pytest.raises(PhysicalError) as err:e.forward(*args(),[0],[0],[float('nan')]);
    assert err.value.status==9
    with pytest.raises(ValueError):e.forward(*args(),[0],[0],[0],method='bad')

def test_empty_and_roundtrip():
    e=Engine();z=e.forward([1],[-1],[0],[[0,0,0]],[[1,0,0,0,1,0,0,0,1,0,0,0,1,1]],[],[],[],[])
    assert z['a']==[] and z['solution']=='unique' and z['rank']==0
    q,v,a,g=[.7],[1.2],[-.3],[0,-9.81,0]
    t=e.inverse(*args(),q,v,a,g)['tau']
    assert e.forward(*args(),q,v,t,g)['a']==pytest.approx(a)
