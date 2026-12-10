from vmar_dindifmbody import Engine
from math import pi
id=[1,0,0,0,1,0,0,0,1,0,0,0]
args=([1,2],[-1,0],[0,1],[[0,0,0],[0,0,1]],[id+[1,1],id+[1,2]],[[2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2]])
e=Engine()
z=e.trajectory(*args,[-pi/6],[0],[0],[0,-9.81,0],step=.01,steps=200)
print('conservative: rows=',len(z['rows']),'max |work balance|=',max(abs(r[z['columns'].index('work_balance')]) for r in z['rows']))
print('final:',dict(zip(z['columns'],z['rows'][-1])))
