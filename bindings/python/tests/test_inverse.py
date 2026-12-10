import pytest
from vmar_dindifmbody import Engine,PhysicalError

def args():
    pose=lambda a,b:[1,0,0,0,1,0,0,0,1,0,0,0,a,b]
    return ([1,2],[-1,0],[0,1],[[0,0,0],[0,0,1]],[pose(1,1),pose(1,2)],[[2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2]])
def test_gravity():
    r=Engine().inverse(*args(),[0],[0],[0],[0,-9.81,0])
    assert r['tau']==pytest.approx([15.696])
    assert r['root_reaction']==pytest.approx([0,0,15.696,0,19.62,0])
def test_external():
    r=Engine().inverse(*args(),[0],[0],[2],external=[[0]*6,[0,0,3,0,0,0]])
    assert r['tau']==pytest.approx([-.04])
def test_invalid_state():
    with pytest.raises(PhysicalError) as e:Engine().inverse(*args(),[float('nan')],[0],[0])
    assert e.value.status==9
    with pytest.raises(ValueError):Engine().inverse(*args(),[],[0],[0])
def test_fixed_only():
    e=Engine(); r=e.inverse([1],[-1],[0],[[0,0,0]],[[1,0,0,0,1,0,0,0,1,0,0,0,1,1]],[],[],[],[],external=[[0,0,0,0,5,0]])
    assert r['tau']==[] and r['root_reaction']==[0,0,0,0,-5,0]
