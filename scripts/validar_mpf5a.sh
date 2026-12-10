#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
DEPS="$(cd "${VMAR_F5A_DEPS:-$ROOT/..}" && pwd)"
WORK="${VMAR_F5A_WORK:-$ROOT/build-mpf5a}"
case "$WORK" in /*) ;; *) echo 'Use absolute workspace'; exit 2;; esac
E="$WORK/evidence"; PREFIX="$WORK/install"
export VMAR_PREFIX="$PREFIX" CC="${CC:-clang}"
PYTHON="${PYTHON:-python3}"
case "$(uname -s)" in Darwin) ext=dylib;; Linux) ext=so;; *) exit 2;; esac
export VMAR_DMB_LIBRARY="$PREFIX/lib/libvmar_dindifmbody.$ext"
cd "$ROOT"
trap 'echo "Stage failed at line $LINENO; inspect $E" >&2' ERR
require_native(){
 "$PYTHON" - "$WORK" <<'PYVERIFY'
import hashlib,json,pathlib,platform,sys
w=pathlib.Path(sys.argv[1]); e=w/'evidence'; ext='dylib' if platform.system()=='Darwin' else 'so'
def digest(p): return hashlib.sha256(p.read_bytes()).hexdigest()
r=json.loads((e/'native.json').read_text()); lock=json.loads((e/'binary-lock.json').read_text())
a={n:digest(w/'install'/'lib'/f'libvmar_{n}.{ext}') for n in ('numalg','geoalgspa','cinestart','dindifmbody')}
if r['stage']!='native' or r['binaries']!=lock or a!=lock or any(digest(e/x)!=h for x,h in r['logs'].items()): raise SystemExit('Native receipt or binary hashes mismatch')
PYVERIFY
}
case "${1:-}" in
 deps)
  if [ -e "$WORK" ]; then echo "Use new workspace: $WORK"; exit 2; fi
  mkdir -p "$E" "$WORK/sources"
  # Exportar revisiones fijadas sin alterar las ramas o los archivos locales.
  while read -r name version commit url; do
    src="$DEPS/vMAR.$name"; dst="$WORK/sources/vMAR.$name"
    if [ -e "$src/.git" ]; then
      git -C "$src" cat-file -e "$commit^{commit}"
      mkdir "$dst"
      git -C "$src" archive "$commit" | tar -xf - -C "$dst"
      printf '%s HEAD=%s archived=%s\n' "$name" "$(git -C "$src" rev-parse HEAD)" "$commit" >> "$E/source-provenance.log"
    else
      # Snapshot sin metadatos Git: comprobación posterior de hashes fijados.
      cp -R "$src" "$dst"
      printf '%s local snapshot; Git provenance unavailable\n' "$name" >> "$E/source-provenance.log"
    fi
  done < "$ROOT/docs/dependencies.lock"
  DEPS="$WORK/sources"
"$PYTHON" scripts/verify_sources.py "$DEPS" > "$E/source-lock.log" 2>&1
cat "$E/source-provenance.log" >> "$E/source-lock.log"
for dep in NumAlg GeoAlgSpa CinEstArt; do
 cmake -S "$DEPS/vMAR.$dep" -B "$WORK/$dep" -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$PREFIX" -DCMAKE_INSTALL_LIBDIR=lib -DCMAKE_PREFIX_PATH="$PREFIX" -DBUILD_TESTING=OFF > "$E/$dep.log" 2>&1
 cmake --build "$WORK/$dep" --parallel 4 >> "$E/$dep.log" 2>&1
 cmake --install "$WORK/$dep" >> "$E/$dep.log" 2>&1
done
  (cd "$PREFIX/lib" && shasum -a 256 "libvmar_numalg.$ext" "libvmar_geoalgspa.$ext" "libvmar_cinestart.$ext") > "$E/dependencies.sha256"
  echo "Dependencies installed: $PREFIX";;
 native)
  test ! -e "$WORK/release"
  (cd "$PREFIX/lib" && shasum -a 256 -c "$E/dependencies.sha256")
  DEPS="$WORK/sources"
  "$PYTHON" scripts/verify_sources.py "$DEPS" > "$E/source-lock.log" 2>&1
  cat "$E/source-provenance.log" >> "$E/source-lock.log"
cmake -S "$ROOT" -B "$WORK/release" -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$PREFIX" -DCMAKE_INSTALL_PREFIX="$PREFIX" -DCMAKE_INSTALL_LIBDIR=lib > "$E/native-build.log" 2>&1
cmake --build "$WORK/release" --parallel 4 >> "$E/native-build.log" 2>&1
ctest --test-dir "$WORK/release" --output-on-failure > "$E/ctest.log" 2>&1
cmake --install "$WORK/release" >> "$E/native-build.log" 2>&1
cmake -S "$ROOT/examples/installed" -B "$WORK/consumer" -DCMAKE_PREFIX_PATH="$PREFIX" > "$E/consumer-build.log" 2>&1
cmake --build "$WORK/consumer" >> "$E/consumer-build.log" 2>&1
"$WORK/consumer/consumer" > "$E/consumer.log"
cmake -S "$ROOT" -B "$WORK/sanitize" -DCMAKE_BUILD_TYPE=Debug -DDMB_SANITIZE=ON -DCMAKE_PREFIX_PATH="$PREFIX" > "$E/san-build.log" 2>&1
cmake --build "$WORK/sanitize" --parallel 4 >> "$E/san-build.log" 2>&1
ctest --test-dir "$WORK/sanitize" --output-on-failure > "$E/san-ctest.log" 2>&1
"$WORK/release/dmb_bench" > "$E/benchmark.csv"
case "$(uname -s)" in Darwin) ext=dylib;; Linux) ext=so;; *) echo 'Unsupported gate platform'; exit 2;; esac
export VMAR_DMB_LIBRARY="$PREFIX/lib/libvmar_dindifmbody.$ext"
if [ "$ext" = dylib ]; then nm -gU "$VMAR_DMB_LIBRARY" > "$E/symbols.log"; else nm -D --defined-only "$VMAR_DMB_LIBRARY" > "$E/symbols.log"; fi
"$PYTHON" scripts/receipts.py snapshot "$WORK"
"$PYTHON" scripts/receipts.py record "$WORK" native ctest.log san-ctest.log consumer.log symbols.log source-lock.log
  cat "$E/ctest.log" "$E/san-ctest.log" "$E/consumer.log"
  echo "MP-F5-A native PASS: $E";;
 python)
  require_native
  test ! -e "$WORK/python-src"
cp -R "$ROOT/bindings/python" "$WORK/python-src"
"$PYTHON" -m pip install --no-build-isolation --no-deps --target "$WORK/py-installed" "$WORK/python-src" > "$E/python-install.log" 2>&1
(cd "$WORK"; PYTHONPATH="$WORK/py-installed" "$PYTHON" -m pytest -q "$WORK/python-src/tests") > "$E/python-pytest.log" 2>&1
PYTHONPATH="$WORK/py-installed" "$PYTHON" "$ROOT/reference/oracle_python.py" > "$E/python-oracle.log" 2>&1
"$PYTHON" scripts/receipts.py record "$WORK" python python-pytest.log python-oracle.log
  cat "$E/python-pytest.log" "$E/python-oracle.log";;
 R)
  require_native
  command -v Rscript >/dev/null; command -v R >/dev/null
  Rscript -e 'stopifnot(requireNamespace("roxygen2",quietly=TRUE),requireNamespace("testthat",quietly=TRUE))'
  test ! -e "$WORK/R-src"
mkdir "$WORK/Rlib"; export R_LIBS="$WORK/Rlib${R_LIBS:+:$R_LIBS}"
cp -R "$ROOT/bindings/R" "$WORK/R-src"
rm "$WORK/R-src/NAMESPACE" "$WORK/R-src/man/construir_modelo_fisico.Rd"
Rscript -e 'roxygen2::roxygenise(commandArgs(TRUE)[1])' "$WORK/R-src" > "$E/R-roxygen.log" 2>&1
test -s "$WORK/R-src/NAMESPACE"; test -s "$WORK/R-src/man/construir_modelo_fisico.Rd"
R CMD INSTALL -l "$WORK/Rlib" "$WORK/R-src" > "$E/R-install.log" 2>&1
Rscript "$ROOT/reference/oracle_R.R" > "$E/R-oracle.log" 2>&1
(cd "$WORK"; R CMD build --no-build-vignettes R-src > "$E/R-build.log" 2>&1; R CMD check --no-manual --no-vignettes vMAR.DinDifMBody_0.2.0.tar.gz > "$E/R-check.log" 2>&1)
grep -q 'Status: OK' "$E/R-check.log"
"$PYTHON" scripts/receipts.py record "$WORK" R R-roxygen.log R-install.log R-oracle.log R-check.log
  cat "$E/R-oracle.log"; tail -n 12 "$E/R-check.log";;
 final)
  require_native
  "$PYTHON" scripts/receipts.py consolidate "$WORK" | tee "$E/final.log";;
 *) echo 'Usage: bash scripts/validar_mpf5a.sh {deps|native|R|python|final}'; exit 2;;
esac
