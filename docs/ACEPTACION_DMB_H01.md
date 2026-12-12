# Secuencia de aceptación — vMAR.DinDifMBody 1.1.0 / DMB-H01

La aceptación se ejecuta en la Mac del investigador porque requiere AppleClang, CMake, R y las bibliotecas nativas instaladas. Ejecuta una etapa a la vez y comprueba su marcador PASS antes de continuar. Usa los mismos valores de `VMAR_DEPS` y `VMAR_BUILD_DIR` en Terminal y RStudio.

Estado al 12 de diciembre de 2026: C23 y R fueron reportados como PASS por el investigador. Por tanto, la secuencia pendiente inicia en Python; no es necesario repetir native ni R si el árbol de fuentes no ha cambiado desde esos recibos. Después de Python se ejecuta `final`.

## Preparar rutas en Terminal

Adapta solo la ruta raíz si el proyecto está en otro directorio:

```bash
export VMAR_PROJECTS="$HOME/Desktop/vMAR_Proyecto"
export DMB_SOURCE="$VMAR_PROJECTS/vMAR.DinDifMBody"
export VMAR_DEPS="$VMAR_PROJECTS"
export VMAR_NUMALG_SOURCE="$VMAR_PROJECTS/vMAR.NumAlg_1.2.0_geo"
export VMAR_GEOALGSPA_SOURCE="$VMAR_PROJECTS/vMAR.GeoAlgSpa"
export VMAR_CINESTART_SOURCE="$VMAR_PROJECTS/vMAR.CinEstArt"
export VMAR_BUILD_DIR="$VMAR_PROJECTS/Validacion_DinDifMBody_DMB-H01_1.1.0"
export MACOSX_DEPLOYMENT_TARGET="15.7"
cd "$DMB_SOURCE"
```

Las tres variables `VMAR_*_SOURCE` apuntan a las carpetas de dependencia disponibles; así se admiten nombres locales versionados como `vMAR.NumAlg_1.2.0_geo`. Ajusta las rutas para que existan. El ejecutor usa los commits fijados en `docs/dependencies.lock` cuando la carpeta tiene `.git`; en snapshots sin Git comprueba los hashes de fuentes listados en el lock. No reemplaces una revisión que falle por el `HEAD` más reciente.

## Etapa 1 — dependencias y C23 (PASS reportado)

En Terminal ejecuta:

```bash
bash scripts/validar.sh native
```

Debe terminar con `MP-F5-Final native PASS`. También debe informar 77/77 pruebas Release, 77/77 ASan/UBSan, seis consumidores instalados y 18 símbolos públicos. La etapa instala las cuatro bibliotecas en `VMAR_BUILD_DIR/install` y registra sus hashes.

Si falla, detente y comparte el primer error junto con la línea final de `VMAR_BUILD_DIR/evidence/source-lock.log` o del log nombrado por el ejecutor. No inicies R ni Python sin el recibo nativo.

## Etapa 2 — R (PASS reportado)

Abre una sesión nueva de RStudio. Ejecuta primero:

```r
proyectos <- file.path(Sys.getenv("HOME"), "Desktop", "vMAR_Proyecto")
setwd(file.path(proyectos, "vMAR.DinDifMBody"))
Sys.setenv(
  VMAR_DEPS = proyectos,
  VMAR_BUILD_DIR = file.path(proyectos, "Validacion_DinDifMBody_DMB-H01_1.1.0"),
  MACOSX_DEPLOYMENT_TARGET = "15.7"
)
source("reference/run_in_RStudio.R", encoding = "UTF-8")
```

Debe terminar con `MP-F5-Final R PASS`; `R CMD check` debe mostrar `Status: OK`, los seis laboratorios deben pasar y la sincronización debe decir `RDOC publication sync PASS: NAMESPACE, 8 Rd, generator metadata; manifest refreshed`. Si aparece un error, detente y comparte el mensaje y el log que indica. No ejecutes la etapa final.

## Etapa 3 — Python (pendiente)

Después de confirmar R PASS, vuelve a Terminal. Si abriste una ventana nueva, vuelve a exportar las variables de preparación anteriores y sitúate en `$DMB_SOURCE`. Ejecuta:

```bash
bash scripts/validar.sh python
```

Debe terminar con `MP-F5-Final Python PASS`, mostrar 26 pruebas Python aprobadas, incluidos el rechazo del proveedor y una salida no finita, los oráculos de trayectoria y los seis laboratorios `LAB-01` a `LAB-06`.

## Etapa 4 — consolidación

Solo después de los tres marcadores PASS, en Terminal y con `VMAR_BUILD_DIR` todavía definido, ejecuta:

```bash
bash scripts/validar.sh final
```

Debe confirmar los recibos native, Python y R de la misma instalación, crear `evidence/LOCAL_ACCEPTANCE.md` y terminar con `Publication summary generated`. Comprueba el manifiesto:

```bash
shasum -a 256 -c SHA256SUMS
```

El candidato se considera aceptado al obtener estos resultados en conjunto. Al finalizar, revisa el diff del repositorio en GitHub Desktop, confirma que el resumen y el manifiesto acompañen el código y que no se hayan añadido builds, cachés ni rutas locales. El commit, tag y publicación de GitHub los realiza el autor después de esa revisión.
