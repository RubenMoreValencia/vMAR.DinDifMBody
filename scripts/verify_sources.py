import hashlib, pathlib, subprocess, sys
root=pathlib.Path(sys.argv[1]); docs=pathlib.Path(__file__).resolve().parents[1]/'docs'
for row in (docs/'dependencies-build.sha256').read_text().splitlines():
    expected,name=row.split(maxsplit=1); path=root/name
    if hashlib.sha256(path.read_bytes()).hexdigest()!=expected:raise SystemExit(f'Build source mismatch: {name}')
for row in (docs/'dependencies.lock').read_text().splitlines():
    name,version,commit,url=row.split(); path=root/f'vMAR.{name}'
    if (path/'.git').exists():
        actual=subprocess.check_output(['git','-C',str(path),'rev-parse','HEAD'],text=True).strip()
        if actual!=commit:raise SystemExit(f'{name}: HEAD {actual} != {commit}')
        print(name,version,'Git HEAD verified',actual)
    else:print(name,version,'local build snapshot verified; Git commit association not independently attested',commit)
print('All listed build source SHA-256 verified')
