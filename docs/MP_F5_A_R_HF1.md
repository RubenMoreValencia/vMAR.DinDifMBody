# MP-F5-A — R HF1 (recovery candidate)

Additive runner; no changes to original sources or the native build. Run from the project root in a fresh RStudio session:

```r
setwd('~/Desktop/vMAR_Proyecto/vMAR.DinDifMBody')
source('reference/run_in_RStudio_MP_F5_A_HF1.R', encoding='UTF-8')
```

Uses absolute R executables, resolves Python for receipt verification, preserves failed R attempts in `build-mpf5a/evidence/R-attempt-*`, regenerates Rd and NAMESPACE in a staged source (bootstrap sentinel), builds/checks/installs the same archive, runs independent oracle and records R receipt only after success. The original `SHA256SUMS` and `SHA256SUMS_CLION` are untouched. No removal of native or Python evidence. If a step fails, inspect its named log and send it; R CMD check must be Status: OK. Python verifier syntax checked in Linux; R/macOS execution pending (no R installed in generation environment). No guarantee that the unspecified original error is resolved.
