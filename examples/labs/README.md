# Seis laboratorios de aplicación científica · MP-F5-Final

Estos casos usan el motor nativo instalado por medio de las interfaces reales de R y Python. Los consumidores C por hito siguen disponibles en `examples/installed/`. Los laboratorios no sustituyen los oráculos independientes de `reference/`; complementan la evaluación con flujos integrados. Todos los ángulos se miden respecto a los marcos definidos (en el péndulo, horizontal), unidades SI. Consulte [fundamentos](../../docs/FUNDAMENTOS_CIENTIFICOS.md).

| Caso | Planteamiento y contraste | Producto |
|---|---|---|
| LAB-01 | Péndulo conservativo m=2 kg, c=0,8 m, I=1,48; q0=−π/6, v0=0; 2 s. Comparar T corporal/matricial y fórmula de E; reducir h de 0,02 a 0,01 s. | Trayectorias, energía, máximo residuo de trabajo |
| LAB-02 | Manipulador RR, m=(2; 1,5) kg, c=(0,4; 0,3) m, L=0,8 m, Jz=(0,2;0,1); q1=0,4 sin(t), q2=0,3 cos(t). Para 41 estados prescritos, obtener esfuerzos RNEA, M analítica y por ambos métodos, recuperar aceleraciones con ABA/CRBA. No es seguimiento en lazo cerrado. | Esfuerzos, matriz de masa, aceleraciones recuperadas |
| LAB-03 | Cadena RP con masas e inercias del caso RR, q=(0,4 rad;0,1 m), v=(0,7 rad/s;−0,3 m/s), a=(0,8 rad/s²;0,2 m/s²). Contrastar M y b analíticos, invertir y resolver; trayectoria de 0,2 s con esfuerzos constantes. | Acoplamiento, unidades mixtas y balance |
| LAB-04 | Dos ramas prismáticas independientes, raíz rotada +90° en z, ejes locales x y z, masas 2 y 3 kg, g=(0,−9,81,0), esfuerzos (20,3) N y fuerzas locales (2,3) N. Aceleraciones exactas 1,19 y 2 m/s². Reacción raíz local (0; 0; 0; 49,43; 0; 3) en el estado inicial (49,43 N en x). | Trayectorias exactas, reacción, trabajo articular y externo |
| LAB-05 | Masa puntual positiva sobre su eje revoluto; M=0. Torque 0 → no única; torque 1 → incompatible. El motor debe rechazar ambas trayectorias sin aceleración válida. | Dos rechazos diagnósticos esperados |
| LAB-06 | Misma condición inicial de LAB-01; tau=0 hasta 1 s, luego +2 N·m hasta 2 s, RK4 h=0,01. Comparar prefijo común, trabajo 2(qf−q(t=1)) y residuo acumulado. | Contrafactual natural/intervenido, trabajo y balance |

Para LAB-04 se utiliza el orden espacial angular–lineal: tres componentes de momento (N·m) seguidas de tres de fuerza (N). La coma decimal de la tabla no separa componentes de ese vector.

## Ejecutar

En la raíz, después de las instalaciones:

```bash
bash scripts/validar.sh labs-python
```

Los CSV se escriben en `build-vmar/labs/python/`. Para RStudio, después de la validación R, en la misma raíz:

```r
source("examples/labs/run_labs.R", encoding = "UTF-8")
```

CSV y gráficos R en la sesión; CSV en `build-vmar/labs/R/`. El ejecutor R también hace los seis controles de manera no interactiva. Los scripts no requieren paquetes matemáticos externos. Los gráficos Python opcionales se generan con Matplotlib mediante `plot_labs.py` (véase el cuaderno). El [cuaderno Jupyter](MP_F5_Final.ipynb) utiliza la instalación local, no descarga ni ejecuta código remoto. Jupyter y Matplotlib son herramientas de análisis opcionales.

## Indicadores y límites

En Linux 1.0.0 se ejecutaron los seis laboratorios Python. Consulte [métricas efectivas](../../evidence/linux-1.0.0/lab-metrics.csv) y [estado](../../evidence/STATUS.md). R 1.0.0 debe confirmar sus seis resultados en la máquina del investigador. La tolerancia de balance de trayectoria para los casos integrados es 1e-5 J; los contrastes escalares de fórmulas usan 2e-10 escalado. No se extrapolan a cualquier topología, tiempo o escala.
