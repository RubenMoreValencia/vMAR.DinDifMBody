"""Verify native evidence before touching R stage; no receipt is generated."""
import hashlib,json,pathlib,platform,sys
w=pathlib.Path(sys.argv[1]); e=w/'evidence'
ext={'Darwin':'dylib','Linux':'so'}[platform.system()]
def digest(p): return hashlib.sha256(p.read_bytes()).hexdigest()
r=json.loads((e/'native.json').read_text()); lock=json.loads((e/'binary-lock.json').read_text())
expected={'ctest.log','san-ctest.log','consumer.log','symbols.log','source-lock.log','benchmark-forward.csv','vmar-core-lock.log'}
a={n:digest(w/'install'/'lib'/f'libvmar_{n}.{ext}') for n in ('numalg','geoalgspa','cinestart','dindifmbody')}
if r['stage']!='native' or r.get('version')!='1.0.0' or set(r['logs'])!=expected or r['binaries']!=lock or a!=lock or any(digest(e/x)!=h for x,h in r['logs'].items()):
    raise SystemExit('Native receipt or binary hashes mismatch')
print('Native receipt and four installed binary hashes verified')
