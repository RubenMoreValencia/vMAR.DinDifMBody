# Fundamentos científicos — vMAR.DinDifMBody 1.0.0

**Autor del software:** Rubén Alexander More Valencia. Filosofía DSNeuralRNAS. Este documento sintetiza los contratos científicos A–F aprobados, no amplía el dominio F5-S ni reemplaza los encabezados públicos. La literatura clásica se identifica en [Referencias](REFERENCIAS.md).

En el nombre del motor, «diferencial» se refiere a las EDO que describen la evolución del estado y a su integración temporal. Los operadores dinámicos son evaluables numéricamente; esta versión no ofrece diferenciación automática, JVP/VJP ni gradientes automáticos de la simulación.

## 1. Representación y convenciones

Un sistema es un árbol acíclico de raíz fija. Cada cuerpo dispone de marco, padre, tipo de articulación y transformación inicial. Las coordenadas escalares se ordenan como los cuerpos móviles en la entrada; el recorrido topológico es independiente de ese orden. Las transformaciones $T_{AB}$ llevan coordenadas de B a A. En un marco local, un movimiento espacial se ordena $[\omega;v_O]$ y una fuerza espacial $[n_O;f]$. Su producto dual es potencia. La gravedad $g_W$ es aceleración física en mundo; las fuerzas externas se expresan localmente en el origen corporal.

```mermaid
flowchart TD
 P[Modelo físico validado] --> K[Cinemática y álgebra espacial]
 K --> B[RNEA]
 K --> C[CRBA]
 B --> C
 C --> D[CRBA + Cholesky]
 K --> A[ABA]
 D --> F[Campo diferencial]
 A --> F
 K --> E[Energías y potencias]
 C --> E
 F --> I[vmar_step: Euler / RK4]
 E --> I
 I --> T[Trayectorias y trabajo acumulado]
```

## 2. Hito A — Inercia espacial

Sean $m$, $c$ e $I_c$ la masa, centro de masa local y tensor de inercia central. Con $[c]_\times$ la matriz de producto cruzado, se obtiene $I_O=I_c+m[c]_\times[c]_\times^T$ y

$$\mathcal I=\begin{bmatrix}I_O&m[c]_\times\\-m[c]_\times&mI_3\end{bmatrix}.$$

GeoAlgSpa valida y construye la inercia. La raíz geométrica puede omitirse; todo móvil tiene masa positiva; una referencia fija sin masa se declara explícitamente. La realizabilidad de la inercia admite idealizaciones semidefinidas. Véase [SPEC A](SPEC_MP_F5_A.md).

## 3. Hito B — Dinámica inversa

RNEA propaga velocidades y aceleraciones espaciales mediante CinEstArt y acumula fuerzas desde las hojas hasta la raíz. Con $a_i$ cinemática (sin gravedad), $g_i$ gravitatoria local y $f_i^{ext}$ fuerza externa:

$$f_i^{body}=\mathcal I_i(a_i-g_i)+v_i\times^*\mathcal I_iv_i-f_i^{ext}.$$

La fuerza de subárbol suma las fuerzas transformadas de sus hijos. El esfuerzo generalizado se obtiene por proyección $\tau_i=S_i^Tf_i$. La reacción raíz es la fuerza/momento ejercida por el soporte sobre el sistema, no su opuesta. Véase [SPEC B](SPEC_MP_F5_B.md) y Featherstone (2008, cap. 5).

## 4. Hito C — Operadores dinámicos

$$\tau=M(q)a+b(q,v)+G(q)-\tau_{ext},\qquad h=b+G.$$

RNEA por columnas obtiene $M_{:j}=\mathrm{RNEA}(q,0,e_j,0,0)$. CRBA acumula inercias compuestas $\mathcal I_i^c=\mathcal I_i+\sum_j X_{ji}^T\mathcal I_j^cX_{ji}$ y proyecta acoplamientos entre articulaciones. CRBA es el método predeterminado de masa; la referencia por columnas sigue disponible. Se verifica simetría y reconstrucción. No se regularizan inercias singulares. El sesgo dependiente de velocidad es un vector, no una matriz de Coriolis arbitraria. Véase [SPEC C](SPEC_MP_F5_C.md), Featherstone (2008, cap. 6).

## 5. Hito D — Dinámica directa

Se resuelve $M a=\tau+\tau_{ext}-h$. El método CRBA–Cholesky emplea NumAlg y equilibrado diagonal; QR con pivoteo clasifica deficiencia de rango. ABA utiliza la recursión de inercias articuladas (Featherstone, 1983), con $U_i=I_i^A S_i$, $d_i=S_i^TU_i$, $u_i=\tau_i-S_i^Tp_i$, y reduce la inercia mediante $I_i^A-U_iU_i^T/d_i$. Las articulaciones fijas transmiten sus contribuciones sin eliminación escalar. Se realiza una pasada directa para recuperar $a$. En el camino normal no se construye M para ABA; el diagnóstico de pivote insuficiente puede usar la matriz solo para clasificar. La solución única se verifica mediante reconstrucción RNEA. Véase [SPEC D](SPEC_MP_F5_D.md), Golub y Van Loan (2013) y Featherstone (2008, cap. 7).

Las clasificaciones única, no única, incompatible y no resuelta son numéricas según las tolerancias documentadas. Un pivote mínimo escalado no es el número de condición. No se devuelve aceleración utilizable si no se certifica unicidad.

## 6. Hito E — Observación energética

$$T_b=\tfrac12\sum_i v_i^T\mathcal I_i v_i,\quad T_m=\tfrac12 v^TMv,\quad V=-\sum_i m_i g_W^T p_{c_i}^W,\quad E=T_b+V.$$

$$P_{art}=\tau^Tv,\quad P_{ext}=\sum_i(f_i^{ext})^Tv_i,\quad P_g=-\dot V.$$

Para campos gravitacionales uniformes y raíz fija, sin otras formas de energía ni disipación modelada, $r_E=\dot T+\dot V-P_{art}-P_{ext}$. Los esfuerzos y aceleraciones son entradas independientes: el operador evalúa sin corregir el estado. Un residuo nulo es una condición escalar, no certificación de todas las ecuaciones (p. ej. velocidad nula). El potencial depende de la referencia espacial. Véase [SPEC E](SPEC_MP_F5_E.md) y Lynch y Park (2017, cap. 8).

## 7. Hito F — Campo diferencial y trayectoria

$$x=(q,v,W_{art},W_{ext}),\qquad \dot x=(v,a(q,v,\tau,g,f_{ext}),P_{art},P_{ext}).$$

El campo público devuelve $(v,a)$ para una solución única. La integración interna aumenta el estado con dos trabajos, inicializados en cero. Se usa el código original `vmar_step` (Euler explícito, RK4 clásico) con paso fijo, sin otro integrador. Se reporta $r_W(t)=E(t)-E(t_0)-W_{art}(t)-W_{ext}(t)$. Las entradas se mantienen constantes por intervalo y las filas posteriores a la inicial reportan las cargas del intervalo recién concluido. Se rechazan fallos sin devolver trayectoria parcial. RK4 no es simpléctico ni conserva energía exactamente; se contrastan errores de discretización y balance acumulado. Véase [SPEC F](SPEC_MP_F5_F.md), Hairer et al. (1993).

## 8. Relación con DSNeuralRNAS

Se distinguen representación del sistema, dinámica, evolución, observación/evaluación e intervención por entradas programadas. El motor permite usar referencias físicas para estudiar futuras aproximaciones neuronales, agentes de control o metaaprendizaje; no implementa todavía esos sistemas ni acredita mejoras de aprendizaje. La contribución es la construcción de operadores verificables y su integración científica, no una nueva formulación de la mecánica clásica.
