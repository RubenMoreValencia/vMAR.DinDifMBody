"""Create stage receipts after successful commands; refuse inconsistent or absent evidence.
Not a signed attestation against deliberate manipulation of logs/receipts."""
import hashlib,json,pathlib,platform,sys,re,math,ctypes,csv
mode,work,*args=sys.argv[1:]; work=pathlib.Path(work); ev=work/'evidence'
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def binaries():
    ext='dylib' if platform.system()=='Darwin' else 'so'
    return {n:digest(work/'install'/'lib'/f'libvmar_{n}.{ext}') for n in ('numalg','geoalgspa','cinestart','dindifmbody')}
def save(name,data):
    p=ev/name; tmp=ev/(name+'.tmp'); tmp.write_text(json.dumps(data,indent=2,sort_keys=True)+'\n'); tmp.replace(p)
def oracle(name,cases,entries,tol):
    text=(ev/name).read_text(); m=re.search(r'cases=(\d+) entries=(\d+) max_abs=(\S+) max_scaled=(\S+)',text)
    if not m or (int(m[1]),int(m[2]))!=(cases,entries):raise SystemExit('Oracle count: '+name)
    a,s=map(float,(m[3],m[4]));
    if not (math.isfinite(a) and a>=0 and math.isfinite(s) and 0<=s<=tol):raise SystemExit('Oracle tolerance: '+name)
def load(name):
    p=ev/name
    if not p.is_file(): raise SystemExit(f'Missing receipt: {p}')
    return json.loads(p.read_text())
if mode=='snapshot':
    ext='dylib' if platform.system()=='Darwin' else 'so'
    lib=ctypes.CDLL(str((work/'install'/'lib'/f'libvmar_dindifmbody.{ext}').resolve()))
    lib.vmar_dmb_abi.argtypes=[];lib.vmar_dmb_abi.restype=ctypes.c_int
    if lib.vmar_dmb_abi()!=1000:raise SystemExit('Wrong native ABI')
    save('binary-lock.json',binaries())
elif mode=='record':
    stage,*logs=args
    expected={'native':['ctest.log','san-ctest.log','consumer.log','symbols.log','source-lock.log','benchmark-forward.csv','vmar-core-lock.log'], 'python':['python-pytest.log','python-oracle.log','python-inverse-oracle.log','python-3d-oracle.log','python-mass-oracle.log','python-mass-3d-oracle.log','python-forward-oracle.log','python-forward-3d-oracle.log','python-energy-oracle.log','python-energy-3d-oracle.log','python-trajectory-oracle.log','python-trajectory-3d-oracle.log','trajectory-study.csv','labs-python.log'], 'R':['R-roxygen.log','R-install.log','R-oracle.log','R-check.log','R-inverse-oracle.log','R-mass-oracle.log','R-forward-oracle.log','R-energy-oracle.log','R-trajectory-oracle.log','R-labs.log','R-doc-sync.log']}
    if logs!=expected[stage] or binaries()!=load('binary-lock.json'):raise SystemExit('Stage inputs or binary hashes mismatch')
    for n in logs:
        if not (ev/n).is_file() or (ev/n).stat().st_size==0:raise SystemExit(f'Missing log: {n}')
    if stage=='native':
        for n in ('ctest.log','san-ctest.log'):
            if '100% tests passed, 0 tests failed out of 77' not in (ev/n).read_text():raise SystemExit(n)
        if any(x not in (ev/'consumer.log').read_text() for x in ('PHY-14 PASS','RNEA consumer PASS','MASS consumer PASS','FWD consumer PASS','ENE consumer PASS','DIF consumer PASS')):raise SystemExit('consumer')
        names=('abi','build','build_flat','get','reframe','inverse','inverse_flat','operators','operators_flat','forward','forward_flat','energy','energy_flat','field','trajectory','trajectory_flat','trajectory_provider','trajectory_provider_flat'); symbols=(ev/'symbols.log').read_text()
        exported={m[1] for m in re.finditer(r'\b_?(vmar_[A-Za-z0-9_]+)\s*$',symbols,re.M)}
        if exported!={'vmar_dmb_'+x for x in names}:raise SystemExit('Unexpected native exports: '+str(exported))
        rows=list(csv.DictReader((ev/'benchmark-forward.csv').read_text().splitlines()))
        if len(rows)!=10 or {(int(r['bodies']),r['method']) for r in rows}!={(n,m) for n in (1,4,16,64,256) for m in ('crba','aba')}:raise SystemExit('benchmark rows')
        for r in rows:
            a,rs,sec,pivot=(float(r[k]) for k in ('max_scaled_acceleration','max_rnea_residual','cpu_seconds','min_scaled_pivot'))
            if not (0<=a<=2e-8 and 0<=rs<=2e-10 and math.isfinite(sec) and sec>=0 and 0<pivot<=1):raise SystemExit('benchmark tolerance')
    elif stage=='python':
        if set(re.findall(r'^LAB-(\d\d) PASS$',(ev/'labs-python.log').read_text(),re.M))!={f'{i:02}' for i in range(1,7)}:raise SystemExit('Python labs incomplete')
        oracle('python-oracle.log',300,10800,2e-12);oracle('python-inverse-oracle.log',300,600,2e-11);oracle('python-3d-oracle.log',120,5520,2e-11)
        oracle('python-mass-oracle.log',300,7800,2e-11);oracle('python-mass-3d-oracle.log',120,8160,2e-11)
        oracle('python-forward-oracle.log',300,1200,2e-10);oracle('python-forward-3d-oracle.log',120,960,2e-10)
        oracle('python-energy-oracle.log',300,3900,2e-10);oracle('python-energy-3d-oracle.log',120,1560,2e-10)
        oracle('python-trajectory-oracle.log',30,3960,2e-10);oracle('python-trajectory-3d-oracle.log',20,4400,2e-10)
        study=list(csv.DictReader((ev/'trajectory-study.csv').read_text().splitlines()))
        errors={(r['integrator'],float(r['step'])):float(r['final_state_max_abs']) for r in study}
        hs=(.1,.05,.025,.0125)
        if len(study)!=8 or set(errors)!={(m,h) for m in ('euler','rk4') for h in hs} or any(not math.isfinite(x) or x<=0 for x in errors.values()):raise SystemExit('trajectory study rows')
        if any(errors['rk4',h]>=errors['euler',h] for h in hs) or errors['rk4',.05]/errors['rk4',.025]<=10 or errors['rk4',.025]/errors['rk4',.0125]<=10:raise SystemExit('trajectory convergence')
        if '26 passed'  not in (ev/'python-pytest.log').read_text() or 'cases=300 entries=10800' not in (ev/'python-oracle.log').read_text() or 'cases=300 entries=600' not in (ev/'python-inverse-oracle.log').read_text() or 'cases=120 entries=5520' not in (ev/'python-3d-oracle.log').read_text():raise SystemExit('python')
    else:
        if set(re.findall(r'^LAB-(\d\d) PASS$',(ev/'R-labs.log').read_text(),re.M))!={f'{i:02}' for i in range(1,7)}:raise SystemExit('R labs incomplete')
        if 'RDOC publication sync PASS' not in (ev/'R-doc-sync.log').read_text():raise SystemExit('R documentation not synchronized')
        oracle('R-oracle.log',300,10800,2e-12);oracle('R-inverse-oracle.log',300,600,2e-11)
        oracle('R-mass-oracle.log',300,7800,2e-11)
        oracle('R-forward-oracle.log',300,1200,2e-10)
        oracle('R-energy-oracle.log',300,3900,2e-10);oracle('R-trajectory-oracle.log',30,3960,2e-10)
        if 'Status: OK' not in (ev/'R-check.log').read_text() or 'cases=300 entries=10800' not in (ev/'R-oracle.log').read_text() or 'cases=300 entries=600' not in (ev/'R-inverse-oracle.log').read_text():raise SystemExit('R')
    save(stage+'.json',{'stage':stage,'version':'1.1.0','binaries':binaries(),'logs':{x:digest(ev/x) for x in logs}})
elif mode=='consolidate':
    lock=load('binary-lock.json')
    if binaries()!=lock:raise SystemExit('Binaries changed')
    expected={'native':{'ctest.log','san-ctest.log','consumer.log','symbols.log','source-lock.log','benchmark-forward.csv','vmar-core-lock.log'},'python':{'python-pytest.log','python-oracle.log','python-inverse-oracle.log','python-3d-oracle.log','python-mass-oracle.log','python-mass-3d-oracle.log','python-forward-oracle.log','python-forward-3d-oracle.log','python-energy-oracle.log','python-energy-3d-oracle.log','python-trajectory-oracle.log','python-trajectory-3d-oracle.log','trajectory-study.csv','labs-python.log'},'R':{'R-roxygen.log','R-install.log','R-oracle.log','R-check.log','R-inverse-oracle.log','R-mass-oracle.log','R-forward-oracle.log','R-energy-oracle.log','R-trajectory-oracle.log','R-labs.log','R-doc-sync.log'}}
    for stage in ['native','python','R']:
        r=load(stage+'.json')
        if r['stage']!=stage or r.get('version')!='1.1.0' or set(r['logs'])!=expected[stage] or r['binaries']!=lock or any(digest(ev/x)!=h for x,h in r['logs'].items()):raise SystemExit('Receipt mismatch: '+stage)
    save('final.json', {'stage':'final','version':'1.1.0','binaries':lock,'receipts':{stage+'.json':digest(ev/(stage+'.json')) for stage in ('native','python','R')}})
    print('MP-F5-Final technical gates consolidated on this platform; source provenance and scientific scope remain as documented.')
else:raise SystemExit('unknown mode')
