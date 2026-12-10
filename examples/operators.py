from vmar_dindifmbody import Engine
from math import isclose
id0=[1,0,0,0,1,0,0,0,1,0,0,0]
args=([1,2],[-1,0],[0,1],[[0,0,0],[0,0,1]], [id0+[1,1],id0+[1,2]],[[2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2]])
e=Engine(); g=[0,-9.81,0]; ext=[[0]*6,[0,0,3,0,0,0]]
for method in ('crba','rnea'):
    z=e.operators(*args,q=[0],v=[0],gravity=g,external=ext,method=method)
    tau=z['M'][0][0]*2+z['h'][0]-z['external'][0]
    print(method,z,'reconstructed_tau=',tau)
    assert isclose(tau,15.656,abs_tol=1e-12)
