# Referencias científicas y tecnológicas

Las siguientes fuentes sustentan los métodos matemáticos empleados; no se incorpora su código ni se atribuye a este proyecto la invención de los algoritmos clásicos. Los DOI se cotejaron con las fichas editoriales o registros bibliográficos. Para citas formales, utilice también [references.bib](references.bib). Se conserva la separación entre bibliografía científica y dependencia de software.

## Bibliografía científica (APA)

1. Featherstone, R. (1983). The calculation of robot dynamics using articulated-body inertias. *The International Journal of Robotics Research, 2*(1), 13–30. https://doi.org/10.1177/027836498300200102
2. Featherstone, R. (2008). *Rigid body dynamics algorithms*. Springer. https://doi.org/10.1007/978-1-4899-7560-7
3. Walker, M. W., & Orin, D. E. (1982). Efficient dynamic computer simulation of robotic mechanisms. *Journal of Dynamic Systems, Measurement, and Control, 104*(3), 205–211. https://doi.org/10.1115/1.3139699
4. Lynch, K. M., & Park, F. C. (2017). *Modern robotics: Mechanics, planning, and control*. Cambridge University Press. https://doi.org/10.1017/9781316661239
5. Golub, G. H., & Van Loan, C. F. (2013). *Matrix computations* (4th ed.). Johns Hopkins University Press. ISBN 978-1-4214-0794-4. https://doi.org/10.1137/1.9781421407944
6. Hairer, E., Nørsett, S. P., & Wanner, G. (1993). *Solving ordinary differential equations I: Nonstiff problems* (2nd rev. ed.). Springer. https://doi.org/10.1007/978-3-540-78862-1 (edición electrónica 2008).

## Correspondencia entre fuentes y capacidades

| Fuente | Uso científico | Hitos |
|---|---|---|
| Featherstone (2008), cap. 2–7 | Notación espacial, inercia, RNEA, CRBA y ABA | A–D |
| Featherstone (1983) | Inercias de cuerpos articulados y recursión | D |
| Walker y Orin (1982) | Dinámica Newton–Euler y formulación computacional de mecanismos abiertos | B–D |
| Lynch y Park (2017), cap. 3, 5, 8 | Marcos, jacobianos, dinámica y formulación energética | A–E |
| Golub y Van Loan (2013) | Cholesky, QR y resolución de sistemas lineales | D |
| Hairer et al. (1993) | Integración de EDO, convergencia y Runge–Kutta | F |

## Fuentes del ecosistema vMAR

- More Valencia, R. A. (2026). *vMAR.NumAlg* (v1.2.0), software. https://github.com/RubenMoreValencia/vMAR.NumAlg — revisión fijada [`695af3e311f42e9b931d9541d01bc447bd61f5cf`](https://github.com/RubenMoreValencia/vMAR.NumAlg/commit/695af3e311f42e9b931d9541d01bc447bd61f5cf).
- More Valencia, R. A. (2026). *vMAR.GeoAlgSpa* (v1.0.0), software. https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa — revisión fijada [`1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804`](https://github.com/RubenMoreValencia/vMAR.GeoAlgSpa/commit/1c6c574d97b0c5f746fe0dadd7e5fcdbf14c7804).
- More Valencia, R. A. (2026). *vMAR.CinEstArt* (v1.1.0 RDOC), software. https://github.com/RubenMoreValencia/vMAR.CinEstArt — revisión fijada [`4c07f0b546d0c7c5be4f8a5dae610f18017a2290`](https://github.com/RubenMoreValencia/vMAR.CinEstArt/commit/4c07f0b546d0c7c5be4f8a5dae610f18017a2290).
- More Valencia, R. A. (2026). *vMAR* (v0.1.16), copia de código del integrador original suministrado por el investigador. Véase `vendor/vmar-core/` y `docs/vmar-core.sha256`. No se atribuye a esta copia un commit remoto no verificado.
- More Valencia, R. A. (2026). *Plan Maestro vMAR — continuidad MP-F5-A y perfil F5-S*. Documento interno de investigación del proyecto DSNeuralRNAS, 9 de diciembre de 2026. Fuente rectora del alcance y de la secuencia A–F/Final; no se presenta como publicación arbitrada ni se distribuye el documento privado.

La versión 1.0.0 debe citarse mediante `CITATION.cff`. Repositorio público: https://github.com/RubenMoreValencia/vMAR.DinDifMBody. Para citas reproducibles, añadir el commit consultado o la etiqueta de versión cuando se publique. No se ha asignado un DOI de software. Los tres commits de dependencia fueron localizados mediante GitHub en esta revisión; la identidad de las fuentes de compilación se verifica con los locks locales. No se afirma una auditoría remota de todos los archivos ni certificación de tags todavía inexistentes.
