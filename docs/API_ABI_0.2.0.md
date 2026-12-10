> Documento histórico. Para la versión activa, consulte [API/ABI 1.0.0](API_ABI_1.0.0.md). Las firmas se mantienen; los identificadores ABI anteriores no son vigentes.

# Contrato API/ABI 0.2.0
El encabezado `include/vmar_dindifmbody/physical.h` es normativo. ABI inicial 200, cinco símbolos públicos. C23 nativo, sin estado global mutable ni asignaciones dinámicas retenidas. `vmar_dmb_model` es de tamaño fijo dependiente de ABI/plataforma; 145440 bytes medidos en Linux x86_64. El consumidor lo reserva y trata como solo lectura tras construir; no serializar memoria cruda. El perfil no ofrece un handle opaco ni compatibilidad binaria entre plataformas. Los buffers se expresan en elementos; deben ser válidos, alineados y no superpuestos. No es un contrato de detección de alias o punteros inválidos. Las salidas de datos se escriben solo al éxito; `detail/diag` es una salida diagnóstica separada que sí cambia en error.

| Función | Contrato |
|---|---|
| vmar_dmb_abi | devuelve 200 |
| vmar_dmb_build | valida y copia cuerpos, ejes, home, propiedades y orden/offset; requiere salida model y detail |
| vmar_dmb_get | consulta por marco en modelo validado; devuelve parámetros y matriz espacial local |
| vmar_dmb_reframe | GeoAlgSpa transforma la inercia al destino T_AB; oc>=36; verifica from_frame |
| vmar_dmb_build_flat | transporte común de R/Python; n, arrays de topología, ejes, home, propiedades, salidas y diag |

Status: 0 OK; 1 argumento; 2 capacidad; 3 CinEstArt; 4 asociación/marco; 5 entrada física rechazada por Geo; 6 operación Geo posterior; 7 referencia geométrica inválida/no transformable. Diagnóstico `body,entry,cin,geo`; SIZE_MAX o -1 representa índice no aplicable. Los códigos de motores se conservan. En `get` no hay detalle separado. Los identificadores de marcos nativos son uint32 positivos; transporte flat usa frames int32 positivos, y las poses/propiedades usan double entero exacto. La identidad debe coincidir con CinEstArt. R/Python usan índices de cuerpo base cero; -1 para padre raíz y offset fijo. Orden devuelto es recorrido topológico, offset orden de entrada móvil. No se mezcla offset con frame.

### Transporte flat
`axes` 3n; `home` 14n (R9 por filas, t3, destino, origen); `pc` número de filas físicas, cada una de 15 doubles: frame, present, mass, center3, central9 por filas. `out` >=50n: present, mass, center3, central9, spatial36 por filas. `order`, `offset` >=n (cap); `meta` 3: root,nq,nv; `diag` 4. `pc=0` es admisible solo si no hay cuerpos no raíz. Todas las demás longitudes se validan antes del acceso. No se admite modificar un modelo validado directamente. Los bindings no exponen aún el reencuadre; el objeto devuelto es una copia de consulta del modelo, no un handle nativo persistente. Los futuros motores C consumirán `vmar_dmb_model` directamente.
