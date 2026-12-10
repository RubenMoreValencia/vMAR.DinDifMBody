# Estado verificable de la distribución 1.0.0

## 1. Aceptación técnica de 1.0.0 en macOS

El [resumen local de aceptación](LOCAL_ACCEPTANCE.md), generado el 10 de diciembre de 2026 a las 03:58:53 UTC en Darwin x86_64, documenta la consolidación de los recibos de la versión 1.0.0.

| Control | Resultado comunicado en el resumen generado |
|---|---|
| C23 Release / ASan-UBSan | 74/74 en cada configuración |
| Consumidores C instalados | 6 PASS |
| Símbolos públicos | 16 |
| Python | 24/24 pytest; 11 oráculos, 48 860 componentes |
| R | R CMD check: Status: OK; 6 oráculos, 28 260 componentes |
| Laboratorios R/Python | 6/6 en cada lenguaje |
| RDOC | NAMESPACE y siete Rd regenerados y sincronizados |
| Consolidación | Recibo final identificado por SHA-256 en LOCAL_ACCEPTANCE.md |

**Dictamen:** aceptación técnica local completada. El resumen contiene las huellas de cuatro bibliotecas instaladas y del recibo final; no es una firma digital ni permite comprobar por sí solo los binarios o registros privados. El código fuente está publicado en GitHub. La creación de tag y release es una operación separada a cargo del autor.

## 2. Ejecución Linux 1.0.0 (efectiva)

| Control | Resultado |
|---|---|
| C23 Release / ASan-UBSan | 74/74 en cada configuración |
| Consumidores C instalados | 6 PASS |
| Símbolos públicos | 16, ABI 1000 |
| Python | 24/24 pytest |
| Oráculos Python | 11; 48 860 componentes |
| Laboratorios Python | 6/6 |
| Cuaderno Jupyter | Ejecutadas 4 celdas de código |
| R en Linux | No ejecutado en esta campaña |
| Consolidación en Linux | No emitida: falta recibo R de Linux |

Consulte los [registros reales Linux](linux-1.0.0/), los [indicadores de laboratorios](linux-1.0.0/lab-metrics.csv), el [estudio de convergencia](linux-1.0.0/trajectory-study.csv) y la [auditoría](../docs/AUDITORIA_FINAL.md). Los recibos Linux corresponden a las bibliotecas instaladas durante las pruebas; estas no se distribuyen. Se conservan los logs seleccionados con sus bytes originales. Los tiempos y errores se interpretan según los escenarios de ensayo. Las figuras proceden de los CSV obtenidos mediante el motor nativo, no de una simulación ilustrativa independiente. El cuaderno se publica sin salidas incrustadas para evitar cachés y redundancia.

La falta de un recibo R en Linux no invalida la aceptación macOS descrita en la sección 1. Se conserva `final-negative.log` como evidencia histórica de que el consolidador rechazó correctamente un ciclo incompleto en Linux. Una nueva reproducción exige recibos de su propia plataforma.

## 3. Antecedente aprobado: macOS 0.7.0

El investigador aportó los resultados de CLion, RStudio y Python para 0.7.0: 74/74 Release, 74/74 ASan/UBSan, 24/24 pytest, seis oráculos R, once Python y mensaje de consolidación satisfactoria. Se comprobaron campo diferencial, 201×21 estados del péndulo, trabajo de intervención y gráficas R. La aprobación se fundamenta en los registros comunicados; no se dispone de sus binarios o recibos originales para cotejarlos byte a byte. Los registros con rutas privadas del equipo del investigador no se distribuyen.

| Oráculo 0.7.0 macOS | Casos | Componentes | Máximo error escalado |
|---|---:|---:|---:|
| Python físico | 300 | 10800 | 4.2565632498475227e-16 |
| Python inverso planar | 300 | 600 | 1.1421887724579998e-14 |
| Python inverso 3D | 120 | 5520 | 1.5875543217607008e-14 |
| Python masa planar | 300 | 7800 | 1.7998494030473194e-14 |
| Python masa 3D | 120 | 8160 | 2.0095036745715333e-14 |
| Python directa planar | 300 | 1200 | 2.4407586100567064e-14 |
| Python directa 3D | 120 | 960 | 9.3258734068513149e-15 |
| Python energía planar | 300 | 3900 | 7.127631818093505e-14 |
| Python energía 3D | 120 | 1560 | 1.1368683772161603e-13 |
| Python trayectoria planar | 30 | 3960 | 7.3285323273346533e-16 |
| Python trayectoria 3D | 20 | 4400 | 3.1016855750465311e-15 |
| R físico | 300 | 10800 | 4.8204007440224777e-16 |
| R inverso planar | 300 | 600 | 1.9984014443252818e-14 |
| R masa planar | 300 | 7800 | 1.9751022322185669e-14 |
| R directa planar | 300 | 1200 | 9.8915484300232384e-14 |
| R energía planar | 300 | 3900 | 1.1457501614131615e-13 |
| R trayectoria planar | 30 | 3960 | 1.8873791418627661e-15 |

Antecedentes macOS del investigador: 0.2.0 (13 pruebas C, 4 Python); 0.3.0 (25, 8); 0.4.0 (37, 12); 0.5.0 (50, 16); 0.6.0 (62, 20). Los respectivos controles R y consolidaciones se comunicaron como satisfactorios. Los números acumulados no constituyen muestras independientes. No se vuelven a abrir los hitos; la aceptación de 1.0.0 se documenta separadamente en la sección 1.

## 4. Política de evidencia

Ningún resultado pendiente se registra como PASS. Los hashes enlazan registros locales e identidad de las cuatro bibliotecas; no constituyen certificación firmada ni demuestran la identidad de binarios no suministrados. La publicación efectiva es decisión del autor. No se atribuye un DOI ni una release remota inexistente.
