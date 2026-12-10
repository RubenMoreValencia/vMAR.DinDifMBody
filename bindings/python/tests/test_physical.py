import pytest
from vmar_dindifmbody import Engine,PhysicalError

def pose(a,b):return [1,0,0,0,1,0,0,0,1,0,0,0,a,b]
def model(p):return Engine().build([1,2],[-1,0],[0,1],[[0,0,0],[0,0,1]],[pose(1,1),pose(1,2)],p)
def test_pendulum():
    r=model([[2,1,2,0,-.8,0,.15,0,0,0,.15,0,0,0,.2]])
    assert r['nq']==1 and r['offset']==[-1,0]
    assert not r['bodies'][0]['present']
    assert r['bodies'][1]['spatial'][2][2]==pytest.approx(1.48)
def test_invalid():
    with pytest.raises(PhysicalError) as err:model([[2,1,-2,0,0,0,0,0,0,0,0,0,0,0,0]])
    assert err.value.status==5 and err.value.detail[:2]==(1,0)
def test_missing():
    with pytest.raises(PhysicalError) as err:model([])
    assert err.value.status==4
def test_dimensions():
    with pytest.raises(ValueError):model([[2,1]])
