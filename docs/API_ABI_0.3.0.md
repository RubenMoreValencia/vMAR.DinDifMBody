> Documento histórico. Para la versión activa, consulte [API/ABI 1.0.0](API_ABI_1.0.0.md). Las firmas se mantienen; los identificadores ABI anteriores no son vigentes.

# API y ABI 0.3.0

`vmar_dmb_abi()` devuelve 300 (antes 200). Las firmas de construcción, consulta y reencuadre de 0.2.0 se mantienen; el transporte plano comparte ahora un decodificador interno. Los consumidores R/Python 0.3.0 exigen 300. No mezclar wrappers 0.2.0 con biblioteca 0.3.0. Los encabezados instalados `physical.h` e `inverse.h` son el contrato autoritativo.

## C23
`vmar_dmb_inverse(model,q,qc,v,vc,a,ac,gravity,gc,external,ec,out,detail)`:
- `model`: modelo ya validado por `vmar_dmb_build`, de solo lectura.
- `q,v,a`: longitudes exactas nq/nv, `NULL` válido si longitud 0. `gravity`: 3 componentes, mundo. `external`: `NULL,0` si no se aplican cargas, o 6*n valores locales en orden de entrada (momento xyz, fuerza xyz).
- `out`: estructura `vmar_dmb_inverse_result` con `n`, `nv`, `tau[255]`, `wrench[1536]`; solo prefijos `nv` y `6*n` válidos. Reacción raíz: `wrench + 6*model->dim.root`. La fuerza incluye la carga de todos los descendientes y es requerida sobre el subárbol.
- `detail`: obligatorio, `body,entry,cin,geo,numalg`, índices SIZE_MAX si no aplican. Salida intacta ante fallo. Buffers alineados, accesibles, no solapados. No se acepta un modelo fabricado o alterado después de su validación.

`vmar_dmb_inverse_flat`: transporte del modelo idéntico a `build_flat`; argumentos de estado y cargas con longitudes explícitas en elementos; salida tau con capacidad >= nq, wrench >=6*n, diag de 5 enteros. Body/entry -1 cuando no aplican. Los resultados solo se escriben tras éxito. Códigos 0 OK, 1 argumento, 2 capacidad, 3 CinEstArt, 4 asociación, 5 física, 6 GeoAlgSpa, 7 referencia, 8 NumAlg, 9 no finito. El diagnóstico identifica etapa y causa subyacente; no sustituye un análisis físico del caso.

## R
`construir_modelo_fisico()` conserva el contrato anterior. `dinamica_inversa(marcos,padres,tipos,ejes,home,propiedades,q,v,a,gravedad=c(0,0,0),externas=NULL)` devuelve `list(tau,fuerzas,reaccion_raiz)`. `fuerzas` es matriz n×6 local, `tau` vector. El transporte de marcos y padres mantiene índices base cero. La documentación se genera con roxygen2 a partir de ambas funciones; los Rd incluidos son candidatos hasta que se regenere y pruebe R.

## Python
`Engine.build(...)` conserva el resultado de 0.2.0. `Engine.inverse(frames,parents,kinds,axes,home,properties,q,v,a,gravity=(0.,0.,0.),external=None)` devuelve `dict(tau,wrenches,root_reaction)`. Longitudes y formas se validan antes de llamar a C. No se calcula dinámica en el wrapper. `PhysicalError.status` y `.detail` permiten detectar fallos. Se usa `VMAR_DMB_LIBRARY` o ruta explícita.

## Evidencias y uso
`examples/consumer_inverse.c`, `examples/example_MP_F5_B.R` y `examples/inverse.py` usan las API reales. `scripts/validar.sh` valida desde el único proyecto activo; `reference/run_in_RStudio.R` aplica HF3 integrado, sin modificar la configuración personal de R. Los binarios A permanecen en su build histórico local. No se requiere importador, carpetas de proyecto paralelas ni parches HF sucesivos.

Los scripts archivados en historical/MP-F5-A son documentación histórica: no se ejecutan desde esa ubicación.
