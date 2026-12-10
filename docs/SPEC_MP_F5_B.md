> Especificación histórica del hito; se preservan sus decisiones científicas. Para el estado activo, consulte [alcance 1.0.0](ALCANCE_Y_LIMITES.md) y [evidencias](../evidence/STATUS.md).

# MP-F5-B — Especificación científica (0.3.0)

## Dependencia y alcance
Línea base MP-F5-A 0.2.0 técnicamente aceptada por el investigador en macOS: C23, R y Python consolidados. Los registros textuales fueron aportados en la conversación; el ZIP macOS con bytes originales no fue adjuntado. Las fuentes base provienen de la preparación canónica local, comprobadas frente al candidato A. Se conservan la topología, el modelo físico, los trece ensayos PHY, la asociación por marco y las revisiones exactas de NumAlg, GeoAlgSpa y CinEstArt en `dependencies.lock`.

Dominio F5-S: árbol acíclico con raíz fija, 1–256 cuerpos, hasta 255 coordenadas escalares, articulaciones fijas, revolutas y prismáticas; nq=nv; cuerpos móviles con masa positiva, cuerpos fijos geométricos posibles. SI. Posiciones/velocidades/aceleraciones en orden de entrada de articulaciones móviles; índices de cuerpo base cero. T_AB transforma B a A. Los vectores espaciales tienen orden angular–lineal: [omega,v], [momento,fuerza]. La raíz puede estar situada y orientada en un marco mundo externo fijo.

## Modelo de dinámica inversa
CinEstArt `vmar_cin_motion2` produce la pose T_Wi, velocidad espacial corporal V_i y aceleración espacial corporal A_i, sin gravedad. Para gravedad física g_W, la aceleración efectiva es A_i - Ad(T_iW)[0,g_W]. El momento lineal/angular espacial H_i = I_i V_i se obtiene con GeoAlgSpa. Para cada cuerpo físico se construye F_i = I_i A_eff_i + V_i ×* H_i - F_ext_i. Para una referencia geométrica el término inercial es cero; puede transmitir carga externa aplicada y cargas de descendientes. Cargas externas: fuerzas ejercidas **sobre** el sistema; expresadas en el origen del marco local de cada cuerpo; no son pares articulares ni fuerzas expresadas en mundo. Se restan al esfuerzo requerido.

En orden topológico inverso, se suma la fuerza del subárbol transformada al padre mediante GeoAlgSpa `vmar_geo_spatial_force(T_parent_child,F_i)`. El esfuerzo generalizado es `vmar_geo_spatial_power(S_i,F_i)`, donde S_i procede de CinEstArt. Las articulaciones fijas no generan coordenadas. La reacción de raíz es la carga espacial que el soporte debe aplicar al sistema, expresada en el marco raíz. Para comparar con una medición de fuerza del sistema sobre el soporte, invertir el signo. Los resultados de subárbol no son por sí solos fuerzas de contacto ni una descomposición de esfuerzos de actuador/restricción.

La operación nativa reutiliza modelos validados, con memoria acotada y sin reserva dinámica retenida. El consumidor plano R/Python vuelve a validar/construir el modelo por llamada. No se afirma coste O(n) del camino completo: la cinemática y la validación heredadas intervienen. No se duplica la implementación matemática de NumAlg/GeoAlgSpa/CinEstArt.

## Referencias analíticas independientes
Caso horizontal: cuerpo de masa 2, centro local (0.8,0,0), I_c=diag(0.15,0.15,0.2), eje z. q=0, v=0, a=2, g=(0,-9.81,0): Izz=1.48, tau=1.48*2+2*0.8*9.81=18.656 N m. Reacción Fy=2*(9.81+0.8*2)=22.82 N.

RR planar: dos masas m1,m2; distancias COM d1,d2; longitud L; inercias centrales J1,J2. M11=J1+J2+m1*d1^2+m2*(L^2+d2^2+2*L*d2*cos(q2)); M12=J2+m2*(d2^2+L*d2*cos(q2)); M22=J2+m2*d2^2; sesgo de velocidad h1=-m2*L*d2*sin(q2)*(2*v1*v2+v2^2), h2=m2*L*d2*sin(q2)*v1^2; G2=m2*d2*g*cos(q1+q2); G1=(m1*d1+m2*L)*g*cos(q1)+G2. El oráculo evalúa tau=M*a+h+G; no utiliza estas expresiones en el núcleo.

RP planar: r=L+q2+d2; tau1=(J1+J2+m1*d1^2+m2*r^2)*a1+2*m2*r*v1*v2+(m1*d1+m2*r)*g*cos(q1); tau2=m2*(a2-r*v1^2+g*sin(q1)).

El oráculo cartesiano 3D usa cinemática independiente, aceleración del centro de masa, tensor central en mundo, Newton–Euler clásico y suma directa de descendientes, sin álgebra espacial vMAR en la referencia. Aleatoriza rotaciones, ejes, topologías, cargas externas, propiedades y orden de cuerpos; contrasta esfuerzos y 6 componentes de cada carga de subárbol.

## Criterios de aceptación
- CTest: 13 PHY previos + 12 RNEA nuevos, Release y ASan/UBSan (instrumentación del motor y tests; dependencias Release).
- Consumidores instalados PHY-14 y RNEA, símbolos nativos y huellas de cuatro bibliotecas.
- Python: ocho pruebas, 300 casos PHY (10 800 componentes), 300 RR/RP (600 esfuerzos), 120 casos 3D (5 520 componentes). Tolerancia escalada: PHY 2e-12, RNEA 2e-11.
- R: regenerar efectivamente NAMESPACE y ambos Rd con roxygen2, R CMD check Status: OK, instalación, testthat, 300 PHY + 300 RR/RP con las mismas tolerancias. R usa semilla propia, no mismos casos que Python.
- Consolidar recibos con huellas coincidentes; prohibido declarar aceptación macOS de 0.3.0 con recibos de 0.2.0.

## Exclusiones
Sin matriz de masa como API (F5-C), dinámica directa (F5-D), balances/energía (F5-E), integración ODE (F5-F), raíz flotante, nq distinto de nv, contactos, lazos cerrados, fricción o actuadores específicos. No se atribuye validación universal fuera del dominio ensayado. No se ha realizado publicación remota.
