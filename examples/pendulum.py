from vmar_dindifmbody import Engine
id0 = [1,0,0,0,1,0,0,0,1,0,0,0]
model = Engine().build([1,2],[-1,0],[0,1],[[0,0,0],[0,0,1]],[id0+[1,1],id0+[1,2]],[[2,1,2,0,-.8,0,.15,0,0,0,.15,0,0,0,.2]])
print(model['bodies'][1]['spatial'])
assert abs(model['bodies'][1]['spatial'][2][2]-1.48)<1e-12
