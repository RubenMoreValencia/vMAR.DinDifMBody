# vMAR.DinDifMBody 1.0.0

**Dinámica diferencial de sistemas multicuerpo articulados · Filosofía DSNeuralRNAS**  
Rubén Alexander More Valencia · 2026 · MIT

Motor científico nativo C23 para representar, evaluar y simular árboles de cuerpos rígidos de raíz fija. Integra la representación física, la dinámica inversa y directa, los operadores de masa y sesgo, la evaluación energética y la evolución temporal. R y Python son interfaces de consumo; no sustituyen el cálculo nativo.

**Estado:** distribución 1.0.0 para aceptación final local previa a publicación. Véase [evidencias y estado](evidence/STATUS.md). La versión 0.7.0 fue aceptada a partir de los registros macOS comunicados por el investigador; 1.0.0 conserva sus capacidades y exige nuevos recibos de versión. [English README](README.en.md).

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

Requisitos: macOS o Linux, Clang/AppleClang con soporte C23, CMake con soporte `C_STANDARD 23` (se recomienda 3.31 o posterior), Git si se usan checkouts, Python ≥3.10. Para R se requieren R y los paquetes `roxygen2` y `testthat`. Para gráficos Python, Matplotlib es opcional. No se requieren NumPy, SciPy, BLAS o un motor dinámico externo como dependencia de ejecución de DinDifMBody.

Los tres repositorios de dependencia deben estar junto a `vMAR.DinDifMBody`, o en el directorio indicado por `VMAR_DEPS`. Las revisiones declaradas están en [dependencies.lock](docs/dependencies.lock); las fuentes de compilación se comprueban mediante SHA-256. Si ya tienes los repositorios, no vuelvas a clonarlos. Para un usuario nuevo, desde un directorio común, obtener las tres dependencias:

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

Se reutilizan dependencias y entornos locales cuando sus controles son satisfactorios. En una actualización desde candidatos A–F, la etapa nativa conserva los archivos históricos conocidos en `build-vmar/attempts/publication-legacy-*` para no incorporarlos al nuevo árbol público. En una instalación nueva puede requerirse acceso a pip para preparar las herramientas de empaquetado y pytest. El último comando exige recibos válidos de las tres etapas, con identidad de las cuatro bibliotecas instaladas. El código original del integrador se compila privadamente, no instala una quinta biblioteca. Registros y compilaciones en `build-vmar/`, excluido de Git. El archivo `evidence/LOCAL_ACCEPTANCE.md`, si existe, se genera tras la consolidación local y contiene un resumen publicable, no una copia de las rutas privadas de ejecución.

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

Para trabajos que utilicen este software, cite More Valencia, R. A. (2026), *vMAR.DinDifMBody: Multibody dynamics and differential simulation* (v1.0.0), software, licencia MIT. Use [CITATION.cff](CITATION.cff); no se ha asignado un DOI de software ni se afirma publicación antes del acto del autor. Cite también la literatura matemática pertinente. Los algoritmos RNEA, CRBA, ABA y RK4 son métodos establecidos; la contribución del proyecto es su implementación integrada, modular y verificable dentro de DSNeuralRNAS.
