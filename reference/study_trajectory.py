"""Conservative pendulum: independent fine-grid RK4 reference + native Euler/RK4.
CPU times not asserted; convergence and energy drift of this configuration only.
"""
import csv,sys,math
from vmar_dindifmbody import Engine
from oracle_inverse_python import pose,prop
from oracle_trajectory_python import rk4

def run():
    e=Engine();q0=-math.pi/6;v0=0.;g=9.81;I=1.48;kg=15.696
    args=([1,2],[-1,0],[0,1],[[0,0,0],[0,0,1]],[pose(1,1),pose(1,2)],[[2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2]])
    ref=[q0,v0]
    for _ in range(20000):ref=rk4(lambda x:[x[1],-kg/I*math.cos(x[0])],ref,.0001)
    wr=csv.writer(sys.stdout,lineterminator='\n');wr.writerow(['integrator','step','steps','final_q','final_v','final_state_max_abs','max_abs_work_balance','final_energy','initial_energy'])
    errors={}
    for method in ('euler','rk4'):
        for h in (.1,.05,.025,.0125):
            steps=round(2/h);z=e.trajectory(*args,[q0],[v0],[0],[0,-g,0],step=h,steps=steps,integrator=method)
            ix={k:i for i,k in enumerate(z['columns'])};last=z['rows'][-1];err=max(abs(last[ix[k]]-v) for k,v in zip(('q1','v1'),ref));bal=max(abs(r[ix['work_balance']]) for r in z['rows'])
            errors[(method,h)]=err;wr.writerow([method,h,steps,last[ix['q1']],last[ix['v1']],err,bal,last[ix['total']],z['rows'][0][ix['total']]])
    assert all(errors[('rk4',h)]<errors[('euler',h)] for h in (.1,.05,.025,.0125))
    assert errors[('rk4',.05)]/errors[('rk4',.025)]>10
    assert errors[('rk4',.025)]/errors[('rk4',.0125)]>10
if __name__=='__main__':run()
