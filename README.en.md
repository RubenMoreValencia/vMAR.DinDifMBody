# vMAR.DinDifMBody 1.1.0 — DMB-H01 candidate

**Native multibody dynamics and differential simulation · DSNeuralRNAS philosophy**  
Rubén Alexander More Valencia · 2026 · MIT · [Español](README.md)

A C23 scientific engine for fixed-root articulated trees: physical representation and spatial inertia, recursive Newton–Euler inverse dynamics (RNEA), composite-rigid-body mass matrix (CRBA), forward dynamics via CRBA–Cholesky or articulated-body algorithm (ABA), energy and power diagnostics, and time integration using the original vMAR `vmar_step` (explicit Euler / classical RK4). R and Python bindings call the native engine; no mathematical fallback is provided.

**Status:** 1.0.0 retains its accepted baseline. For candidate 1.1.0, the investigator reported C23 PASS (77/77 Release and 77/77 ASan/UBSan, six consumers) and R PASS (R CMD check: Status: OK, oracles and six labs); Python and final consolidation remain pending. Therefore 1.1.0 is still a candidate and must not yet be tagged or published as a release. See the [candidate status](docs/ESTADO_CANDIDATO_1.1.0.md), [acceptance sequence](docs/ACEPTACION_DMB_H01.md), and [GitHub Desktop publication guide](docs/PUBLICACION.md). Source code is available in the [public repository](https://github.com/RubenMoreValencia/vMAR.DinDifMBody).

Here, **differential** refers to ordinary differential equations (ODEs) and time integration of multibody systems, not automatic differentiation or *differentiable physics*. JVPs, VJPs and automatic trajectory gradients are not provided.

## Scope and architecture

Fixed root, acyclic tree, 1–256 bodies, 0–255 scalar coordinates, fixed/revolute/prismatic joints, nq=nv, SI, angular-linear spatial order. World-frame uniform gravity; body-local external wrenches. Singular physical models can be observed, but a nonunique/unresolved forward solution cannot be integrated. No closed loops, floating base, contact, DAE, adaptive time stepping or stateful controller. Candidate 1.1.0 adds memoryless stage providers that compute effort and external loads from t, q and v. See [scientific fundamentals](docs/FUNDAMENTOS_CIENTIFICOS.md), [candidate API/ABI 1.1.0](docs/API_ABI_1.1.0.md), and [scope](docs/ALCANCE_Y_LIMITES.md).

## Build and validation

macOS/Linux, Clang/AppleClang with C23 support, CMake supporting `C_STANDARD 23` (3.31+ recommended), Python ≥3.10. The validated toolchain is Clang on Linux and AppleClang on macOS. GCC is outside the 1.0.0 acceptance matrix: compatibility has not been certified, rather than ruled out. The runner defaults to `CC=clang` and respects an explicit `CC`. Use the validated compiler for reproduction. R plus `roxygen2` and `testthat` for the R gate. Matplotlib and Jupyter are optional visualization tools. Place the following pinned dependency repositories beside this project, or point `VMAR_DEPS` at their parent directory:

- [vMAR.NumAlg 1.2.0](https://github.com/RubenMoreValencia/vMAR.NumAlg)
- [vMAR.GeoAlgSpa 1.0.0](https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa)
- [vMAR.CinEstArt 1.1.0](https://github.com/RubenMoreValencia/vMAR.CinEstArt)

Exact declared revisions and build-source hashes are in [dependencies.lock](docs/dependencies.lock) and `docs/dependencies-build.sha256`. All three repositories and pinned commits were accessible on GitHub at the documentation review. Tags are recommended publication references, not substitutes for exact commit pins; see the [dependency versioning table](docs/PUBLICACION.md#4-dependencias-y-versionado). The runner uses `git archive` of locally available pins when Git metadata is present, or checks a local snapshot against the source hashes. It never changes dependency branches. Snapshot matching does not independently attest Git commit association. The original vMAR 0.1.16 integrator is privately compiled from the supplied project snapshot, with a separate source hash lock and license.

From this repository root:

```bash
shasum -a 256 -c SHA256SUMS
bash scripts/validar.sh native
```

`SHA256SUMS` is the sole current distribution-wide manifest. Legacy `SHA256SUMS_CLION` and `SHA256SUMS_R_HF1`–`HF3`, if present, document historical MP-F5-A continuity and are not 1.0.0 validation inputs. See [integrity policy](docs/PUBLICACION.md#3-integridad-y-archivos-históricos).

In a fresh RStudio session, set the working directory to the same repository root:

```r
source("reference/run_in_RStudio.R", encoding = "UTF-8")
# Optional: six application labs and figures
source("examples/labs/run_labs.R", encoding = "UTF-8")
```

Then in the terminal:

```bash
bash scripts/validar.sh python
bash scripts/validar.sh final
```

The R gate regenerates eight Rd files and NAMESPACE, checks and installs the package, executes reference oracles and all six R labs, then synchronizes generated help files and generator metadata into the publication source. Python installs and tests the binding, independent oracles and six application labs. All three receipts must identify the same installed libraries. The [published local acceptance summary](evidence/LOCAL_ACCEPTANCE.md) records the macOS 1.0.0 baseline; 1.1.0 remains a candidate until its own native, Python and R receipts pass. Set `VMAR_DEPS` to the directory containing the three pinned dependency repositories and `VMAR_BUILD_DIR` to a dedicated validation folder, then use the same values in Terminal and RStudio. On a new installation, tool setup may require access to pip. No additional mathematics runtime is required.

## Examples and scientific documentation

```bash
bash scripts/validar.sh example-python
bash scripts/validar.sh labs-python
```

- [Six labs](examples/labs/README.md) and [Jupyter notebook](examples/labs/MP_F5_Final.ipynb).
- [API/ABI 1.1.0 candidate](docs/API_ABI_1.1.0.md), [scientific foundations](docs/FUNDAMENTOS_CIENTIFICOS.md), [formal references](docs/REFERENCIAS.md), [BibTeX](docs/references.bib).
- [DMB-H01 acceptance sequence](docs/ACEPTACION_DMB_H01.md) (Spanish; macOS stages).
- [Traceability matrix](docs/TRAZABILIDAD_FINAL.csv), [reproducibility](docs/REPRODUCIBILIDAD.md), [limitations](docs/ALCANCE_Y_LIMITES.md), [publication guide](docs/PUBLICACION.md).
- [Evidence](evidence/STATUS.md), [changelog](CHANGELOG.md), [citation metadata](CITATION.cff).

![Native pendulum trajectories and work balance](docs/figures/pendulum.png)

The DMB-H01 stage provider reads each integrator stage state and returns effort and external loads to the native integrator:

![DMB-H01 stage provider flow diagram](docs/figures/dmb-h01-stage-provider.svg)

The 1.0.0 contribution is the modular integration and reproducible implementation of established algorithms, not a claim to have invented RNEA, CRBA, ABA, or RK4. Cite the software and the relevant mathematical literature. Source distribution under MIT; the vendored vMAR core retains its own MIT notice. No software DOI has been assigned. Cite the inspected commit or the release tag once the author publishes it.
