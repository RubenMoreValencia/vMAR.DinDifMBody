# Estado de aceptación — vMAR.DinDifMBody 1.1.0 / DMB-H01

**Fecha de actualización:** 12 de diciembre de 2026  
**Estado:** candidata de publicación; no etiquetar como release todavía.

## Gates reportados

| Gate | Resultado comunicado | Evidencia resumida |
|---|---|---|
| C23 nativo en macOS | PASS | 77/77 Release; 77/77 ASan/UBSan; seis consumidores instalados; 18 símbolos públicos. |
| R en macOS | PASS | `R CMD check` Status: OK; pruebas `testthat`; oráculos R y seis laboratorios PASS; sincronización roxygen de NAMESPACE y ocho Rd PASS. |
| Python en macOS | Pendiente | Ejecutar la etapa `python` de la [secuencia de aceptación](ACEPTACION_DMB_H01.md). |
| Consolidación final | Pendiente | Ejecutar `final` solo cuando C23, R y Python estén en PASS y correspondan al mismo directorio de validación. |

Los resultados C23 y R anteriores provienen de la salida compartida por el investigador en la conversación. Esta carpeta no incorpora recibos locales de esa Mac ni los binarios instalados. La síntesis publicable `evidence/LOCAL_ACCEPTANCE.md` todavía corresponde a 1.0.0; la etapa `final` genera el resumen 1.1.0 después de verificar los recibos.

## Cierre requerido

1. Ejecutar Python y revisar el marcador `MP-F5-Final Python PASS`.
2. Ejecutar `final` y verificar `Publication summary generated`.
3. Confirmar `shasum -a 256 -c SHA256SUMS`.
4. Revisar en GitHub Desktop el diff del repositorio, confirmar la versión y crear el commit. Crear `v1.1.0` y la release únicamente después de la aceptación consolidada.

