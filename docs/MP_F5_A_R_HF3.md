# MP-F5-A — R-HF3 (candidato)

El registro macOS R-HF2 del 9 de diciembre de 2026 confirma que se resolvió el aviso de enlace 15.0/15.7 y se regeneraron NAMESPACE y Rd. R CMD check conserva dos WARNINGs: caracteres no ASCII en R/physical.R y opción no portable en PKG_CFLAGS.

## Correcciones

- El único carácter no ASCII ejecutable de physical.R está en la cadena `inválidos`. En una copia de trabajo verificada contra el SHA-256 original se sustituye por `inv\u00e1lidos`. El mensaje evaluado conserva la tilde; se preservan todos los comentarios roxygen2 en español.
- Se conserva `src/Makevars` original. Se detecta el mínimo de despliegue de los cuatro dylib mediante otool y se genera `build-mpf5a/R-HF3-Makevars.user`, activado temporalmente por `R_MAKEVARS_USER`. Los flags locales se añaden a CFLAGS y LDFLAGS, fuera del paquete, con `MACOSX_DEPLOYMENT_TARGET` consistente. No se modifica `~/.R/Makevars`; durante la ejecución se utiliza exclusivamente el archivo de usuario aislado de HF3. Las variables de entorno se restauran al salir.
- No se cambian fuentes originales ni binarios nativos. Se conservan los intentos previos, se verifican las huellas nativas antes y después, se regeneran Rd y NAMESPACE, se exige Status: OK, se auditan los comandos de compilación y enlace, se instala el paquete y se prueba el mensaje Unicode antes del oráculo de 300 casos. Se genera R.json únicamente tras superar los controles.

## Ejecución

Descomprimir en la raíz de vMAR.DinDifMBody (requiere HF1 para verificar el recibo nativo). Verificar `shasum -a 256 -c SHA256SUMS_R_HF3`. No repetir deps ni native. Reiniciar RStudio y ejecutar:

```r
setwd('~/Desktop/vMAR_Proyecto/vMAR.DinDifMBody')
Sys.setenv(PYTHON='/Library/Frameworks/Python.framework/Versions/3.13/bin/python3')
source('reference/run_in_RStudio_MP_F5_A_HF3.R', encoding='UTF-8')
```

Si falla, revisar `build-mpf5a/evidence` y `build-mpf5a/vMAR.DinDifMBody.Rcheck/00check.log`. El estado final exige R CMD check OK, mensaje Unicode, oráculo, y recibo R.json. No se omite ningún control de aceptación. La distribución final deberá integrar el cambio de la cadena en la fuente canónica y el procedimiento de compilación aprobado; HF3 no modifica la distribución original.

## Validación en este entorno

Parche Python aplicado a una copia de los dos archivos originales: una cadena modificada, código ejecutable ASCII, Makevars original intacto. Sintaxis shell y Python comprobada. Se ensayó el analizador de objetivos con salidas otool simuladas y la expansión de variables con GNU make; no constituyen ejecución en macOS. No se dispone de R ni de macOS para validar el nuevo ejecutor. Pendiente el gate local del investigador.
