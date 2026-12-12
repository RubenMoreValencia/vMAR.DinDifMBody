# vMAR.DinDifMBody 1.1.0 — candidata DMB-H01

**Dinámica diferencial de sistemas multicuerpo articulados · Filosofía DSNeuralRNAS**  
Rubén Alexander More Valencia · 2026 · MIT

Motor científico nativo C23 para representar, evaluar y simular árboles de cuerpos rígidos de raíz fija. Integra la representación física, la dinámica inversa y directa, los operadores de masa y sesgo, la evaluación energética y la evolución temporal. R y Python son interfaces de consumo; no sustituyen el cálculo nativo.

**Estado:** 1.0.0 conserva su aceptación técnica. Para la candidata 1.1.0, el investigador reportó C23 PASS (77/77 Release y 77/77 ASan/UBSan, seis consumidores) y R PASS (R CMD check: Status: OK, oráculos y seis laboratorios); Python y la consolidación final siguen pendientes. Por ello 1.1.0 continúa como candidata y aún no corresponde etiquetarla ni publicarla como release. Consulte el [estado de esta candidata](docs/ESTADO_CANDIDATO_1.1.0.md), la [secuencia de aceptación](docs/ACEPTACION_DMB_H01.md) y la [guía de publicación con GitHub Desktop](docs/PUBLICACION.md). El código fuente está disponible en el [repositorio público](https://github.com/RubenMoreValencia/vMAR.DinDifMBody). [English README](README.en.md).

En este proyecto, **diferencial** se refiere a la formulación de ecuaciones diferenciales ordinarias (EDO) y a la integración temporal de sistemas multicuerpo. No significa diferenciación automática ni una implementación de *differentiable physics*: no se ofrecen JVP, VJP ni gradientes automáticos de la trayectoria.

## Alcance y arquitectura

| Capa | Responsabilidad |
|---|---|
| [vMAR.NumAlg](https://github.com/RubenMoreValencia/vMAR.NumAlg) | Álgebra numérica y factorizaciones |
| [vMAR.GeoAlgSpa](https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa) | Geometría, transformación dual y álgebra espacial |
| [vMAR.CinEstArt](https://github.com/RubenMoreValencia/vMAR.CinEstArt) | Topología y cinemática de segundo orden |
| DinDifMBody | Inercias, RNEA, CRBA, ABA, energía, campo diferencial y trayectorias |
| vMAR 0.1.16 | `vmar_step`, Euler explícito y RK4; copia privada con huellas verificables |

Árbol acíclico de raíz fija, 1–256 cuerpos, hasta 255 coordenadas escalares, articulaciones fijas/revolutas/prismáticas, nq=nv, SI, convención angular–lineal. Gravedad uniforme en mundo y cargas locales en el origen de cada cuerpo. No incluye contacto, lazos cerrados, raíz flotante, DAE, integración adaptativa ni controladores con estado. La candidata 1.1.0 agrega proveedores sin memoria interna que calculan esfuerzos y cargas en cada etapa a partir de t, q y v. Se distingue la validez física de la solución dinámica única. Consulte [fundamentos](docs/FUNDAMENTOS_CIENTIFICOS.md), [API/ABI 1.1.0](docs/API_ABI_1.1.0.md) y [límites](docs/ALCANCE_Y_LIMITES.md).

## Instalación y reproducción

Requisitos: macOS o Linux, Clang/AppleClang con soporte C23, CMake con soporte `C_STANDARD 23` (se recomienda 3.31 o posterior), Git si se usan checkouts, Python ≥3.10. La matriz de aceptación histórica 1.0.0 utiliza Clang en Linux y AppleClang en macOS; el candidato 1.1.0 debe completar de nuevo las etapas descritas abajo. GCC no forma parte de la matriz certificada. Para R se requieren R, `roxygen2` y `testthat`. Para gráficos Python, Matplotlib es opcional. No se requieren NumPy, SciPy, BLAS o un motor dinámico externo como dependencia de ejecución de DinDifMBody.

Los tres repositorios de dependencia deben estar junto a `vMAR.DinDifMBody`, o en el directorio indicado por `VMAR_DEPS`. Las revisiones exactas están en [dependencies.lock](docs/dependencies.lock); las fuentes de compilación se comprueban mediante SHA-256. Los tres repositorios y commits fijados se comprobaron accesibles en GitHub durante la revisión documental. Los tags de las dependencias se recomiendan como referencias de publicación, pero no sustituyen el pin exacto. Véase la [tabla de revisiones y política de versionado](docs/PUBLICACION.md#4-dependencias-y-versionado). Si ya tienes los repositorios, no vuelvas a clonarlos. Para un usuario nuevo, desde un directorio común, obtener las tres dependencias:

```bash
 git clone https://github.com/RubenMoreValencia/vMAR.NumAlg
 git clone https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa
 git clone https://github.com/RubenMoreValencia/vMAR.CinEstArt
```

El ejecutor extrae las revisiones fijadas con `git archive` si dispone de Git local; no cambia la rama activa. Con snapshots sin `.git`, verifica el contenido de compilación, no la asociación independiente a una revisión Git. Si alguna revisión no está disponible, no se debe sustituir por HEAD ni eludir el control.

Desde la raíz del proyecto:

```bash
shasum -a 256 -c SHA256SUMS
bash scripts/validar.sh native
```

`SHA256SUMS` es el único manifiesto general vigente de la distribución. Los manifiestos auxiliares `SHA256SUMS_CLION` y `SHA256SUMS_R_HF1`–`HF3` corresponden a continuidad histórica de MP-F5-A; no validan el candidato 1.1.0. Véase [política de integridad](docs/PUBLICACION.md#3-integridad-y-archivos-históricos).

En RStudio, con una sesión nueva y el directorio de trabajo en esta misma raíz:

```r
source("reference/run_in_RStudio.R", encoding = "UTF-8")
source("examples/labs/run_labs.R", encoding = "UTF-8")
```

El primer comando regenera ocho Rd y NAMESPACE, ejecuta `R CMD check` (sin manual ni viñetas), instala el paquete, contrasta oráculos y ejecuta los seis laboratorios. Solo tras esos controles sincroniza la documentación generada y sus entradas del manifiesto. El segundo comando es opcional: genera los gráficos de los laboratorios en RStudio. Para volver a cargar el paquete en otra sesión R: `.libPaths(c(file.path(Sys.getenv("VMAR_BUILD_DIR", "build-vmar"), "Rlib"), .libPaths()))`.

De nuevo en Terminal:

```bash
bash scripts/validar.sh python
bash scripts/validar.sh final
```

Para mantener la validación fuera del proyecto, define `VMAR_BUILD_DIR` con una carpeta de trabajo dedicada. `VMAR_DEPS` señala la carpeta común de dependencias; `VMAR_NUMALG_SOURCE`, `VMAR_GEOALGSPA_SOURCE` y `VMAR_CINESTART_SOURCE` permiten usar nombres locales versionados. Usa las mismas rutas en Terminal y RStudio. El último comando exige recibos válidos de native, Python y R, con identidad de las cuatro bibliotecas instaladas. La aceptación macOS publicada en `evidence/LOCAL_ACCEPTANCE.md` corresponde a la línea base 1.0.0; el candidato 1.1.0 solo podrá aceptarse cuando genere su propio resumen después de superar las tres etapas.

## Primer experimento

```bash
bash scripts/validar.sh example-python
bash scripts/validar.sh labs-python
```

R `integrar_trayectoria()` entrega un `data.frame`; Python `Engine.trajectory()` devuelve un diccionario `columns/rows`. La candidata agrega `integrar_trayectoria_proveedor()` y `Engine.trajectory_provider()` para esfuerzo/carga dependiente de etapa. C permite reutilizar un modelo validado de solo lectura mediante los encabezados de `include/vmar_dindifmbody/`. Las interfaces planas reconstruyen el modelo por llamada. Ejemplo de péndulo conservativo (2 s, RK4, h=0,01 s): energía inicial −7,848 J; la desviación energética máxima observada en 1.0.0 Linux es aproximadamente 3,53×10⁻⁸ J. Es un caso de validación, no una garantía de error universal.

![Trayectorias nativas del péndulo con y sin intervención](docs/figures/pendulum.png)

El proveedor de etapa DMB-H01 consulta el estado de cada etapa y devuelve esfuerzos y cargas para el integrador nativo:

![Diagrama de flujo del proveedor de etapa DMB-H01](docs/figures/dmb-h01-stage-provider.svg)

Los seis [laboratorios completos](examples/labs/README.md), el [cuaderno Jupyter](examples/labs/MP_F5_Final.ipynb), los [consumidores C](examples/installed/CMakeLists.txt), los ejemplos por hito y los oráculos independientes permiten reproducir y estudiar el comportamiento del motor.

## Documentación científica y tecnológica

| Documento | Contenido |
|---|---|
| [Fundamentos científicos](docs/FUNDAMENTOS_CIENTIFICOS.md) | Modelo matemático acumulativo A–F |
| [API/ABI 1.0.0](docs/API_ABI_1.0.0.md) | Contrato aceptado de la línea base |
| [API/ABI 1.1.0 candidata](docs/API_ABI_1.1.0.md) | DMB-H01 y proveedor de etapa |
| [Secuencia de aceptación DMB-H01](docs/ACEPTACION_DMB_H01.md) | Ejecución macOS separada por etapas |
| [Trazabilidad final](docs/TRAZABILIDAD_FINAL.csv) | Requisitos, implementación, evidencia y aceptación |
| [Referencias](docs/REFERENCIAS.md) / [BibTeX](docs/references.bib) | Literatura formal y correspondencia con los operadores |
| [Reproducibilidad](docs/REPRODUCIBILIDAD.md) | Métodos de contraste y límites de inferencia |
| [Alcance y límites](docs/ALCANCE_Y_LIMITES.md) | Perfil certificado y capacidades pendientes |
| [Publicación](docs/PUBLICACION.md) | Lista de control GitHub Desktop y distribución limpia |
| [Historial](CHANGELOG.md) | Evolución de la biblioteca |

## Citar y contribuir

Para trabajos que utilicen la versión aceptada, cite More Valencia, R. A. (2026), *vMAR.DinDifMBody: Multibody dynamics and differential simulation* (v1.0.0), software, licencia MIT. La candidata 1.1.0 no debe citarse como release publicada hasta que complete la aceptación y el autor cree el tag. Use [CITATION.cff](CITATION.cff); no se ha asignado un DOI de software. Cite también la literatura matemática pertinente. Los algoritmos RNEA, CRBA, ABA y RK4 son métodos establecidos; la contribución del proyecto es su implementación integrada, modular y verificable dentro de DSNeuralRNAS.
