# vMAR.DinDifMBody 1.1.0 — DMB-H01

## Decisión de alcance

Esta ampliación implementa DMB-H01 de la Directiva DEH-vMAR 1.0: proveedor genérico de esfuerzos articulares y cargas externas como función del tiempo, posición, velocidad y contexto. El proveedor se evalúa en las etapas que solicita el integrador Euler o RK4. La biblioteca no incorpora leyes PD/PID, LQR, MPC, optimización ni contacto.

Se conservan los contratos de la versión 1.0.0, en particular las tablas de entradas por intervalo. Las nuevas funciones son aditivas. ABI permanece en 1000 porque no cambian las estructuras públicas existentes; el paquete pasa a 1.1.0.

## Contrato de proveedor

La firma C recibe `t`, `q[nv]`, `v[nv]`, y búferes de salida `tau[nv]` y `external[6*n]`, además de `context`. Los datos externos usan el orden momento-fuerza y son locales al origen de cada cuerpo. Las salidas se inicializan en cero antes de cada llamada y el proveedor debe escribir una respuesta completa y finita. Devuelve cero si acepta la etapa; un código distinto de cero rechaza la evaluación y se conserva como diagnóstico.

El proveedor debe ser determinista y no mutar estado confirmado ni depender de efectos laterales. La biblioteca no asume que sea causal, estable o un controlador; los controladores con memoria requieren que su estado se incluya explícitamente en el estado aumentado de otra fase.

Euler evalúa el proveedor en su estado de etapa. RK4 lo evalúa en cada una de sus cuatro etapas, incluidos los estados intermedios y el extremo derecho. También se evalúa para producir observables en los nodos de salida. Por ello, los proveedores deben tolerar llamadas repetidas en el mismo tiempo y estado. El detalle informa el número total de llamadas y el código devuelto por una falla.

Ante cualquier falla, la salida de trayectoria permanece intacta. Se conserva el paso y diagnóstico dinámico disponibles; no se retorna una trayectoria parcial.

## Condicionales diferidos

DMB-H02 queda condicionado a medir el costo de reconstrucción/transporte y contrastarlo con consumo preparado. DMB-H03 (linealización direccional) y DMB-H04 (observables solo en estados confirmados) no se incluyen hasta congelar sus contratos y contar con un consumidor verificable. La aceptación no cambia CinEstArt, vMAR, EQUDIF ni CtrlMov.

## Aceptación del hito

Además de las 74 pruebas y los oráculos aceptados en 1.0.0, el hito valida en C23, Python y R: proveedor analítico con realimentación, llamada por etapa y orden temporal, conteo de evaluaciones, compatibilidad de las tablas por intervalo, falla del proveedor, cargas no finitas, singularidad durante una etapa, atomicidad, consumidor instalado y regresión de la versión 1.0.0. La ampliación añade tres pruebas C y dos pruebas Python para proveedor, rechazo y salidas no finitas. El investigador reportó C23 PASS (77/77 Release y 77/77 ASan/UBSan, seis consumidores) y R PASS; falta Python y consolidación final. Rendimiento se informa como medición, sin umbral de aceleración ni promesa de tiempo real.
