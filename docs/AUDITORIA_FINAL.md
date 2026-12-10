# Auditoría de consolidación MP-F5-Final

## Identidad y decisiones

Base exacta: distribución `vMAR.DinDifMBody_0.7.0_MP-F5-F.zip`. Se verificó su manifiesto completo antes de preparar 1.0.0. La comparación byte a byte confirma 52 archivos preservados: todos los archivos de `src/`, `tests/`, `vendor/`, los oráculos y estudio temporal, las fuentes R y las pruebas de bindings. Los tres locks de fuentes/dependencias son idénticos. Véase `CORE_0.7.0.sha256` para reproducir la comparación de los 52 archivos preservados. Los encabezados mantienen sus contratos, salvo el identificador ABI actualizado en `physical.h`. El conjunto exportado de 16 símbolos se valida mediante `nm`; `vmar_step` permanece privado.

Se cambia versión a 1.0.0, ABI a 1000 y SOVERSION a 1; consumidores y wrappers se recompilan. No se modifican las ecuaciones o los métodos aprobados. La instalación conserva ambos avisos MIT. Se mantiene el directorio operativo `build-vmar` y sus tres etapas. Se agregan laboratorios, documentación, referencias y sincronización controlada de documentación R después de las pruebas. Se elimina de la distribución pública la documentación operativa obsoleta en ZIP históricos y las copias de registros antiguos, sin eliminar las evidencias locales del investigador. En actualizaciones, las rutas históricas conocidas se archivan localmente. No se alteran ramas ni repositorios remotos.

## Procedencia

Los commits declarados de las tres dependencias se mantienen; esta ejecución Linux utiliza snapshots locales con coincidencia de las huellas de compilación. No se afirma verificación remota de commits ni integridad de todos los documentos de dependencias. Véase la auditoría histórica `AUDITORIA.md`. El núcleo original de vMAR 0.1.16 conserva licencia y huellas de tres archivos de su snapshot.

## Verificación y aceptación

La ejecución definitiva Linux devuelve 74/74 Release, 74/74 ASan/UBSan, seis consumidores instalados PASS y 24/24 pytest. Once oráculos Python, seis laboratorios Python y cuaderno Jupyter ejecutados. No hay R/Rscript ni macOS disponibles en el entorno de preparación. Por ello los nuevos laboratorios R, la generación canónica de Rd y el recibo local de la versión 1.0.0 requieren ejecución del investigador; no se han generado recibos R ni consolidación final ficticios. La prueba negativa de consolidación rechaza la ausencia de R.json. El resumen local publicable solo se generará después de validar las tres etapas. Se conservan las limitaciones y requisitos históricos no recuperados del perfil F5-S; no se certifica una generalidad fuera de ese alcance.

## Actualización documental posterior a la aceptación

La sección anterior describe la campaña original Linux y su prueba negativa, no el estado actual de macOS. El repositorio público contiene [LOCAL_ACCEPTANCE.md](../evidence/LOCAL_ACCEPTANCE.md), generado el 10 de diciembre de 2026 a las 03:58:53 UTC tras la consolidación macOS 1.0.0: C23 Release y ASan/UBSan 74/74, Python 24/24, R CMD check OK, RDOC y seis laboratorios por lenguaje. Se acepta técnicamente el perfil F5-S en el alcance de esa evidencia. No se han inspeccionado de nuevo los binarios privados. Se comprobaron además los tres commits remotos fijados mediante GitHub, sin sustituir el lock de fuentes. En esta revisión no se encontró tag ni release de DinDifMBody; su creación corresponde al autor. Se conserva la auditoría original y no se reabre ningún hito.
