from vmar_dindifmbody import Engine
id=[1,0,0,0,1,0,0,0,1,0,0,0]
args=([1,2],[-1,0],[0,1],[[0,0,0],[0,0,1]],[id+[1,1],id+[1,2]],[[2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2]])
e=Engine()
z=e.energy(*args,[0],[2],[2],[15.656],[0,-9.81,0],[[0]*6,[0,0,3,0,0,0]])
print(z)
assert abs(z['kinetic']-2.96)<1e-12 and abs(z['dtotal']-37.312)<1e-12 and z['balance_scaled']<2e-10
bad=e.energy(*args,[0],[2],[2],[19.656],[0,-9.81,0],[[0]*6,[0,0,3,0,0,0]])
print('off dynamics balance:',bad['balance']);assert abs(bad['balance']+8)<1e-12
