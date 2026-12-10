# Reproducibilidad y evidencia científica

## Diseño de validación

- Construcción nativa C23 Release y ASan/UBSan del motor y pruebas; las tres dependencias se compilan en Release. Se contrastan consumidores C enlazados desde la instalación. Se verifican símbolos exportados, fuentes fijadas e identidad SHA-256 de cuatro bibliotecas.
- Oráculos analíticos planares, cartesianos 3D y soluciones prismáticas exactas; las formulaciones de referencia no usan el operador bajo prueba para obtener sus valores esperados. R y Python son entornos de contraste. Los experimentos RNEA→directa, RNEA→CRBA y recuperación de aceleraciones por construcción son controles de consistencia, no oráculos independientes del motor completo.
- Tolerancias relativas/escaladas por `max(1,abs(referencia))`: representación física 2e-12; RNEA y MASS 2e-11; FWD, ENE y DIF 2e-10 en oráculos controlados. El benchmark de capacidad FWD utiliza tolerancia 2e-8 para recuperación de aceleración y 2e-10 para residuo RNEA. Véanse especificaciones por hito para sus criterios exactos.
- El estudio temporal compara Euler/RK4 con referencia independiente RK4 de paso 1e-4, y comprueba convergencia al reducir el paso. No se confunde la concordancia bajo una discretización común con el error de discretización del continuo. El máximo numérico del error de q y v utiliza sus escalas SI de referencia, no una norma dimensional homogénea.

## Evidencia disponible

Los archivos `evidence/linux-1.0.0/` recogen resultados reales de la ejecución Linux de 1.0.0. El informe [STATUS](../evidence/STATUS.md) distingue esa evidencia de la aceptación local de 1.0.0 en macOS, registrada en [LOCAL_ACCEPTANCE.md](../evidence/LOCAL_ACCEPTANCE.md), y de los antecedentes de 0.7.0. Se incluyen los recibos nativo/Python con huellas de los registros originales, pero no los binarios que permitirían repetir la verificación de identidad local. Los registros que contienen rutas privadas del Mac del investigador no se publican. El script final genera una ficha pública local solo si se consolidan los recibos de la versión activa. Los hashes no son atestación firmada.

## Cuantificación

74 pruebas nativas (13 PHY, 12 RNEA, 12 MASS, 13 FWD, 12 ENE, 12 DIF); 24 pytest; once oráculos Python (48 860 componentes por ciclo) y seis R (28 260 por ciclo, ejecutados en la aceptación macOS de 1.0.0). Seis laboratorios integrados adicionales en cada lenguaje, no sumados al número de pruebas unitarias ni al número de componentes de oráculo. Los casos repetidos entre lenguajes, algoritmos y plataformas no son muestras estadísticas independientes. Los resultados de versiones previas se conservan como antecedente, no como recibo de 1.0.0.

## Entornos y referencias de versión

La matriz de aceptación documentada comprende Linux con Clang y macOS con AppleClang; GCC no se ha certificado. Para cada reproducción, use los commits exactos de `dependencies.lock`, verifique los locks especializados de fuentes y el manifiesto general `SHA256SUMS`. Las etiquetas de las dependencias facilitan la referencia editorial, pero no reemplazan los commits fijados. Véase [política de versionado e integridad](PUBLICACION.md).

## Organización

`tests/` y `bindings/*/tests/`: pruebas; `reference/`: oráculos independientes y ejecutores; `benchmarks/`: tiempos nativos; `examples/`: consumidores y laboratorios; `docs/TRAZABILIDAD_FINAL.csv`: cobertura funcional. `build-vmar/`: resultados y registros de reproducción, excluidos de Git. La documentación R final se genera desde comentarios roxygen2 en `bindings/R/R/`, se comprueba con R CMD check y se sincroniza únicamente después de la validación. El cuaderno Jupyter y los gráficos no sustituyen ningún gate.
