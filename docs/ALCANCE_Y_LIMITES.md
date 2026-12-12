# Alcance y límites — línea base 1.0.0 y candidata 1.1.0

## Perfil F5-S

Se conserva el perfil rector aprobado: 1–256 cuerpos de árbol acíclico de raíz fija, hasta 255 coordenadas escalares fijas/revolutas/prismáticas (las fijas no tienen coordenadas), nq=nv, SI y orden espacial angular–lineal. DMB-H01 amplía únicamente la fuente de esfuerzos/cargas en 1.1.0; el dominio físico se conserva. Las masas puntuales físicamente válidas se admiten dentro de las tolerancias de GeoAlgSpa; pueden originar singularidades de M. La raíz geométrica o física es fija.

## Límites matemáticos y computacionales

El término diferencial denota ecuaciones diferenciales ordinarias y evolución temporal. No designa diferenciación automática: esta versión no implementa JVP, VJP, derivadas de operadores ni gradientes automáticos de trayectorias para optimización diferenciable.

- No se dispone de coordenadas no escalares, raíz flotante, contacto/impacto, fricción o actuadores específicos, lazos cerrados, restricciones DAE ni modelos flexibles. Requisitos históricos SPEC-04–06, D04 y otros rectores no recuperados literalmente permanecen pendientes; no se reconstruyen ni se certifican por analogía.
- No hay regularización o pseudoinversa automática. Rango y compatibilidad son clasificaciones numéricas. El residuo RNEA verifica esfuerzos, no garantiza error de aceleración en sistemas mal condicionados. No se estima un número de condición general.
- Un residuo de energía nulo no basta para certificar la dinámica. El balance acumulado informa desviación de la integración, no impone una corrección.
- Euler y RK4 son de paso fijo. Solo se detectan singularidades en nodos/etapas evaluados; no hay localizador continuo de eventos. Las tablas por intervalo siguen disponibles; la candidata DMB-H01 agrega un callback sin memoria interna evaluado en etapas. No es un controlador de tiempo real ni incluye estado PID. Se admite hasta 10 000 intervalos, con salida de tamaño `(steps+1)*(18+3*nv)` doubles. El máximo de 256 cuerpos se contrasta mediante pruebas de capacidad y un paso, no una simulación de 10 000 pasos con 256 cuerpos.
- Los benchmarks emplean configuraciones concretas, modelos preconstruidos y pocas repeticiones en la mayor capacidad. No se afirma complejidad global lineal, tiempo real, superioridad universal o independencia estadística de los contrastes.
- C usa modelos validados reutilizables de solo lectura. R/Python reconstruyen el modelo en el transporte plano; no hay handle nativo persistente. DMB-H02 permanece condicionado a medición. Los contratos de longitud, unidades, alineación y no solapamiento son precondiciones. Las estructuras no son un formato de serialización interplataforma.

## Estado de distribución

Se preparó y ejecutó 1.0.0 en Linux con herramientas C/Python. La aceptación local macOS/R de 1.0.0 está documentada en [LOCAL_ACCEPTANCE.md](../evidence/LOCAL_ACCEPTANCE.md). El código fuente está disponible públicamente; el autor controla la creación de tag y release. No se ha verificado una revisión Git remota del integrador recuperado; se fijaron sus tres archivos por SHA-256. El lock de las demás dependencias verifica las fuentes de compilación listadas, no todos los documentos de los snapshots.
