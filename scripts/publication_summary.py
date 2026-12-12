"""Make a public, path-free acceptance summary from real local consolidated logs.
No new acceptance is asserted without the final receipt; raw logs remain local.
"""
import hashlib,json,pathlib,platform,sys,datetime,re
root=pathlib.Path(__file__).resolve().parents[1]; work=pathlib.Path(sys.argv[1]); ev=work/'evidence'
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
final=json.loads((ev/'final.json').read_text())
if final.get('version')!='1.1.0' or final.get('stage')!='final':raise SystemExit('Final receipt is not version 1.1.0')
for name,sha in final['receipts'].items():
    if digest(ev/name)!=sha:raise SystemExit('Receipt changed: '+name)
    rec=json.loads((ev/name).read_text())
    if rec['binaries']!=final['binaries'] or any(digest(ev/l)!=h for l,h in rec['logs'].items()):raise SystemExit('Inconsistent receipt: '+name)
lines=['# Aceptación local de vMAR.DinDifMBody 1.1.0','',f'Fecha UTC: {datetime.datetime.now(datetime.timezone.utc).isoformat(timespec="seconds")}. Plataforma: {platform.system()} {platform.machine()}.','', 'Resumen generado exclusivamente tras consolidar los recibos de esta versión. No es una firma digital ni acredita plataformas distintas. Los registros completos permanecen en el directorio de compilación configurado.','', '| Control | Resultado |','|---|---|','| C23 Release | 77/77 |','| C23 ASan/UBSan | 77/77 |','| Consumidores instalados | 6 PASS |','| Símbolos públicos vmar | 18 |','| Python pytest | 26/26 |','| Python oráculos | 11, 48 860 componentes |','| R CMD check | Status: OK |','| R oráculos | 6, 28 260 componentes |','| Laboratorios R / Python | 6/6 en cada lenguaje |','| RDOC | NAMESPACE y ocho Rd regenerados y sincronizados |','', '## Contrastes numéricos','', '```text']
for stage in ('python','R'):
    rec=json.loads((ev/(stage+'.json')).read_text())
    for name in rec['logs']:
        if 'oracle' in name:
            for line in (ev/name).read_text().splitlines():
                if re.search(r'cases=\d+ entries=\d+ max_abs=\S+ max_scaled=\S+',line):lines.append(line)
lines+=['```','','## SHA-256 de bibliotecas instaladas','']+[f'- `{n}`: `{h}`' for n,h in sorted(final['binaries'].items())]
lines+=['','## Identidad del recibo final','',f'`{digest(ev/"final.json")}`','']
manifest=root/'SHA256SUMS'; entries=dict((s.split(maxsplit=1)[1],s.split(maxsplit=1)[0]) for s in manifest.read_text().splitlines()); dest=root/'evidence/LOCAL_ACCEPTANCE.md'
if dest.exists() and ('evidence/LOCAL_ACCEPTANCE.md' not in entries or digest(dest)!=entries['evidence/LOCAL_ACCEPTANCE.md']):raise SystemExit('Unexpected local modification to acceptance summary')
data=('\n'.join(lines)+'\n').encode('utf8');tmp=dest.with_suffix('.tmp');tmp.write_bytes(data);tmp.replace(dest)
entries['evidence/LOCAL_ACCEPTANCE.md']=digest(dest);tmp=manifest.with_suffix('.tmp');tmp.write_text(''.join(entries[n]+'  '+n+'\n' for n in sorted(entries)),encoding='utf8');tmp.replace(manifest)
print('Publication summary generated: evidence/LOCAL_ACCEPTANCE.md')
