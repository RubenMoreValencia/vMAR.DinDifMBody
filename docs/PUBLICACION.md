# Preparar y publicar con GitHub Desktop

La distribución contiene una sola carpeta `vMAR.DinDifMBody`. No contiene `.git`, no crea un remoto ni ejecuta commit, push o publicación. El autor controla esas acciones. La versión 1.0.0 es la distribución final del perfil F5-S. Su aceptación local macOS está documentada en [LOCAL_ACCEPTANCE.md](../evidence/LOCAL_ACCEPTANCE.md). El procedimiento siguiente permite reproducirla y preparar una release; no implica que la aceptación deba repetirse por una modificación exclusivamente editorial.

## 1. Validación local

Si ya existe la carpeta del proyecto y su repositorio, no borres `.git` ni `build-vmar`. Descomprime el ZIP sobre la misma carpeta como en hitos anteriores, después de comprobar que no vas a sobrescribir cambios propios sin respaldo. La distribución limpia omite `historical/`, los antiguos `evidence/mp-f5-*-linux/`, `evidence/linux/`, `evidence/reproduction-linux/` y `examples/MP_F5_A.ipynb`; una extracción sobre versiones anteriores NO elimina automáticamente esos archivos. El manifiesto de publicación enumera el conjunto de archivos de la distribución que se verifica (no incluye su propio hash). Una superposición sobre un repositorio anterior puede dejar otros archivos históricos fuera de ese conjunto. La etapa `native` traslada únicamente esas rutas históricas conocidas a `build-vmar/attempts/publication-legacy-*`, sin borrar su contenido. Si ya estaban rastreadas, sus eliminaciones del árbol público aparecerán en GitHub Desktop para que el autor las revise. No se ejecuta una eliminación masiva ni se toca `.git`. Otros archivos propios no previstos en el manifiesto deben revisarse antes de seleccionar los cambios.

Desde la misma raíz: `shasum -a 256 -c SHA256SUMS`, `bash scripts/validar.sh native`, RStudio `source("reference/run_in_RStudio.R", encoding="UTF-8")`, Terminal `bash scripts/validar.sh python`, `bash scripts/validar.sh final`. La etapa R sincroniza exclusivamente NAMESPACE, siete Rd y metadata del generador después de comprobar instalación, R CMD check y laboratorios. Durante la sincronización R, `SHA256SUMS` se actualiza solo para esos archivos. La etapa final escribe el resumen `evidence/LOCAL_ACCEPTANCE.md` y su hash a partir de los recibos válidos. Comprueba que `final.log` y la ficha de publicación corresponden a 1.0.0.

## 2. Revisión de contenido

- Incluir código C23, encabezados, CMake, bindings, pruebas, benchmarks, ejemplos, oráculos, locks, especificaciones, bibliografía, licencia, CITATION, README ES/EN, manifiesto y evidencias públicas.
- Excluir compilaciones, bibliotecas generadas, entornos virtuales, cachés, archivos IDE, historiales de la terminal, `.Rhistory`, paquetes compilados y registros que expongan rutas personales. `.gitignore` ayuda con archivos no rastreados; no deja de rastrear archivos ya incorporados a Git.
- Confirmar `RDOC publication sync PASS`, `R CMD check: Status: OK`, y `MP-F5-Final ... PASS` de las tres etapas. Verificar de nuevo `shasum -a 256 -c SHA256SUMS`. Si un control falla, no publicar una aceptación inexistente.

## 3. Integridad y archivos históricos

| Archivo | Función |
|---|---|
| `SHA256SUMS` | Manifiesto general vigente de 1.0.0. Es el que comprueba el ejecutor `final`. |
| `SHA256SUMS_CLION` | Manifiesto histórico de continuidad MP-F5-A/CLion. |
| `SHA256SUMS_R_HF1`, `SHA256SUMS_R_HF2`, `SHA256SUMS_R_HF3` | Manifiestos históricos de correcciones R de MP-F5-A. No son gates de 1.0.0. |
| `docs/dependencies-build.sha256`, `docs/vmar-core.sha256` | Locks especializados de las fuentes de compilación de dependencias y del integrador. No sustituyen el manifiesto general. |

Se conservan los auxiliares existentes en su ubicación original para esta revisión exclusivamente documental. No deben ejecutarse como validación de 1.0.0. Una eventual organización en `evidence/historical/` debe revisar sus referencias y conservar sus bytes, sin reescribir evidencias ni modificar los gates vigentes. La existencia de archivos extra no equivale a una falla del manifiesto: este verifica los archivos enumerados, no la ausencia de otros.

Para cambios editoriales, compruebe primero la integridad existente y actualice exclusivamente los hashes de los documentos modificados; no regenere indiscriminadamente las huellas del código, los locks ni los recibos. La nueva documentación no requiere reconstruir el motor si no se modifican sus entradas de compilación o validación. 

## 4. Dependencias y versionado

Revisión documental del repositorio `main` en el commit [`70d05a084d7f7de103e1fef4f51c47dd9c7b968c`](https://github.com/RubenMoreValencia/vMAR.DinDifMBody/commit/70d05a084d7f7de103e1fef4f51c47dd9c7b968c). En esa revisión los tres repositorios eran públicos y sus commits fijados resolvían mediante GitHub; no se encontraron tags publicados en los cuatro repositorios consultados. Los tags siguientes son propuestas, no referencias creadas:

| Dependencia | Versión | Commit fijado (enlace verificable) | Tag propuesto |
|---|---|---|---|
| vMAR.NumAlg | 1.2.0 | [`695af3e311f42e9b931d9541d01bc447bd61f5cf`](https://github.com/RubenMoreValencia/vMAR.NumAlg/commit/695af3e311f42e9b931d9541d01bc447bd61f5cf) | `v1.2.0` |
| vMAR.GeoAlgSpa | 1.0.0 | [`1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804`](https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa/commit/1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804) | `v1.0.0` |
| vMAR.CinEstArt | 1.1.0 | [`4c07f0b546d0c7c5be4f8a5dae610f18017a2290`](https://github.com/RubenMoreValencia/vMAR.CinEstArt/commit/4c07f0b546d0c7c5be4f8a5dae610f18017a2290) | `v1.1.0` |

El archivo [dependencies.lock](dependencies.lock) permanece como fuente normativa de los commits. La consulta remota de estos objetos no reemplaza la comprobación local de los hashes de las fuentes de compilación ni acredita cada archivo de los repositorios. Las futuras etiquetas de las dependencias deberían apuntar exactamente a los commits de la tabla, no a sus ramas `main` actuales. Si existe una etiqueta con ese nombre en otro commit, no moverla de manera silenciosa: publicar una etiqueta inequívoca asociada al pin y documentarla. No se requiere cambiar el lock para añadir tags que resuelvan a los mismos commits. Conservar los repositorios y revisiones públicos favorece la reproducibilidad a largo plazo.

En Linux se ha validado Clang y en macOS AppleClang. GCC no ha pasado el protocolo de aceptación de 1.0.0; cualquier incorporación formal a la matriz de soporte requiere una campaña de compilación, pruebas nativas, bindings y oráculos. No se afirma incompatibilidad técnica.

## 5. GitHub Desktop (acción exclusiva del autor)

Si el proyecto ya tiene Git local, usar **File → Add Local Repository**, seleccionar la carpeta existente y conservar su historial. Si no tiene Git, crear un repositorio local con nombre `vMAR.DinDifMBody` sobre la carpeta existente (sin crear un segundo directorio anidado); puede utilizar `git init` desde su raíz si GitHub Desktop no ofrece esa opción. No inicializar otra vez un repositorio existente.

En Changes, revisar las incorporaciones y las eliminaciones intencionadas. Verificar que no aparece `build-vmar`, otros builds, ni ZIP históricos. Mensaje sugerido: `Release v1.0.0 — consolidated multibody dynamics and differential simulation (MP-F5-Final)`. Hacer commit en la rama elegida por el autor. Usar Publish repository o Push origin solo cuando se haya revisado el propietario, nombre, visibilidad y remoto. Después del push, comprobar que README ES/EN y `evidence/STATUS.md` reflejen la aceptación cerrada, que el manifiesto vigente sea correcto y que el commit a etiquetar corresponda a la distribución revisada. Publicar las etiquetas de dependencias en sus commits fijados y, a continuación, crear el tag `v1.0.0` de DinDifMBody sobre el commit de publicación definitivo. Crear una release con las notas de `CHANGELOG.md`. El tag es una referencia al commit; la release es un registro editorial de publicación. Ambos son acciones del autor. No declarar DOI de software si no se ha registrado.

## 6. Reproducción después de publicar

Un lector nuevo clona el proyecto y las tres dependencias declaradas. Los ejecutores validan las fuentes de compilación fijadas. Las evidencias históricas y Linux no sustituyen su ejecución. Las versiones, el contrato ABI, las referencias y el manifiesto acompañan el software fuente. El archivo `evidence/LOCAL_ACCEPTANCE.md` es una síntesis verificable frente a los registros locales; no es una firma digital ni un servicio de certificación.
