# Complemento operativo MP-F5-A — CLion / RStudio

No sustituye archivos del candidato 0.2.0 ni altera su API, ABI, código matemático o manifiesto original. Descomprimir en la raíz de vMAR.DinDifMBody. Verificar `shasum -a 256 -c SHA256SUMS` y `shasum -a 256 -c SHA256SUMS_CLION`.

## CLion / Terminal
Con los cuatro proyectos hermanos, desde la raíz de DinDifMBody:

```bash
export MACOSX_DEPLOYMENT_TARGET=15.7 # solamente macOS
bash scripts/validar_mpf5a.sh deps
bash scripts/validar_mpf5a.sh native
```

Se crea `build-mpf5a/` con `sources`, `NumAlg`, `GeoAlgSpa`, `CinEstArt`, `release`, `sanitize`, `install`, `consumer`, `evidence`. `install` equivale al antiguo `prefix`; se conserva este nombre por el contrato de recibos original. No requiere configurar Settings de CLion para operar desde su Terminal. No se entregan binarios macOS generados en Linux. Para un nuevo intento usar `export VMAR_F5A_WORK="$PWD/build-mpf5a-02"` antes de `deps` y mantener esa ruta en todos los pasos (también RStudio). No borrar evidencias anteriores.

El modo deps exporta las revisiones Git fijadas a un espacio de compilación independiente si están disponibles localmente; si no hay .git, copia la fuente y verifica los hashes fijados. Si falta un commit o un hash no coincide, se detiene. No cambia HEAD ni archivos de repositorios originales. En el ZIP local de GeoAlgSpa, HEAD 7a99c0f1fbaf04f1bc6806d7574ed97e63cba8ef difiere de 1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804 solamente en CHANGELOG.md, CITATION.cff, README.en.md, README.md y SHA256SUMS. El export usa el commit fijado. No se ha contrastado remotamente.

## RStudio
Reiniciar R, fijar el directorio raíz, instalar roxygen2 y testthat si faltan. Ejecutar:

```r
source("reference/run_in_RStudio_MP_F5_A.R", encoding="UTF-8")
source("examples/example_MP_F5_A.R", encoding="UTF-8")
```

El ejecutor consume la biblioteca instalada; solo compila el puente R y regenera documentación en staging. Si se eligió otra ruta de trabajo, fijar `Sys.setenv(VMAR_F5A_WORK=...)` antes de source. El gate R no se ejecutó aquí porque R no está instalado.

## Python y consolidación
Desde la terminal, con Python >=3.10, setuptools>=77, wheel y pytest disponibles:

```bash
bash scripts/validar_mpf5a.sh python
bash scripts/validar_mpf5a.sh final
```

El último comando exige los tres recibos y los hashes binarios originales. No se declara cierre hasta comprobar R y macOS.

## Evidencia de este complemento
Linux x86_64, clang 17, CMake 3.31.6: deps, native y python ejecutados; 13/13 Release, 13/13 ASan/UBSan, consumidor PHY-14, 4 pytest y 10 800 entradas del oráculo. R y final no ejecutados. Los logs adjuntos son de esta ejecución Linux, no del Mac del investigador.
