import pytest
from vmar_dindifmbody import Engine,PhysicalError
from test_inverse import args

def test_mass_methods():
    e=Engine()
    for method in ('crba','rnea'):
        z=e.operators(*args(),[0],[0],[0,-9.81,0],method=method)
        assert z['M'][0]==pytest.approx([1.48]);assert z['G']==pytest.approx([15.696]);assert z['h']==pytest.approx([15.696]);assert z['b']==[0]

def test_load_and_reconstruct():
    e=Engine();ext=[[0]*6,[0,0,3,0,0,0]]
    z=e.operators(*args(),[.4],[.7],[0,-9.81,0],ext)
    assert z['external']==pytest.approx([3])
    assert z['M'][0][0]*2+z['h'][0]-z['external'][0]==pytest.approx(e.inverse(*args(),[.4],[.7],[2],[0,-9.81,0],ext)['tau'][0])

def test_singular():
    t=list(args());t[-1]=[[2,1,2,0,0,0,0,0,0,0,0,0,0,0,0]]
    for method in ('crba','rnea'):
        assert Engine().operators(*t,[0],[0],method=method)['M']==[[0.]]

def test_empty_and_invalid():
    e=Engine();z=e.operators([1],[-1],[0],[[0,0,0]],[[1,0,0,0,1,0,0,0,1,0,0,0,1,1]],[],[],[])
    assert all(x==[] for x in z.values())
    with pytest.raises(PhysicalError) as err:e.operators(*args(),[float('nan')],[0]);
    assert err.value.status==9
    with pytest.raises(ValueError):e.operators(*args(),[0],[0],method='unknown')
