import pytest
from vmar_dindifmbody import Engine,PhysicalError
from test_inverse import args

def last(z): return dict(zip(z['columns'],z['rows'][-1]))

def test_field_and_rk4():
    e=Engine(); d=e.field(*args(),[0],[2],[2.96]); assert d['derivative']==pytest.approx([2,2])
    z=last(e.trajectory(*args(),[0],[2],[2.96],step=.1,steps=10)); assert [z['q1'],z['v1'],z['joint_work'],z['work_balance']]==pytest.approx([3,4,8.88,0],abs=1e-12)

def test_intervention():
    e=Engine(); z=e.trajectory(*args(),[0],[0],[[0],[0],[2.96],[2.96]],step=.25,steps=4)
    assert z['rows'][2][2]==pytest.approx(0); assert last(z)['q1']==pytest.approx(.25)
    assert last(z)['v1']==pytest.approx(1)
    ext=[[[0]*6,[0,0,t,0,0,0]] for t in [0,0,2.96,2.96]]
    w=last(e.trajectory(*args(),[0],[0],[0],external=ext,step=.25,steps=4)); assert w['q1']==pytest.approx(.25) and w['external_work']==pytest.approx(.74)

def test_singular_and_limits():
    e=Engine(); t=list(args());t[-1]=[[2,1,2]+[0]*12]
    assert e.field(*t,[0],[0],[0])['derivative'] is None
    with pytest.raises(PhysicalError) as err: e.trajectory(*t,[0],[0],[0],steps=1)
    assert err.value.status==10 and err.value.detail[6]==1
    with pytest.raises(ValueError): e.trajectory(*args(),[0],[0],[0],steps=10001)
    with pytest.raises(PhysicalError): e.trajectory(*args(),[0],[0],[0],step=0,steps=1)

def test_euler_and_root():
    e=Engine();z=last(e.trajectory(*args(),[0],[2],[2.96],step=.1,steps=1,integrator='euler'))
    assert z['q1']==pytest.approx(.2) and z['v1']==pytest.approx(2.2)
    x=e.trajectory([1],[-1],[0],[[0,0,0]],[[1,0,0,0,1,0,0,0,1,0,0,0,1,1]],[],[],[],[],steps=1)
    assert last(x)['work_balance']==0 and len(x['columns'])==18
