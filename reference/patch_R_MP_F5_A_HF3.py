"""Apply the one-line Unicode escape to the staged R source; do not change originals."""
import hashlib
import pathlib
import sys
pkg = pathlib.Path(sys.argv[1])
p = pkg / 'R' / 'physical.R'
m = pkg / 'src' / 'Makevars'
original = p.read_bytes()
assert hashlib.sha256(original).hexdigest() == 'fecba124ef45eba19045d5500d189a658b46d0a3f8543bbf82ec8af23f43c5ec', 'Unexpected physical.R source hash'
assert hashlib.sha256(m.read_bytes()).hexdigest() == '7b4b918f3476fd40498bfc10449e2f22fafc4b8b76a65ace3f3e7419478d9fc7', 'Unexpected package Makevars source hash'
old = 'stop("Dimensiones o tipos de transporte inválidos")'.encode('utf-8')
new = br'stop("Dimensiones o tipos de transporte inv\u00e1lidos")'
assert original.count(old) == 1
patched = original.replace(old, new)
assert all(b < 128 for line in patched.splitlines() if not line.lstrip().startswith(b'#') for b in line)
p.write_bytes(patched)
print('R-HF3: one runtime string escaped; Spanish comments and documentation preserved')
print('physical.R original SHA256:', hashlib.sha256(original).hexdigest())
print('physical.R patched SHA256:', hashlib.sha256(patched).hexdigest())
print('Portable package Makevars SHA256:', hashlib.sha256(m.read_bytes()).hexdigest())
