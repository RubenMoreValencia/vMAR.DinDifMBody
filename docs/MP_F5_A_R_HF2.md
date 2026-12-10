# MP-F5-A R-HF2 — ajuste de interoperabilidad macOS

Requiere complemento R-HF1 ya aplicado y recibo nativo válido. El aviso observado en R-HF1 fue macOS 15.0 frente a dylib 15.7. Se recupera la estrategia del configure de CinEstArt: otool inspecciona las cuatro bibliotecas y selecciona su mínimo máximo, aplicándolo al Makevars de la copia R-src en compilación y enlace. No se cambian fuentes originales ni binarios. El segundo WARNING no está identificado por los logs aportados; este parche no garantiza su eliminación. Se conserva Status: OK como requisito y se imprime el check completo si persisten advertencias. Se conservan intentos previos.

Desde RStudio (sesión reiniciada y directorio raíz):

```r
Sys.setenv(PYTHON = "/Library/Frameworks/Python.framework/Versions/3.13/bin/python3")
source("reference/run_in_RStudio_MP_F5_A_HF2.R", encoding="UTF-8")
```

Validación del parche: revisión estática y sintaxis shell. No ejecutado en R/macOS en este entorno.
