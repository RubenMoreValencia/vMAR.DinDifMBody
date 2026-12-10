> Documento histórico. Para la versión activa, consulte [API/ABI 1.0.0](API_ABI_1.0.0.md). Las firmas se mantienen; los identificadores ABI anteriores no son vigentes.

# API y ABI 0.4.0
ABI 400 (antes 300); no mezclar consumidores de versiones distintas. Las firmas de `physical.h` e `inverse.h` se mantienen. Se añaden `operators.h` y dos símbolos: `vmar_dmb_operators`, `vmar_dmb_operators_flat`. Los códigos de estado 0–9 y el detalle de cinco campos se mantienen (véase API 0.3.0); 2 incluye insuficiencia de almacenamiento temporal. Modelo previamente validado, de solo lectura; buffers no solapados, alineados, accesibles, detalle obligatorio.

## C23
`vmar_dmb_operators(model,q,qc,v,vc,gravity,gc,external,ec,method,out,detail)`. q y v longitudes nv exactas; gravedad 3; cargas 6*n o NULL/0; si nv=0 pueden usarse punteros nulos con longitud cero. Método `VMAR_DMB_CRBA=0` o `VMAR_DMB_RNEA_COLUMNS=1`. Salida `vmar_dmb_operators_result` con `nv`, `mass` (prefijo nv*nv empaquetado por filas con stride nv, no 255), `b`, `G`, `h`, `external` (prefijos nv). Salida vacía para nv=0. La estructura completa tiene capacidad de 255×255 y cuatro vectores de 255; no se usa para almacenar una inversa. No se modifica la salida ante fallo; `detail` contiene diagnóstico. No se infiere invertibilidad ni se altera la inercia.

Transporte `vmar_dmb_operators_flat`: mismo formato de modelo anterior; q,v,g,ext con longitudes en elementos, `method` entero, `out` con capacidad >= nv*nv+4*nv, `diag` cinco enteros. Empaquetado `[M por filas, b, G, h, tau_ext]`. Sin escritura parcial ante fallo. R/Python validan forma y ABI antes de consumir el motor. `tau_ext` positivo es carga aplicada; reconstrucción `M*a+h-tau_ext`.

## R
`operadores_dinamicos(marcos,padres,tipos,ejes,home,propiedades,q,v,gravedad=c(0,0,0),externas=NULL,metodo=c("crba","rnea"))` devuelve `list(M,b,G,h,externas_generalizadas)`. M es matriz nv×nv (0×0 cuando nv=0); demás son vectores. No se reconstruye la física ni el algoritmo en R. `construir_modelo_fisico` y `dinamica_inversa` conservan firmas anteriores. Ejemplo `examples/example_MP_F5_C.R`.

## Python
`Engine.operators(frames,parents,kinds,axes,home,properties,q,v,gravity=(0.,0.,0.),external=None,method="crba")` devuelve dict con M (lista de filas), b, G, h, external. `method="rnea"` selecciona referencia por columnas. Vectores/filas en orden de entrada. Para nv=0 M y vectores son listas vacías. `Engine.build` e `Engine.inverse` se mantienen. Ejemplo `examples/operators.py`.

## Diagnóstico y evidencia
Se verifica el contrato nativo y el estado por llamada; las estructuras no son serializaciones ABI universales. Las pruebas de simetría y singularidad están en `tests/test_operators.c`; la comparación independiente usa `reference/oracle_operators_python.py`, `oracle_operators_3d.py` y `oracle_operators_R.R`. No existe API de rango ni de solución en 0.4.0. El resultado `mass` contiene la matriz sin regularizar.
