#!/usr/bin/env bash
# Usage: bash scripts/validate.sh /path/to/three/sibling/source/trees /absolute/workspace
# Workspace must be new; evidence and installation remain outside the source tree.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
DEPS="$(cd "${1:?source parent required}" && pwd)"
WORK="${2:?absolute new workspace required}"
case "$WORK" in /*) ;; *) echo 'Workspace must be absolute' >&2; exit 2;; esac
if [ -e "$WORK" ]; then echo 'Use a new workspace' >&2; exit 2; fi
mkdir -p "$WORK/evidence"; E="$WORK/evidence"; PREFIX="$WORK/install"; export VMAR_PREFIX="$PREFIX"
export CC="${CC:-clang}"
PYTHON="${PYTHON:-python3}"
cd "$ROOT"
"$PYTHON" scripts/verify_sources.py "$DEPS" > "$E/source-lock.log" 2>&1
for dep in NumAlg GeoAlgSpa CinEstArt; do
 cmake -S "$DEPS/vMAR.$dep" -B "$WORK/$dep" -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$PREFIX" -DCMAKE_INSTALL_LIBDIR=lib -DCMAKE_PREFIX_PATH="$PREFIX" -DBUILD_TESTING=OFF > "$E/$dep.log" 2>&1
 cmake --build "$WORK/$dep" --parallel 4 >> "$E/$dep.log" 2>&1
 cmake --install "$WORK/$dep" >> "$E/$dep.log" 2>&1
done
cmake -S "$ROOT" -B "$WORK/dmb" -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$PREFIX" -DCMAKE_INSTALL_PREFIX="$PREFIX" -DCMAKE_INSTALL_LIBDIR=lib > "$E/native-build.log" 2>&1
cmake --build "$WORK/dmb" --parallel 4 >> "$E/native-build.log" 2>&1
ctest --test-dir "$WORK/dmb" --output-on-failure > "$E/ctest.log" 2>&1
cmake --install "$WORK/dmb" >> "$E/native-build.log" 2>&1
cmake -S "$ROOT/examples/installed" -B "$WORK/consumer" -DCMAKE_PREFIX_PATH="$PREFIX" > "$E/consumer-build.log" 2>&1
cmake --build "$WORK/consumer" >> "$E/consumer-build.log" 2>&1
"$WORK/consumer/consumer" > "$E/consumer.log"
cmake -S "$ROOT" -B "$WORK/san" -DCMAKE_BUILD_TYPE=Debug -DDMB_SANITIZE=ON -DCMAKE_PREFIX_PATH="$PREFIX" > "$E/san-build.log" 2>&1
cmake --build "$WORK/san" --parallel 4 >> "$E/san-build.log" 2>&1
ctest --test-dir "$WORK/san" --output-on-failure > "$E/san-ctest.log" 2>&1
"$WORK/dmb/dmb_bench" > "$E/benchmark.csv"
case "$(uname -s)" in Darwin) ext=dylib;; Linux) ext=so;; *) echo 'Unsupported gate platform'; exit 2;; esac
export VMAR_DMB_LIBRARY="$PREFIX/lib/libvmar_dindifmbody.$ext"
if [ "$ext" = dylib ]; then nm -gU "$VMAR_DMB_LIBRARY" > "$E/symbols.log"; else nm -D --defined-only "$VMAR_DMB_LIBRARY" > "$E/symbols.log"; fi
"$PYTHON" scripts/receipts.py snapshot "$WORK"
"$PYTHON" scripts/receipts.py record "$WORK" native ctest.log san-ctest.log consumer.log symbols.log source-lock.log
# Install outside the checkout. Dependencies for validation must already be available.
cp -R "$ROOT/bindings/python" "$WORK/python-src"
"$PYTHON" -m pip install --no-build-isolation --no-deps --target "$WORK/py-installed" "$WORK/python-src" > "$E/python-install.log" 2>&1
(cd "$WORK"; PYTHONPATH="$WORK/py-installed" "$PYTHON" -m pytest -q "$WORK/python-src/tests") > "$E/python-pytest.log" 2>&1
PYTHONPATH="$WORK/py-installed" "$PYTHON" "$ROOT/reference/oracle_python.py" > "$E/python-oracle.log" 2>&1
"$PYTHON" scripts/receipts.py record "$WORK" python python-pytest.log python-oracle.log
if ! command -v Rscript >/dev/null || ! command -v R >/dev/null; then echo 'R unavailable; final consolidation pending' | tee "$E/R-pending.log"; exit 3; fi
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
"$PYTHON" scripts/receipts.py consolidate "$WORK" | tee "$E/final.log"
