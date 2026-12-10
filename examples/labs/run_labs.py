"""Six reproducible application labs. Engine is the only dynamics runtime.
Independent formulas/assertions are checks, not fallback solvers.
Run from the repository root after native + Python installation.
"""
import csv
import math
import sys
from pathlib import Path
from vmar_dindifmbody import Engine, PhysicalError


def pose(to, fr, x=0., rotation=None):
    return list(rotation if rotation is not None else [1,0,0,0,1,0,0,0,1])+[x,0,0,to,fr]


def prop(frame, mass, d, J):
    return [frame,1,mass,d,0,0,J,0,0,0,J,0,0,0,J]


def pendulum(singular=False):
    return ([1,2],[-1,0],[0,1],[[0,0,0],[0,0,1]],
            [pose(1,1),pose(1,2)],
            [prop(2,2,0.,0.) if singular else [2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2]])


def chain(kind=1):
    return ([1,2,3],[-1,0,1],[0,1,kind],[[0,0,0],[0,0,1],[0,0,1] if kind==1 else [1,0,0]],
            [pose(1,1),pose(1,2),pose(2,3,.8)],[prop(2,2,.4,.2),prop(3,1.5,.3,.1)])


def branch():
    # World<-root rotates +90 degrees about z. Independent x/z sliders.
    return ([1,2,3],[-1,0,0],[0,2,2],[[0,0,0],[1,0,0],[0,0,1]],
            [pose(999,1,rotation=[0,-1,0,1,0,0,0,0,1]),pose(1,2),pose(1,3)],
            [prop(2,2,0,.2),prop(3,3,0,.3)])


def near(a,b,tol=2e-10):
    if not math.isfinite(a) or abs(a-b)>tol*max(1.,abs(b)):
        raise AssertionError((a,b,tol))


def vector_near(a,b,tol=2e-10):
    assert len(a)==len(b)
    for x,y in zip(a,b): near(x,y,tol)


def records(z):
    return [dict(zip(z['columns'],r)) for r in z['rows']]


def run_labs(output=None, verbose=True):
    e=Engine(); g=[0,-9.81,0]; out={}; metrics=[]
    def mark(lab,metric,value):
        metrics.append(dict(lab=lab,metric=metric,value=value))
    def passed(lab):
        if verbose: print(lab+' PASS')
    def check_balance(rows,tol=1e-5):
        b=max(abs(r['work_balance']) for r in rows);assert b<tol;return b
    # LAB-01: physical pendulum, two energy formulas and step refinement.
    p=pendulum(); m=e.build(*p);near(m['bodies'][1]['spatial'][2][2],1.48)
    for h in (.02,.01):
        rows=records(e.trajectory(*p,[-math.pi/6],[0],[0],g,step=h,steps=round(2/h)))
        mark('LAB-01',f'max_work_residual_h{h}',check_balance(rows));out[f'LAB-01_h{h}']=rows
        for r in rows: near(r['kinetic'],r['kinetic_matrix']);near(r['total'],.5*1.48*r['v1']**2+15.696*math.sin(r['q1']))
    assert metrics[-1]['value']<metrics[-2]['value'];passed('LAB-01')
    # LAB-02: prescribed RR states; inverse feedforward and exact matrix.
    rr=chain(); sweep=[]
    for i in range(41):
        t=i*.05;q=[.4*math.sin(t),.3*math.cos(t)];v=[.4*math.cos(t),-.3*math.sin(t)];a=[-.4*math.sin(t),-.3*math.cos(t)]
        tau=e.inverse(*rr,q,v,a,g)['tau'];z=e.operators(*rr,q,v,g);ref=e.operators(*rr,q,v,g,method='rnea')
        A=.62+1.5*(.73+.48*math.cos(q[1]));B=.1+1.5*(.09+.24*math.cos(q[1]));D=.235
        vector_near(z['M'][0],[A,B]);vector_near(z['M'][1],[B,D]);vector_near(z['M'][0],ref['M'][0]);vector_near(z['M'][1],ref['M'][1])
        aa=e.forward(*rr,q,v,tau,g);bb=e.forward(*rr,q,v,tau,g,method='crba');assert aa['solution']==bb['solution']=='unique';vector_near(aa['a'],a);vector_near(bb['a'],a)
        sweep.append(dict(time=t,q1=q[0],q2=q[1],tau1=tau[0],tau2=tau[1],a1=aa['a'][0],a2=aa['a'][1],M11=A,M12=B,M22=D))
    out['LAB-02']=sweep;mark('LAB-02','prescribed_states',len(sweep));passed('LAB-02')
    # LAB-03: RP coupling, analytic mass and velocity bias, then trajectory.
    rp=chain(2);q=[.4,.1];v=[.7,-.3];a=[.8,.2];rad=.8+q[1]+.3
    z=e.operators(*rp,q,v,g);vector_near(z['M'][0],[.62+1.5*rad*rad,0]);vector_near(z['M'][1],[0,1.5]);vector_near(z['b'],[3*rad*v[0]*v[1],-1.5*rad*v[0]**2]);tau=e.inverse(*rp,q,v,a,g)['tau'];vector_near(e.forward(*rp,q,v,tau,g)['a'],a)
    rows=records(e.trajectory(*rp,q,v,tau,g,step=.005,steps=40));out['LAB-03']=rows;mark('LAB-03','max_work_residual',check_balance(rows));passed('LAB-03')
    # LAB-04: independently forced spatial branches, exact motion and support.
    tr=branch();ext=[[0]*6,[0,0,0,2,0,0],[0,0,0,0,0,3]];a=[1.19,2.];tau=[20.,3.]
    inv=e.inverse(*tr,[0,0],[0,0],a,g,ext);vector_near(inv['tau'],tau);vector_near(inv['root_reaction'],[0,0,0,49.43,0,3])
    rows=records(e.trajectory(*tr,[0,0],[0,0],tau,g,ext,step=.02,steps=50));out['LAB-04']=rows
    for r in rows:
        t=r['time'];vector_near([r['q1'],r['q2']],[.5*x*t*t for x in a]);vector_near([r['v1'],r['v2']],[x*t for x in a]);near(r['joint_work'],20*r['q1']+3*r['q2']);near(r['external_work'],2*r['q1']+3*r['q2'])
    mark('LAB-04','max_work_residual',check_balance(rows));mark('LAB-04','root_local_Fx',inv['root_reaction'][3]);passed('LAB-04')
    # LAB-05: admissible point mass on its rotation axis; no invented acceleration.
    s=pendulum(True);assert e.build(*s)['nv']==1;z=e.operators(*s,[0],[0]);near(z['M'][0][0],0)
    for u,sol in ((0,'nonunique'),(1,'incompatible')):
        f=e.forward(*s,[0],[0],[u]);assert f['a'] is None and f['solution']==sol
        try: e.trajectory(*s,[0],[0],[u],step=.01,steps=2)
        except PhysicalError as err: assert err.status==10
        else: raise AssertionError('singular trajectory accepted')
    mark('LAB-05','singular_rejections',2);passed('LAB-05')
    # LAB-06: identical baseline through t=1; intervention thereafter, work identity.
    base=out['LAB-01_h0.01'];r=records(e.trajectory(*p,[-math.pi/6],[0],[[0.]]*100+[[2.]]*100,g,step=.01,steps=200));out['LAB-06']=r
    for i in range(101): vector_near([r[i]['q1'],r[i]['v1']],[base[i]['q1'],base[i]['v1']])
    near(r[-1]['joint_work'],2*(r[-1]['q1']-r[100]['q1']));assert abs(r[-1]['q1']-base[-1]['q1'])>.1
    mark('LAB-06','joint_work',r[-1]['joint_work']);mark('LAB-06','max_work_residual',check_balance(r));passed('LAB-06')
    if output is not None:
        output=Path(output);output.mkdir(parents=True,exist_ok=True)
        for name,rows in {**out,'metrics':metrics}.items():
            with (output/(name+'.csv')).open('w',newline='',encoding='utf8') as f:
                w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
    return out,metrics

if __name__=='__main__':
    run_labs(sys.argv[1] if len(sys.argv)>1 else 'build-vmar/labs/python')
