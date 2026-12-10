> Especificación histórica del hito; se preservan sus decisiones científicas. Para el estado activo, consulte [alcance 1.0.0](ALCANCE_Y_LIMITES.md) y [evidencias](../evidence/STATUS.md).

# Especificación científica MP-F5-A — perfil F5-S
La unidad de construcción es un árbol de raíz fija con 1–256 cuerpos, 0–255 coordenadas escalares, articulaciones fijas/revolutas/prismáticas y nq=nv. CinEstArt define índices y offsets, y valida el árbol y sus poses/ejes en q=0. Se copia la configuración estructural validada sin punteros externos. La asociación física se hace por identificador de marco único, no por orden de entrada de propiedades.

## Inercia física
Se trabaja en SI, con centro de masa c local, tensor central Ic expresado en ejes corporales, inercia respecto al origen Io y convención angular–lineal. Io = Ic + m[c]×[c]×ᵀ. La matriz espacial es [[Io,m[c]×],[-m[c]×,m Id]]. Se delega la construcción y validación a `vmar_geo_spatial_inertia` y `vmar_geo_spatial_inertia_check`. GeoAlgSpa aplica tolerancia 1e-12 y comprueba la realizabilidad mediante la semidefinición de la covarianza asociada. El motor no reproduce la fórmula; las referencias independientes sí. En casos de escala extrema o cancelación, la validación de la inercia espacial puede rechazar una entrada central válida: se propaga el estado de GeoAlgSpa sin relajar tolerancias.

La raíz fija puede carecer de masa (marco geométrico omitido) o tener propiedades físicas explícitas. Un cuerpo fijo no raíz puede ser referencia geométrica solo si se declara `present=0` con parámetros exactamente cero; no se interpreta como inercia física de masa nula. Todo móvil requiere `present=1`, m>0, y toda asociación no raíz es obligatoria. No se acepta una masa física cero. La masa puntual idealizada con Ic=0 es válida dentro del contrato GeoAlgSpa. Una inercia individual válida no garantiza que la matriz de masa generalizada sea invertible.

El modelo conserva los parámetros centrales originales; la matriz espacial respeta la simetrización tolerada por GeoAlgSpa. No se infiere ni verifica la procedencia de las unidades: SI es precondición del consumidor. El reencuadre requiere T_AB con B igual al marco corporal; el destino es un identificador positivo, puede ser externo. La coherencia de la pose con una configuración efectiva es responsabilidad del consumidor, no se conoce un q actual en F5-A.

## Delimitación
No se calcula gravedad, fuerzas, masa generalizada, sesgo, dinámica inversa o directa, energía de sistema, contacto, control ni integración. Los requisitos históricos SPEC-04–06, D04 literal, coordenadas no escalares, lazos y raíz flotante permanecen pendientes. La comprobación cinemática en cero no constituye certificación de todas las configuraciones. F5-B deberá consumir el modelo físico junto a la propagación de segundo orden de CinEstArt, sin duplicar operaciones.

## Tolerancias de prueba
Oráculos analíticos: |a-b| ≤ 2e-12 max(1,|b|), sobre un rango controlado de masas, centros y tensores; no equivale a garantía universal de error. El modelo geométrico sin masa tiene matriz de almacenamiento cero y bandera de ausencia; no debe pasarse a operadores Geo de inercia física. Las pruebas incluyen condiciones límite y fallos atómicos, no son muestras estadísticas independientes.
