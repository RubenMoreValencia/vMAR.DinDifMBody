# Preparar y publicar con GitHub Desktop

La distribución contiene una sola carpeta `vMAR.DinDifMBody`. No contiene `.git`, no crea un remoto ni ejecuta commit, push o publicación. El autor controla esas acciones. La versión 1.0.0 es la distribución final del perfil F5-S, condicionada a los recibos locales de esta versión.

## 1. Validación local

Si ya existe la carpeta del proyecto y su repositorio, no borres `.git` ni `build-vmar`. Descomprime el ZIP sobre la misma carpeta como en hitos anteriores, después de comprobar que no vas a sobrescribir cambios propios sin respaldo. La distribución limpia omite `historical/`, los antiguos `evidence/mp-f5-*-linux/`, `evidence/linux/`, `evidence/reproduction-linux/` y `examples/MP_F5_A.ipynb`; una extracción sobre versiones anteriores NO elimina automáticamente esos archivos. El manifiesto de publicación enumera exactamente los archivos que se distribuyen (además de `SHA256SUMS`). La etapa `native` traslada únicamente esas rutas históricas conocidas a `build-vmar/attempts/publication-legacy-*`, sin borrar su contenido. Si ya estaban rastreadas, sus eliminaciones del árbol público aparecerán en GitHub Desktop para que el autor las revise. No se ejecuta una eliminación masiva ni se toca `.git`. Otros archivos propios no previstos en el manifiesto deben revisarse antes de seleccionar los cambios.

Desde la misma raíz: `shasum -a 256 -c SHA256SUMS`, `bash scripts/validar.sh native`, RStudio `source("reference/run_in_RStudio.R", encoding="UTF-8")`, Terminal `bash scripts/validar.sh python`, `bash scripts/validar.sh final`. La etapa R sincroniza exclusivamente NAMESPACE, siete Rd y metadata del generador después de comprobar instalación, R CMD check y laboratorios. `SHA256SUMS` se actualiza solo para esos archivos. La etapa final escribe el resumen `evidence/LOCAL_ACCEPTANCE.md` y su hash a partir de los recibos válidos. Comprueba que `final.log` y la ficha de publicación corresponden a 1.0.0.

## 2. Revisión de contenido

- Incluir código C23, encabezados, CMake, bindings, pruebas, benchmarks, ejemplos, oráculos, locks, especificaciones, bibliografía, licencia, CITATION, README ES/EN, manifiesto y evidencias públicas.
- Excluir compilaciones, bibliotecas generadas, entornos virtuales, cachés, archivos IDE, historiales de la terminal, `.Rhistory`, paquetes compilados y registros que expongan rutas personales. `.gitignore` ayuda con archivos no rastreados; no deja de rastrear archivos ya incorporados a Git.
- Confirmar `RDOC publication sync PASS`, `R CMD check: Status: OK`, y `MP-F5-Final ... PASS` de las tres etapas. Verificar de nuevo `shasum -a 256 -c SHA256SUMS`. Si un control falla, no publicar una aceptación inexistente.

## 3. GitHub Desktop (acción exclusiva del autor)

Si el proyecto ya tiene Git local, usar **File → Add Local Repository**, seleccionar la carpeta existente y conservar su historial. Si no tiene Git, crear un repositorio local con nombre `vMAR.DinDifMBody` sobre la carpeta existente (sin crear un segundo directorio anidado); puede utilizar `git init` desde su raíz si GitHub Desktop no ofrece esa opción. No inicializar otra vez un repositorio existente.

En Changes, revisar las incorporaciones y las eliminaciones intencionadas. Verificar que no aparece `build-vmar`, otros builds, ni ZIP históricos. Mensaje sugerido: `Release v1.0.0 — consolidated multibody dynamics and differential simulation (MP-F5-Final)`. Hacer commit en la rama elegida por el autor. Usar Publish repository o Push origin solo cuando se haya revisado el propietario, nombre, visibilidad y remoto. Después del push, si se desea, crear manualmente un tag `v1.0.0` y una release con las notas de `CHANGELOG.md`. No declarar DOI de software si no se ha registrado.

## 4. Reproducción después de publicar

Un lector nuevo clona el proyecto y las tres dependencias declaradas. Los ejecutores validan las fuentes de compilación fijadas. Las evidencias históricas y Linux no sustituyen su ejecución. Las versiones, el contrato ABI, las referencias y el manifiesto acompañan el software fuente. El archivo `evidence/LOCAL_ACCEPTANCE.md` es una síntesis verificable frente a los registros locales; no es una firma digital ni un servicio de certificación.
