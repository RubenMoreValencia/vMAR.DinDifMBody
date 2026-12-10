from vmar_dindifmbody import Engine
id0=[1,0,0,0,1,0,0,0,1,0,0,0]
r=Engine().inverse([1,2],[-1,0],[0,1],[[0,0,0],[0,0,1]],
    [id0+[1,1],id0+[1,2]],[[2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2]],
    q=[0],v=[0],a=[2],gravity=[0,-9.81,0])
print(r)
assert abs(r['tau'][0]-18.656)<1e-12
