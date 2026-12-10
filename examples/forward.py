from vmar_dindifmbody import Engine
id=[1,0,0,0,1,0,0,0,1,0,0,0]
args=([1,2],[-1,0],[0,1],[[0,0,0],[0,0,1]],[id+[1,1],id+[1,2]],[[2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2]])
e=Engine()
for method in ('crba','aba'):
    z=e.forward(*args,[0],[0],[15.656],[0,-9.81,0],[[0]*6,[0,0,3,0,0,0]],method)
    assert z['solution']=='unique' and abs(z['a'][0]-2)<1e-12
    print(method,z)
