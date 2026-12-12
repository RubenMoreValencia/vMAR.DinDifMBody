# Historial de versiones

## 1.1.0 — candidata MP-F5-G / DMB-H01
- API aditiva para proveer esfuerzos y cargas externas en cada etapa Euler/RK4 mediante (t, q, v) y contexto.
- Conserva ABI 1000 y las funciones/estructuras de 1.0.0; agrega dos símbolos C.
- Añade bindings Python y R, pruebas de realimentación sin estado interno, conteo de llamadas y rechazo atómico.
- DMB-H02–04 quedan condicionados; no se incorporan controladores PD/PID, LQR/MPC, optimización ni contacto.
- Estado de aceptación (2026-12-12): C23 y R PASS reportados por el investigador; Python y consolidación final pendientes. Continúa como candidata, sin tag ni release.


## 1.0.0 — MP-F5-Final (aceptación técnica completada)
- Núcleo científico A–F preservado byte a byte respecto a 0.7.0; sin nuevas capacidades dinámicas.
- Versión y ABI 1000; SOVERSION 1; consumidores y wrappers coherentes; 16 símbolos públicos.
- Seis consumidores C existentes y seis casos integrados R/Python, cuaderno Jupyter y visualizaciones reproducibles.
- Documentación científica y API consolidada, referencias con DOI, trazabilidad y guía de publicación.
- Sincronización controlada de documentación roxygen2 tras validación R, resumen local publicable tras consolidación; sin binarios, cachés o ZIP históricos en la distribución.
- Linux nativo y Python ejecutados; macOS 1.0.0 consolidado con C23, R y Python, RDOC y seis laboratorios por lenguaje. Véase [aceptación local](evidence/LOCAL_ACCEPTANCE.md).
- Revisión documental posterior: estado de aceptación, manifiesto vigente, soporte de compiladores, referencias exactas de dependencias y sentido de «diferencial». No modifica la API, ABI, código ni pruebas. La creación del tag y de la release corresponde al autor.

## 0.7.0 — MP-F5-F (antecedente aprobado)
- Campo diferencial, integración original vMAR Euler/RK4, entradas por intervalo, trabajos acumulados y diagnóstico atómico. ABI 700.
- 12 controles DIF C23, cuatro Python, oráculos RR/RP y prismáticos 3D exactos, estudio de convergencia.
- C23/Python PASS Linux; posterior aceptación macOS/R comunicada por el investigador.

## 0.6.0 — MP-F5-E (antecedente aprobado)
- Energía corporal/matricial, potencial, tasas, potencias y balance instantáneo. ABI 600.
- 12 pruebas ENE C23, cuatro Python, oráculos analíticos planares y cartesianos 3D; R preparado.
- Aceleración y esfuerzo prescritos independientemente; observación de estados singulares o no equilibrados.
- C23 y Python aprobados en Linux; posterior aceptación macOS/R comunicada por el investigador.

## 0.5.0 — MP-F5-D (antecedente aprobado)
- Dinámica directa CRBA + Cholesky y ABA, ABI 500; clasificación numérica de soluciones y residuo RNEA.
- 13 nuevas pruebas C23, 4 Python, oráculos independientes RR/RP y 3D, benchmark CRBA–ABA.
- Interoperabilidad R/Python y ejecutores estables. Sin regularización.
- C23 y Python validados en Linux; posterior aceptación macOS/R comunicada por el investigador.

## 0.4.0 — MP-F5-C (antecedente aprobado)
- CRBA y RNEA por columnas para matriz de masa; separación b, G, h y cargas generalizadas.
- ABI 400, dos símbolos nuevos; regresiones PHY/RNEA conservadas.
- 12 pruebas MASS, consumidores instalados, oráculos planares y cartesianos 3D, benchmark de ambos métodos.
- Integración de los ejecutores existentes y conservación automática de evidencias de versión anterior.
- C23 y Python validados en Linux; posterior aceptación macOS/R comunicada por el investigador.

## 0.3.0 — MP-F5-B (antecedente aprobado)
- Dinámica inversa recursiva con CinEstArt motion2 y GeoAlgSpa; esfuerzos generalizados, cargas de subárbol y reacción de raíz.
- ABI 300, dos nuevos símbolos y consumidores R/Python; transporte físico compartido sin cambiar su contrato.
- 12 pruebas RNEA más regresiones PHY, oráculos RR/RP y cartesiano 3D, benchmark separado.
- Ejecutores estables integrando HF3, preparación automática de dependencias y herramientas, recibos en build-vmar.
- Posterior aceptación macOS/R comunicada por el investigador. Ver evidence/STATUS.md.

## 0.2.0 — MP-F5-A
- Núcleo físico C23 sin cambios respecto al candidato validado.
- Integración operativa de HF3: escape Unicode, versión mínima macOS local, documentación regenerable.
- Preflight y reintentos Python, recibo final en nuevas ejecuciones, importación de evidencia macOS existente.
- El estado real de aceptación y los pendientes se documentan en evidence/STATUS.md.
