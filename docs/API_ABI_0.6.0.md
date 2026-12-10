> Documento histórico. Para la versión activa, consulte [API/ABI 1.0.0](API_ABI_1.0.0.md). Las firmas se mantienen; los identificadores ABI anteriores no son vigentes.

# Contrato público MP-F5-E — 0.6.0

ABI nativa 600 (`vmar_dmb_abi()`). Se conservan firmas de A–D, con consumidores recompilados. Nuevos símbolos `vmar_dmb_energy` y `vmar_dmb_energy_flat` declarados en `include/vmar_dindifmbody/energy.h`. Modelo validado, solo lectura y almacenamiento propiedad del llamador. Sin punteros retenidos. q,v,a,tau tienen longitud nv, en orden de entrada; gravedad longitud 3; externas NULL/0 o n×6 local angular–lineal. Salida atómica y detalle obligatorio; estados no finitos rechazados. Estados singulares y no equilibrados aceptados como observaciones.

| Índice plano (0-based) | C y Python | R | Unidad |
|---:|---|---|---|
|0|kinetic|T|J|
|1|kinetic_matrix|T_matricial|J|
|2|potential|V|J|
|3|total|E|J|
|4|dkinetic|dT|W|
|5|dpotential|dV|W|
|6|dtotal|dE|W|
|7|joint_power|P_articular|W|
|8|external_power|P_externa|W|
|9|gravity_power|P_gravedad|W|
|10|balance|balance|W|
|11|balance_scaled|balance_escalado|1|
|12|kinetic_scaled|diferencia_cinetica_escalada|1|

R: `energia_dinamica(marcos,padres,tipos,ejes,home,propiedades,q,v,a,tau,gravedad=c(0,0,0),externas=NULL)`. Lista de escalares. Python: `Engine.energy(frames,parents,kinds,axes,home,properties,q,v,a,tau,gravity=(0,0,0),external=None)`, dict. Transporte igual a A–D. Ejemplos instalados y oráculos en `examples/` y `reference/`. No hay valores de energía per-body en esta interfaz; los 13 escalares corresponden al sistema completo. El contrato no incluye energía disipada acumulada ni integración.
