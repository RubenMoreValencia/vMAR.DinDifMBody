#!/usr/bin/env bash
# Single stable entrypoint. Native, R and Python consume the same installed binaries.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"
WORK="${VMAR_BUILD_DIR:-$ROOT/build-vmar}"
E="$WORK/evidence"; PREFIX="$WORK/install"
DEPS="$(cd "${VMAR_DEPS:-$ROOT/..}" && pwd)"
export VMAR_PREFIX="$PREFIX" CC="${CC:-clang}" VMAR_BUILD_DIR="$WORK"
PYTHON="${PYTHON:-python3}"
command -v "$PYTHON" >/dev/null || { echo 'Python >=3.10 required'; exit 2; }
PYTHON="$(command -v "$PYTHON")"
export PYTHON
case "$(uname -s)" in
 Darwin) ext=dylib; export MACOSX_DEPLOYMENT_TARGET="${MACOSX_DEPLOYMENT_TARGET:-$(sw_vers -productVersion | cut -d. -f1,2)}";;
 Linux) ext=so;;
 *) echo 'Unsupported platform'; exit 2;;
esac
export VMAR_DMB_LIBRARY="$PREFIX/lib/libvmar_dindifmbody.$ext"
mkdir -p "$E" "$WORK/attempts"
run(){ local logfile="$1"; shift; echo ">>> $logfile"; if ! "$@" > "$E/$logfile" 2>&1; then cat "$E/$logfile" >&2; echo "Failed: $logfile" >&2; return 1; fi; }
append(){ local logfile="$1"; shift; if ! "$@" >> "$E/$logfile" 2>&1; then cat "$E/$logfile" >&2; echo "Failed: $logfile" >&2; return 1; fi; }
backup(){ local dir; dir=$(mktemp -d "$WORK/attempts/$1-XXXXXX"); shift; for f in "$@"; do if [ -e "$f" ]; then mv "$f" "$dir/"; fi; done; }
require_native(){ "$PYTHON" reference/verify_native.py "$WORK"; }
prepare_deps(){
 if [ -f "$E/dependencies.sha256" ]; then
  (cd "$PREFIX/lib" && shasum -a 256 -c "$E/dependencies.sha256")
  run source-lock.log "$PYTHON" scripts/verify_sources.py "$WORK/sources"
  cat "$E/source-provenance.log" >> "$E/source-lock.log"
  return
 fi
 # Preserve incomplete dependency preparation inside the same build directory.
 backup deps "$WORK/sources" "$WORK/NumAlg" "$WORK/GeoAlgSpa" "$WORK/CinEstArt" "$WORK/install" "$E/source-provenance.log"
 mkdir -p "$WORK/sources" "$PREFIX"
 : > "$E/source-provenance.log"
 while read -r name version commit url; do
  case "$name" in
   NumAlg) src="${VMAR_NUMALG_SOURCE:-$DEPS/vMAR.NumAlg}";;
   GeoAlgSpa) src="${VMAR_GEOALGSPA_SOURCE:-$DEPS/vMAR.GeoAlgSpa}";;
   CinEstArt) src="${VMAR_CINESTART_SOURCE:-$DEPS/vMAR.CinEstArt}";;
  esac
  dst="$WORK/sources/vMAR.$name"
  [ -d "$src" ] || { echo "Missing $name source: $src (set VMAR_${name^^}_SOURCE)" >&2; exit 2; }
  if [ -e "$src/.git" ]; then
   git -C "$src" cat-file -e "$commit^{commit}"
   mkdir "$dst"; git -C "$src" archive "$commit" | tar -xf - -C "$dst"
   printf '%s HEAD=%s archived=%s\n' "$name" "$(git -C "$src" rev-parse HEAD)" "$commit" >> "$E/source-provenance.log"
  else
   cp -R "$src" "$dst"
   printf '%s local snapshot; Git provenance unavailable\n' "$name" >> "$E/source-provenance.log"
  fi
 done < docs/dependencies.lock
 run source-lock.log "$PYTHON" scripts/verify_sources.py "$WORK/sources"
 cat "$E/source-provenance.log" >> "$E/source-lock.log"
 for dep in NumAlg GeoAlgSpa CinEstArt; do
  run "$dep.log" cmake -S "$WORK/sources/vMAR.$dep" -B "$WORK/$dep" -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$PREFIX" -DCMAKE_INSTALL_LIBDIR=lib -DCMAKE_PREFIX_PATH="$PREFIX" -DBUILD_TESTING=OFF
  append "$dep.log" cmake --build "$WORK/$dep" --parallel 4
  append "$dep.log" cmake --install "$WORK/$dep"
 done
 (cd "$PREFIX/lib" && shasum -a 256 "libvmar_numalg.$ext" "libvmar_geoalgspa.$ext" "libvmar_cinestart.$ext") > "$E/dependencies.sha256.tmp"
 mv "$E/dependencies.sha256.tmp" "$E/dependencies.sha256"
 echo "Dependencies installed: $PREFIX"
}
case "${1:-}" in
 native)
  # Move only known legacy candidate artifacts; never remove user data or .git.
  legacy=("$ROOT/historical" "$ROOT/evidence/linux" "$ROOT/evidence/reproduction-linux" "$ROOT/evidence/mp-f5-b-linux" "$ROOT/evidence/mp-f5-c-linux" "$ROOT/evidence/mp-f5-d-linux" "$ROOT/evidence/mp-f5-e-linux" "$ROOT/evidence/mp-f5-f-linux" "$ROOT/examples/MP_F5_A.ipynb")
  for old in "${legacy[@]}"; do
   if [ -e "$old" ]; then backup publication-legacy "${legacy[@]}"; echo "Legacy candidate files preserved in build-vmar/attempts/publication-legacy-*"; break; fi
  done
  # Archive the previous version locally, preserving pinned dependencies and all user paths.
  previous=""
  if [ -f "$WORK/release/CMakeCache.txt" ]; then previous=$(sed -n 's/^CMAKE_PROJECT_VERSION:STATIC=//p' "$WORK/release/CMakeCache.txt"); fi
  if [ -n "$previous" ] && [ "$previous" != 1.1.0 ]; then
   history=$(mktemp -d "$WORK/attempts/version-${previous}-XXXXXX")
   for f in "$E"/*; do if [ -f "$f" ]; then cp -p "$f" "$history/"; fi; done
   for f in "$WORK"/vMAR.DinDifMBody_*.tar.gz; do if [ -f "$f" ]; then cp -p "$f" "$history/"; fi; done
   echo "Previous version evidence preserved: $history"
  fi
  # Invalidate acceptance of dependent stages before a new native build.
  backup native "$E/native.json" "$E/R.json" "$E/python.json" "$E/final.json" "$E/final.log" "$E/binary-lock.json" "$E/ctest.log" "$E/san-ctest.log" "$E/consumer.log" "$E/symbols.log" "$E/source-lock.log"
  prepare_deps
  run vmar-core-lock.log shasum -a 256 -c docs/vmar-core.sha256
  run native-build.log cmake -S "$ROOT" -B "$WORK/release" -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$PREFIX" -DCMAKE_INSTALL_PREFIX="$PREFIX" -DCMAKE_INSTALL_LIBDIR=lib
  append native-build.log cmake --build "$WORK/release" --parallel 4
  run ctest.log ctest --test-dir "$WORK/release" --output-on-failure
  append native-build.log cmake --install "$WORK/release"
  run consumer-build.log cmake -S "$ROOT/examples/installed" -B "$WORK/consumer" -DCMAKE_PREFIX_PATH="$PREFIX"
  append consumer-build.log cmake --build "$WORK/consumer" --parallel 4
  run consumer.log "$WORK/consumer/consumer"
  append consumer.log "$WORK/consumer/consumer_inverse"
  append consumer.log "$WORK/consumer/consumer_operators"
  append consumer.log "$WORK/consumer/consumer_forward"
  append consumer.log "$WORK/consumer/consumer_energy"
  append consumer.log "$WORK/consumer/consumer_trajectory"
  run san-build.log cmake -S "$ROOT" -B "$WORK/sanitize" -DCMAKE_BUILD_TYPE=Debug -DDMB_SANITIZE=ON -DCMAKE_PREFIX_PATH="$PREFIX"
  append san-build.log cmake --build "$WORK/sanitize" --parallel 4
  run san-ctest.log ctest --test-dir "$WORK/sanitize" --output-on-failure
  run benchmark.csv "$WORK/release/dmb_bench"
  run benchmark-inverse.csv "$WORK/release/dmb_bench_inverse"
  run benchmark-operators.csv "$WORK/release/dmb_bench_operators"
  run benchmark-forward.csv "$WORK/release/dmb_bench_forward"
  if [ "$ext" = dylib ]; then run symbols.log nm -gU "$VMAR_DMB_LIBRARY"; else run symbols.log nm -D --defined-only "$VMAR_DMB_LIBRARY"; fi
  "$PYTHON" scripts/receipts.py snapshot "$WORK"
  "$PYTHON" scripts/receipts.py record "$WORK" native ctest.log san-ctest.log consumer.log symbols.log source-lock.log benchmark-forward.csv vmar-core-lock.log
  cat "$E/ctest.log" "$E/san-ctest.log" "$E/consumer.log"
  echo "MP-F5-Final native PASS: $E";;
 R)
  require_native
  Rscript --vanilla reference/run_in_RStudio.R;;
 python)
  require_native
  backup python "$WORK/python-src" "$WORK/py-installed" "$E/python-install.log" "$E/python-pytest.log" "$E/python-oracle.log" "$E/python-inverse-oracle.log" "$E/python-3d-oracle.log" "$E/python-mass-oracle.log" "$E/python-mass-3d-oracle.log" "$E/python-forward-oracle.log" "$E/python-forward-3d-oracle.log" "$E/python-energy-oracle.log" "$E/python-energy-3d-oracle.log" "$E/python-trajectory-oracle.log" "$E/python-trajectory-3d-oracle.log" "$E/trajectory-study.csv" "$E/labs-python.log" "$E/python.json" "$E/final.log" "$E/final.json"
  # Prefer an already configured environment; otherwise create one in this build.
  ready(){ "$1" -c 'import sys,pytest,setuptools,wheel; from packaging.version import Version; assert sys.version_info >= (3,10) and Version(setuptools.__version__) >= Version("77")' >/dev/null 2>&1; }
  if ! ready "$PYTHON"; then
   if [ -x "$WORK/python-venv/bin/python" ] && ready "$WORK/python-venv/bin/python"; then PYTHON="$WORK/python-venv/bin/python"
   elif [ -x "$ROOT/build-mpf5a/python-venv/bin/python" ] && ready "$ROOT/build-mpf5a/python-venv/bin/python"; then PYTHON="$ROOT/build-mpf5a/python-venv/bin/python"
   else
    if [ ! -x "$WORK/python-venv/bin/python" ]; then "$PYTHON" -m venv "$WORK/python-venv"; fi
    PYTHON="$WORK/python-venv/bin/python"
    run python-tools.log "$PYTHON" -m pip install 'setuptools>=77' wheel pytest
   fi
  fi
  ready "$PYTHON" || { echo 'Python tools unavailable; inspect python-tools.log'; exit 2; }
  printf '%s\n' "$PYTHON" > "$WORK/python-executable.txt"
  cp -R bindings/python "$WORK/python-src"
  run python-install.log "$PYTHON" -m pip install --no-build-isolation --no-deps --target "$WORK/py-installed" "$WORK/python-src"
  export PYTHONPATH="$WORK/py-installed" PYTHONNOUSERSITE=1
  run python-pytest.log "$PYTHON" -m pytest -q "$WORK/python-src/tests"
  run python-oracle.log "$PYTHON" reference/oracle_python.py
  run python-inverse-oracle.log "$PYTHON" reference/oracle_inverse_python.py
  run python-3d-oracle.log "$PYTHON" reference/oracle_inverse_3d.py
  run python-mass-oracle.log "$PYTHON" reference/oracle_operators_python.py
  run python-mass-3d-oracle.log "$PYTHON" reference/oracle_operators_3d.py
  run python-forward-oracle.log "$PYTHON" reference/oracle_forward_python.py
  run python-forward-3d-oracle.log "$PYTHON" reference/oracle_forward_3d.py
  run python-energy-oracle.log "$PYTHON" reference/oracle_energy_python.py
  run python-energy-3d-oracle.log "$PYTHON" reference/oracle_energy_3d.py
  run python-trajectory-oracle.log "$PYTHON" reference/oracle_trajectory_python.py
  run python-trajectory-3d-oracle.log "$PYTHON" reference/oracle_trajectory_3d.py
  run trajectory-study.csv "$PYTHON" reference/study_trajectory.py
  run labs-python.log "$PYTHON" examples/labs/run_labs.py "$WORK/labs/python"
  "$PYTHON" scripts/receipts.py record "$WORK" python python-pytest.log python-oracle.log python-inverse-oracle.log python-3d-oracle.log python-mass-oracle.log python-mass-3d-oracle.log python-forward-oracle.log python-forward-3d-oracle.log python-energy-oracle.log python-energy-3d-oracle.log python-trajectory-oracle.log python-trajectory-3d-oracle.log trajectory-study.csv labs-python.log
  cat "$E/python-pytest.log" "$E/python-oracle.log" "$E/python-inverse-oracle.log" "$E/python-3d-oracle.log" "$E/python-mass-oracle.log" "$E/python-mass-3d-oracle.log" "$E/python-forward-oracle.log" "$E/python-forward-3d-oracle.log" "$E/python-energy-oracle.log" "$E/python-energy-3d-oracle.log" "$E/python-trajectory-oracle.log" "$E/python-trajectory-3d-oracle.log" "$E/labs-python.log"
  echo "MP-F5-Final Python PASS";;
 final)
  require_native
  rm -f "$E/final.json"
  shasum -a 256 -c SHA256SUMS > "$E/publication-manifest.log"
  "$PYTHON" scripts/receipts.py consolidate "$WORK" 2>&1 | tee "$E/final.log"
  "$PYTHON" scripts/publication_summary.py "$WORK" 2>&1 | tee -a "$E/final.log";;
 labs-python)
  require_native
  PYTHON=$(cat "$WORK/python-executable.txt")
  export PYTHONPATH="$WORK/py-installed" PYTHONNOUSERSITE=1
  "$PYTHON" examples/labs/run_labs.py "$WORK/labs/python";;
 example-python)
  require_native
  PYTHON=$(cat "$WORK/python-executable.txt")
  export PYTHONPATH="$WORK/py-installed"
  "$PYTHON" examples/trajectory.py;;
 *) echo 'Usage: bash scripts/validar.sh {native|R|python|final|labs-python|example-python}'; exit 2;;
esac
