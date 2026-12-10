# vMAR.DinDifMBody 1.0.0

**Native multibody dynamics and differential simulation · DSNeuralRNAS philosophy**  
Rubén Alexander More Valencia · 2026 · MIT · [Español](README.md)

A C23 scientific engine for fixed-root articulated trees: physical representation and spatial inertia, recursive Newton–Euler inverse dynamics (RNEA), composite-rigid-body mass matrix (CRBA), forward dynamics via CRBA–Cholesky or articulated-body algorithm (ABA), energy and power diagnostics, and time integration using the original vMAR `vmar_step` (explicit Euler / classical RK4). R and Python bindings call the native engine; no mathematical fallback is provided.

**Release status:** 1.0.0 distribution prepared for final local acceptance, not a published release. See [validation evidence](evidence/STATUS.md). 0.7.0 was accepted on macOS from investigator-supplied logs; 1.0.0 preserves the scientific kernel and requires fresh version-bound receipts.

## Scope and architecture

Fixed root, acyclic tree, 1–256 bodies, 0–255 scalar coordinates, fixed/revolute/prismatic joints, nq=nv, SI, angular-linear spatial order. World-frame uniform gravity; body-local external wrenches. Singular physical models can be observed, but a nonunique/unresolved forward solution cannot be integrated. No closed loops, floating base, contact, DAE, adaptive time stepping or closed-loop control. See [scientific fundamentals](docs/FUNDAMENTOS_CIENTIFICOS.md), [current API/ABI](docs/API_ABI_1.0.0.md), and [scope](docs/ALCANCE_Y_LIMITES.md).

## Build and validation

macOS/Linux, Clang/AppleClang with C23 support, CMake supporting `C_STANDARD 23` (3.31+ recommended), Python ≥3.10. R plus `roxygen2` and `testthat` for the R gate. Matplotlib and Jupyter are optional visualization tools. Place the following pinned dependency repositories beside this project, or point `VMAR_DEPS` at their parent directory:

- [vMAR.NumAlg 1.2.0](https://github.com/RubenMoreValencia/vMAR.NumAlg)
- [vMAR.GeoAlgSpa 1.0.0](https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa)
- [vMAR.CinEstArt 1.1.0](https://github.com/RubenMoreValencia/vMAR.CinEstArt)

Exact declared revisions and build-source hashes are in [dependencies.lock](docs/dependencies.lock) and `docs/dependencies-build.sha256`. The runner uses `git archive` of locally available pins when Git metadata is present, or checks a local snapshot against the source hashes. It never changes dependency branches. Snapshot matching does not independently attest Git commit association. The original vMAR 0.1.16 integrator is privately compiled from the supplied project snapshot, with a separate source hash lock and license.

From this repository root:

```bash
shasum -a 256 -c SHA256SUMS
bash scripts/validar.sh native
```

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

The R gate regenerates seven Rd files and NAMESPACE, checks and installs the package, executes reference oracles and all six R labs, then synchronizes only generated help files and generator metadata into the publication source. Python installs and tests the binding, independent oracles and six application labs. All three receipts must identify the same installed libraries. The local acceptance summary is generated from actual logs, while full build artifacts and private paths remain under ignored `build-vmar/`. On upgrades from earlier candidates, the native gate archives only known legacy candidate files under ignored `build-vmar/attempts/publication-legacy-*`. It does not delete their contents or touch `.git`. On a new installation, tool setup may require access to pip. No additional mathematics runtime is required.

## Examples and scientific documentation

```bash
bash scripts/validar.sh example-python
bash scripts/validar.sh labs-python
```

- [Six labs](examples/labs/README.md) and [Jupyter notebook](examples/labs/MP_F5_Final.ipynb).
- [Current API/ABI 1.0.0](docs/API_ABI_1.0.0.md), [scientific foundations](docs/FUNDAMENTOS_CIENTIFICOS.md), [formal references](docs/REFERENCIAS.md), [BibTeX](docs/references.bib).
- [Traceability matrix](docs/TRAZABILIDAD_FINAL.csv), [reproducibility](docs/REPRODUCIBILIDAD.md), [limitations](docs/ALCANCE_Y_LIMITES.md), [publication guide](docs/PUBLICACION.md).
- [Evidence](evidence/STATUS.md), [changelog](CHANGELOG.md), [citation metadata](CITATION.cff).

![Native pendulum trajectories and work balance](docs/figures/pendulum.png)

The 1.0.0 contribution is the modular integration and reproducible implementation of established algorithms, not a claim to have invented RNEA, CRBA, ABA, or RK4. Cite the software and the relevant mathematical literature. Source distribution under MIT; the vendored vMAR core retains its own MIT notice. No software DOI or remote publication is asserted before the author's publication.
