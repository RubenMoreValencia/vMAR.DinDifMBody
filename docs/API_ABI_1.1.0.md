# Contrato API/ABI — vMAR.DinDifMBody 1.1.0 (candidata)

## Compatibilidad

La versión 1.1.0 agrega DMB-H01. Conserva ABI 1000, SOVERSION 1, las estructuras públicas y las funciones de 1.0.0. No requiere migrar consumidores anteriores, aunque deben recompilarse para enlazar los dos símbolos añadidos. La candidata se fija como `vmar_dindifmbody 1.1.0 EXACT` en CMake. La especificación aceptada de 1.0.0 permanece en [API_ABI_1.0.0.md](API_ABI_1.0.0.md).

## Proveedor de etapa

`trajectory.h` declara:

- `vmar_dmb_effort_provider`: callback que recibe `t`, `q[nv]`, `v[nv]`, y escribe `tau[nv]` y `external[6*n]`, más un contexto del llamador.
- `vmar_dmb_trajectory_provider`: evalúa el callback en cada etapa Euler/RK4 y en los nodos de salida para calcular aceleraciones, potencias y energía.
- `vmar_dmb_trajectory_provider_flat`: transporte para R/Python/C; informa llamadas y código de rechazo por medio de salidas separadas.

El proveedor devuelve 0 para aceptar; cualquier otro entero lo rechaza y se conserva en `provider_status`. Búferes se inicializan en cero antes de la invocación; el proveedor debe escribir resultados finitos completos. `external` tiene seis valores por cuerpo, momento-fuerza angular-lineal, marco local al origen del cuerpo. `context` pertenece al consumidor y no se conserva después del retorno.

Para una trayectoria de `steps` intervalos, con Euler se llama una vez por etapa dinámica y una vez por nodo de salida; con RK4 se llama cuatro veces por intervalo y también al generar cada fila de salida. El total se informa en `provider_calls`; las llamadas repetidas con idénticos argumentos deben producir idénticas salidas. El proveedor no debe modificar estado confirmado ni depender de memoria interna para realizar control. Los controladores con estado deben extender el estado aumentado bajo la fase responsable.

Status 11 significa que el proveedor rechazó una etapa. Las fallas del proveedor, no finitud, singularidad, error del integrador o capacidad insuficiente dejan intacto el búfer de trayectoria; el detalle y el diagnóstico de proveedor se actualizan.

## Bindings

Python: `Engine.trajectory_provider(..., provider, ...)`; el callable recibe `(t, q, v)` y devuelve `(tau, external)`, con `external=None` o una matriz/lista de `n × 6`. Si el callable lanza una excepción, se devuelve al llamador después de cancelar la integración sin publicar datos parciales.

R: `integrar_trayectoria_proveedor(..., proveedor, ...)`; `proveedor(t, q, v)` devuelve `list(tau=numeric(nv), externas=NULL o matriz n × 6)`. `attr(resultado, "provider_calls")` informa evaluaciones.

La matriz/tablas de esfuerzos y cargas constantes o por intervalo de `vmar_dmb_trajectory`, `Engine.trajectory()` e `integrar_trayectoria()` conserva exactamente la semántica 1.0.0.

## Símbolos públicos

Los 16 símbolos de 1.0.0 se conservan. Se agregan `vmar_dmb_trajectory_provider` y `vmar_dmb_trajectory_provider_flat`; `vmar_step` continúa privado. Total esperado: 18 símbolos exportados.

## Límite del alcance

El callback es un proveedor de esfuerzo y carga. No es API de controlador de lazo cerrado con memoria, ni añade un mecanismo para integrar el estado de un controlador. DMB-H02–04 se mantienen condicionados por la Directiva DEH-vMAR 1.0.
