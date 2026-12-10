# vMAR.DinDifMBody 1.0.0

**Dinámica diferencial de sistemas multicuerpo articulados · Filosofía DSNeuralRNAS**  
Rubén Alexander More Valencia · 2026 · MIT

Motor científico nativo C23 para representar, evaluar y simular árboles de cuerpos rígidos de raíz fija. Integra la representación física, la dinámica inversa y directa, los operadores de masa y sesgo, la evaluación energética y la evolución temporal. R y Python son interfaces de consumo; no sustituyen el cálculo nativo.

**Estado:** versión 1.0.0 con aceptación técnica local completada en macOS (Darwin x86_64), según el [resumen de aceptación](evidence/LOCAL_ACCEPTANCE.md), y validación nativa/Python en Linux. El código fuente está disponible en el [repositorio público](https://github.com/RubenMoreValencia/vMAR.DinDifMBody). La aceptación del software y su publicación como release etiquetada son actos distintos; consulte [estado y evidencias](evidence/STATUS.md) y [releases](https://github.com/RubenMoreValencia/vMAR.DinDifMBody/releases). [English README](README.en.md).

En este proyecto, **diferencial** se refiere a la formulación de ecuaciones diferenciales ordinarias (EDO) y a la integración temporal de sistemas multicuerpo. No significa diferenciación automática ni una implementación de *differentiable physics*: no se ofrecen JVP, VJP ni gradientes automáticos de la trayectoria.

## Alcance y arquitectura

| Capa | Responsabilidad |
|---|---|
| [vMAR.NumAlg](https://github.com/RubenMoreValencia/vMAR.NumAlg) | Álgebra numérica y factorizaciones |
| [vMAR.GeoAlgSpa](https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa) | Geometría, transformación dual y álgebra espacial |
| [vMAR.CinEstArt](https://github.com/RubenMoreValencia/vMAR.CinEstArt) | Topología y cinemática de segundo orden |
| DinDifMBody | Inercias, RNEA, CRBA, ABA, energía, campo diferencial y trayectorias |
| vMAR 0.1.16 | `vmar_step`, Euler explícito y RK4; copia privada con huellas verificables |

Árbol acíclico de raíz fija, 1–256 cuerpos, hasta 255 coordenadas escalares, articulaciones fijas/revolutas/prismáticas, nq=nv, SI, convención angular–lineal. Gravedad uniforme en mundo y cargas locales en el origen de cada cuerpo. No incluye contacto, lazos cerrados, raíz flotante, DAE, integración adaptativa ni control por realimentación. Se distingue la validez física de la solución dinámica única. Consulte [fundamentos](docs/FUNDAMENTOS_CIENTIFICOS.md), [API/ABI](docs/API_ABI_1.0.0.md) y [límites](docs/ALCANCE_Y_LIMITES.md).

## Instalación y reproducción

Requisitos: macOS o Linux, Clang/AppleClang con soporte C23, CMake con soporte `C_STANDARD 23` (se recomienda 3.31 o posterior), Git si se usan checkouts, Python ≥3.10. El flujo reproducido utiliza Clang en Linux y AppleClang en macOS. GCC no forma parte de la matriz de aceptación de 1.0.0; su compatibilidad no se certifica y no se afirma que sea imposible compilar con él. El ejecutor selecciona `CC=clang` por defecto (o respeta un `CC` explícito); se recomienda el compilador validado. Para R se requieren R y los paquetes `roxygen2` y `testthat`. Para gráficos Python, Matplotlib es opcional. No se requieren NumPy, SciPy, BLAS o un motor dinámico externo como dependencia de ejecución de DinDifMBody.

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

`SHA256SUMS` es el único manifiesto general vigente de la distribución. Los manifiestos auxiliares `SHA256SUMS_CLION` y `SHA256SUMS_R_HF1`–`HF3`, si permanecen en el árbol, corresponden a continuidad histórica de MP-F5-A y no se utilizan para validar 1.0.0. Véase [política de integridad](docs/PUBLICACION.md#3-integridad-y-archivos-históricos).

En RStudio, con una sesión nueva y el directorio de trabajo en esta misma raíz:

```r
source("reference/run_in_RStudio.R", encoding = "UTF-8")
source("examples/labs/run_labs.R", encoding = "UTF-8")
```

El primer comando regenera siete Rd y NAMESPACE, ejecuta `R CMD check` (sin manual ni viñetas), instala R, contrasta oráculos y ejecuta los seis laboratorios. Solo tras esos controles sincroniza los archivos de ayuda generados y actualiza sus entradas del manifiesto. El segundo comando es opcional: genera los gráficos de los laboratorios en RStudio. Para volver a cargar el paquete en otra sesión R: `.libPaths(c(file.path(getwd(), "build-vmar", "Rlib"), .libPaths()))`.

De nuevo en Terminal:

```bash
bash scripts/validar.sh python
bash scripts/validar.sh final
```

Se reutilizan dependencias y entornos locales cuando sus controles son satisfactorios. En una actualización desde candidatos A–F, la etapa nativa conserva los archivos históricos conocidos en `build-vmar/attempts/publication-legacy-*` para no incorporarlos al nuevo árbol público. En una instalación nueva puede requerirse acceso a pip para preparar las herramientas de empaquetado y pytest. El último comando exige recibos válidos de las tres etapas, con identidad de las cuatro bibliotecas instaladas. El código original del integrador se compila privadamente, no instala una quinta biblioteca. Registros y compilaciones en `build-vmar/`, excluido de Git. El archivo [evidence/LOCAL_ACCEPTANCE.md](evidence/LOCAL_ACCEPTANCE.md) contiene el resumen de aceptación macOS de 1.0.0. Una nueva reproducción local genera su propio resumen tras consolidar los recibos; no publica las rutas privadas de ejecución.

## Primer experimento

```bash
bash scripts/validar.sh example-python
bash scripts/validar.sh labs-python
```

R `integrar_trayectoria()` entrega un `data.frame`; Python `Engine.trajectory()` devuelve un diccionario `columns/rows`. C permite reutilizar un modelo validado de solo lectura mediante los encabezados de `include/vmar_dindifmbody/`. Las interfaces planas reconstruyen el modelo por llamada. Ejemplo de péndulo conservativo (2 s, RK4, h=0,01 s): energía inicial −7,848 J; la desviación energética máxima observada en 1.0.0 Linux es aproximadamente 3,53×10⁻⁸ J. Es un caso de validación, no una garantía de error universal.

![Trayectorias nativas del péndulo con y sin intervención](docs/figures/pendulum.png)

Los seis [laboratorios completos](examples/labs/README.md), el [cuaderno Jupyter](examples/labs/MP_F5_Final.ipynb), los [consumidores C](examples/installed/CMakeLists.txt), los ejemplos por hito y los oráculos independientes permiten reproducir y estudiar el comportamiento del motor.

## Documentación científica y tecnológica

| Documento | Contenido |
|---|---|
| [Fundamentos científicos](docs/FUNDAMENTOS_CIENTIFICOS.md) | Modelo matemático acumulativo A–F |
| [API/ABI 1.0.0](docs/API_ABI_1.0.0.md) | Convenciones, funciones, diagnósticos y transporte |
| [Trazabilidad final](docs/TRAZABILIDAD_FINAL.csv) | Requisitos, implementación, evidencia y aceptación |
| [Referencias](docs/REFERENCIAS.md) / [BibTeX](docs/references.bib) | Literatura formal y correspondencia con los operadores |
| [Reproducibilidad](docs/REPRODUCIBILIDAD.md) | Métodos de contraste y límites de inferencia |
| [Alcance y límites](docs/ALCANCE_Y_LIMITES.md) | Perfil certificado y capacidades pendientes |
| [Publicación](docs/PUBLICACION.md) | Lista de control GitHub Desktop y distribución limpia |
| [Historial](CHANGELOG.md) | Evolución de la biblioteca |

## Citar y contribuir

Para trabajos que utilicen este software, cite More Valencia, R. A. (2026), *vMAR.DinDifMBody: Multibody dynamics and differential simulation* (v1.0.0), software, licencia MIT. Use [CITATION.cff](CITATION.cff); no se ha asignado un DOI de software. Para una cita reproducible, utilice el commit consultado o el tag cuando el autor lo publique. Cite también la literatura matemática pertinente. Los algoritmos RNEA, CRBA, ABA y RK4 son métodos establecidos; la contribución del proyecto es su implementación integrada, modular y verificable dentro de DSNeuralRNAS.
