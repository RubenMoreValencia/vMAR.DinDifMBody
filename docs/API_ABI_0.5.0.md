> Documento histórico. Para la versión activa, consulte [API/ABI 1.0.0](API_ABI_1.0.0.md). Las firmas se mantienen; los identificadores ABI anteriores no son vigentes.

# API y ABI 0.5.0
ABI 500 (antes 400). Mantener consumidores y bibliotecas de la misma versión. Firmas anteriores intactas; se añaden `forward.h`, `vmar_dmb_forward` y `vmar_dmb_forward_flat`.

## C23
`vmar_dmb_forward(model,q,qc,v,vc,tau,tc,g,gc,ext,ec,method,out,detail)`. Modelo validado y de solo lectura, buffers disjuntos, q/v/tau longitudes exactas nv, g longitud 3, ext NULL/0 o 6*n. Método `VMAR_DMB_FORWARD_CRBA=0` o `VMAR_DMB_FORWARD_ABA=1`. Salida `vmar_dmb_forward_result`: `nv,rank,solution,min_pivot,residual,compatibility,a[255]`. `a` válido solo para solution UNIQUE=0 y en su prefijo nv, cero-filled si no válido. `rank` es el rango numérico estimado; cero si no se pudo evaluarlo. `min_pivot`: mínimo de pivotes escalados de Cholesky o ABA, 0 si se necesitó QR (o fallo diagnóstico); no es condición espectral. `residual` válido solo para UNIQUE, `compatibility` para NONUNIQUE/INCOMPATIBLE. El status del API es diferente de `solution`; un problema no único o incompatible puede clasificarse correctamente (status=0). Los errores 1–9 mantienen semántica anterior y salida atómica; detalle cinco campos. Consulte SPEC.

`vmar_dmb_forward_flat` conserva el transporte de modelo de build_flat; q, v, tau, gravedad, cargas y longitudes en elementos; método entero, salida con capacidad nv+5 dobles: `[a(nv),solution,rank,min_pivot,residual,compatibility]`. diag cinco enteros. No usar aceleración si solution!=0.

## R
`dinamica_directa(marcos,padres,tipos,ejes,home,propiedades,q,v,tau,gravedad=c(0,0,0),externas=NULL,metodo=c("aba","crba"))`: lista a (NULL si no única), solucion (`unica`, `no_unica`, `incompatible`, `no_resuelta`), rango, pivote_minimo, residuo (NA si no certificada), compatibilidad (NA salvo rango deficiente). `examples/example_MP_F5_D.R`.

## Python
`Engine.forward(frames,parents,kinds,axes,home,properties,q,v,tau,gravity=(0.,0.,0.),external=None,method="aba")`: dict a (None si no única), solution (`unique`, `nonunique`, `incompatible`, `unresolved`), rank, min_pivot, residual, compatibility. None para diagnósticos no aplicables. `examples/forward.py`. No hay fallback matemático. Métodos anteriores conservados. En ambas interfaces el método ABA es el predeterminado, D1 se elige explícitamente.
