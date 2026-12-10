> Especificación histórica del hito; se preservan sus decisiones científicas. Para el estado activo, consulte [alcance 1.0.0](ALCANCE_Y_LIMITES.md) y [evidencias](../evidence/STATUS.md).

# MP-F5-E — Energía, potencia y balances físicos (0.6.0)

## Alcance
Se conserva el contrato de MP-F5-S: árbol de raíz fija, 1–256 cuerpos, articulaciones fijas/revolutas/prismáticas, nq=nv hasta 255, SI, orden angular–lineal y T_AB mapea B a A. El modelo físico es de solo lectura. Gravedad uniforme y constante en el marco mundo; cargas locales en los orígenes corporales en orden de entrada. No hay integración temporal, contactos, disipación implícita, raíces flotantes ni lazos. Si existe fricción modelada explícitamente como carga aplicada, su potencia forma parte de las cargas suministradas.

## E1: energía
- `T = sum_i (1/2 v_i^T I_i v_i)` usa GeoAlgSpa y CinEstArt. `T_matricial = (1/2) qdot^T M qdot` utiliza CRBA de F5-C y gemv/dot de NumAlg. No se fuerza igualdad ni se recorta el resultado. Para construir M se reutiliza la API pública de operadores (incluye cálculo de sesgo, sin necesidad de resolver).
- `V = -sum_i m_i g_W^T p_ci^W`, incluyendo todos los cuerpos físicos, fijos y raíz. Referencia de potencial en el origen mundo. Trasladar el origen puede cambiar V por una constante sin cambiar las tasas. No se exige V >= 0.
- `E=T+V`. Modelos físicos semidefinidos, singulares y sin grados de libertad son válidos para observar energía.

## E2: potencias y tasas
- `dT = sum_i a_i^T I_i v_i` con aceleración espacial corporal de motion2 (sin gravedad ficticia). La forma cuadrática tiene derivada local porque I_i es constante en su marco; la contribución gyroscópica no realiza trabajo. La potencia gravitacional `Pg=sum_i m_i g_W^T vc_i^W` utiliza velocidad cartesiana del centro de masa (CinEstArt). `dV=-Pg` para campo uniforme constante.
- `Pj=tau^T qdot`, `Pe=sum_i fext_i^T v_i`; raíz fija tiene potencia cero. Se incluyen cargas sobre referencias geométricas móviles con velocidad heredada. No se suma Pg nuevamente al balance de E.

## E3: balance observacional
- Entradas a y tau son independientes, nunca se calculan una a partir de la otra dentro del evaluador. `dE=dT+dV`; `rE=dE-Pj-Pe`. Se retorna el residuo firmado en W, incluso si no es cero. `balance_scaled=abs(rE)/max(1,abs(dT),abs(dV),abs(Pj),abs(Pe))`; `kinetic_scaled=abs(T-T_matricial)/max(1,abs(T),abs(T_matricial))`. Referencias numéricas 1 W y 1 J respectivamente; métricas adimensionales. No constituyen clasificador automático de dinámica ni de estabilidad. Un balance cero puede ocultar esfuerzos inconsistentes ortogonales a la velocidad, en particular con v=0. Para certificar ecuaciones articulares se necesita también RNEA.
- No se resuelve dinámica directa, ni se requiere invertibilidad de M. Un estado fuera de la dinámica es observable, no un error de ejecución. Argumentos inválidos, no finitos o errores nativos sí son errores y no modifican la salida.
- Conservación instantánea en estados dinámicamente consistentes sin cargas ni actuación; conservación a lo largo de trayectorias y error de integración quedan para MP-F5-F. El ejemplo R recorre estados prescritos por ángulo, no una trayectoria temporal.

## Aceptación
12 pruebas nuevas C23, 50 regresiones. Oráculo Python planar RR/RP: 300 casos/3900 comparaciones; oráculo Python cartesiano 3D: 120/1560. R planar: 300/3900. Se comparan los 13 resultados contra fórmulas independientes (T, dT, V, Pg, Pj, Pe y sus identidades); en un tercio de casos se altera el esfuerzo para contrastar balances no nulos. Tolerancia escalada por componente 2e-10 (`abs(x-ref)/max(1,abs(ref))`). Los experimentos de capacidad usan RNEA para construir esfuerzos, no son oráculo independiente. ENE-04 usa diferencias centrales para comprobar la tasa potencial. Pruebas previas de dinámica se conservan; el paso de ABI 500 a 600 impide mezclar consumidores. No se añade motor externo. Consulte `evidence/STATUS.md`.
