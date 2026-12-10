import pytest
from vmar_dindifmbody import Engine, PhysicalError
from test_inverse import args

def test_energy_analytic():
    z=Engine().energy(*args(),[0],[2],[2],[15.656],[0,-9.81,0],[[0]*6,[0,0,3,0,0,0]])
    assert list(z.values())==pytest.approx([2.96,2.96,0,2.96,5.92,31.392,37.312,31.312,6,-31.392,0,0,0])

def test_off_dynamics():
    z=Engine().energy(*args(),[0],[2],[2],[19.656],[0,-9.81,0],[[0]*6,[0,0,3,0,0,0]])
    assert z['balance']==pytest.approx(-8) and z['balance_scaled']>0.1

def test_singular():
    t=list(args());t[-1]=[[2,1,2]+[0]*12]
    z=Engine().energy(*t,[0],[2],[2],[0]);assert z['kinetic']==0 and z['balance']==0

def test_empty_and_invalid():
    e=Engine(); z=e.energy([1],[-1],[0],[[0,0,0]],[[1,0,0,0,1,0,0,0,1,0,0,0,1,1]],[],[],[],[],[])
    assert all(x==0 for x in z.values())
    with pytest.raises(PhysicalError) as err:e.energy(*args(),[0],[2],[float('nan')],[0])
    assert err.value.status==9
