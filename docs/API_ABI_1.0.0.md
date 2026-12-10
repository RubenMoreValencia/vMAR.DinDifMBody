# Contrato público — versión 1.0.0, ABI 1000

La versión 1.0.0 mantiene las firmas y estructuras del motor 0.7.0; el identificador de ABI cambia de 700 a 1000 y SOVERSION de 0 a 1. Recompile consumidores y use wrappers 1.0.0. No mezcle binarios históricos. Los seis encabezados de `include/vmar_dindifmbody/` son normativos. Los contratos por hito enlazados a continuación documentan los argumentos y resultados incorporados entonces; sus números de ABI no son vigentes.

## Inventario de 16 símbolos nativos

| Encabezado | Símbolos | Contrato detallado |
|---|---|---|
| `physical.h` | `vmar_dmb_abi`, `vmar_dmb_build`, `vmar_dmb_get`, `vmar_dmb_reframe`, `vmar_dmb_build_flat` | [A](API_ABI_0.2.0.md) |
| `inverse.h` | `vmar_dmb_inverse`, `vmar_dmb_inverse_flat` | [B](API_ABI_0.3.0.md) |
| `operators.h` | `vmar_dmb_operators`, `vmar_dmb_operators_flat` | [C](API_ABI_0.4.0.md) |
| `forward.h` | `vmar_dmb_forward`, `vmar_dmb_forward_flat` | [D](API_ABI_0.5.0.md) |
| `energy.h` | `vmar_dmb_energy`, `vmar_dmb_energy_flat` | [E](API_ABI_0.6.0.md) |
| `trajectory.h` | `vmar_dmb_field`, `vmar_dmb_trajectory`, `vmar_dmb_trajectory_flat` | [F](API_ABI_0.7.0.md) |

El integrador original `vmar_step` es privado y no pertenece a la API de exportación. Se verifica el conjunto exacto de símbolos vmar en la validación nativa.

## Transporte común

| Campo | Forma y significado |
|---|---|
| `frames`/`marcos` | n identificadores positivos únicos; int32 en transporte plano |
| `parents`/`padres` | índice base cero del padre; −1 indica raíz |
| `kinds`/`tipos` | 0 fija, 1 revoluta, 2 prismática |
| `axes`/`ejes` | n×3 eje articular local |
| `home` | n×14: rotación por filas 9, traslación 3, destino, origen |
| `properties`/`propiedades` | p×15: marco, presencia 0/1, masa, centro 3, tensor central por filas 9 |
| `q`, `v`, `a`, `tau` | vectores de nv coordenadas móviles, en orden de entrada |
| `gravity`/`gravedad` | vector físico de aceleración, 3 valores en mundo |
| `external`/`externas` | NULL/None o n×6 local, momento xyz y fuerza xyz; en trayectorias, también tabla por intervalo |

Longitudes en elementos, salida nativa por filas. Modelo C construido mediante `vmar_dmb_build`, propiedad del llamador, sin retención de punteros externos; no se modifica tras validación. Punteros válidos, alineados y no solapados. Detalle/diag es salida separada y puede cambiar ante fallo; datos de salida no cambian ante error. Los estados 0–10 se definen en `physical.h`. Para dinámica directa, el status C (éxito de evaluación) se distingue de `solution`: 0 única, 1 no única, 2 incompatible, 3 no resuelta; solo la primera tiene aceleración válida. Campo y trayectoria devuelven status 10 ante ausencia de solución única certificada.

## Interfaces de alto nivel

| Función R | Método Python | Resultado |
|---|---|---|
| `construir_modelo_fisico` | `Engine.build` | Cuerpos, inercias, orden, offsets y dimensiones |
| `dinamica_inversa` | `Engine.inverse` | Esfuerzos, fuerzas de subárbol y reacción raíz |
| `operadores_dinamicos` | `Engine.operators` | M, b, G, h y carga generalizada; `crba` o `rnea` |
| `dinamica_directa` | `Engine.forward` | a, clasificación, rango, pivote, residuo, compatibilidad; `aba` o `crba` |
| `energia_dinamica` | `Engine.energy` | Trece escalares energéticos y de balance |
| `campo_diferencial` | `Engine.field` | Diagnóstico y derivada `(v,a)` o NULL/None |
| `integrar_trayectoria` | `Engine.trajectory` | Data frame R o dict `columns/rows` Python |

La trayectoria exige paso positivo, malla uniforme y 1–10 000 intervalos. `tau` puede ser vector constante o matriz `pasos × nv`. Las cargas son constantes o `n × 6 × pasos` en R, `steps × n × 6` en Python. R devuelve `tiempo, q1.., v1.., a1.., T, T_matricial, V, E, dT, dV, dE, P_articular, P_externa, P_gravedad, balance, balance_escalado, diferencia_cinetica_escalada, W_articular, W_externa, balance_trabajo, balance_trabajo_escalado`; Python conserva nombres ingleses correspondientes en el contrato F. Total de filas: pasos+1; columnas: 18+3nv. El estado público de campo no contiene trabajos; los integra la trayectoria como estado aumentado. Las filas posteriores al primer nodo reportan cargas del intervalo anterior. Las discontinuidades se programan en la malla.

## Consumo C

Tras instalar con el ejecutor, use `find_package(vmar_dindifmbody 1.0.0 EXACT CONFIG REQUIRED)` y enlace a `vmar::vmar_dindifmbody`. Ejemplo completo en `examples/installed/`. La comprobación de versiones de NumAlg se realiza mediante el lock de fuentes, dado que su paquete CMake no ofrece archivo de versión. No se distribuyen binarios ni se garantiza compatibilidad binaria entre arquitecturas. Las rutas a las bibliotecas se configuran durante el procedimiento de instalación, no en los archivos de usuario globales.
