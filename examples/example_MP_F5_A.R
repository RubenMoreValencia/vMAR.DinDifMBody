id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
modelo <- vMAR.DinDifMBody::construir_modelo_fisico(
    c(1L,2L), c(-1L,0L), c(0L,1L),
    rbind(c(0,0,0),c(0,0,1)), rbind(c(id,1,1),c(id,1,2)),
    matrix(c(2,1,2,0,-.8,0,.15,0,0,0,.15,0,0,0,.2),nrow=1))
I <- modelo$cuerpos[[2]]$espacial
print(round(I, 6))
referencia <- .2 + 2*.8^2
stopifnot(abs(I[3,3]-referencia) <= 1e-12, modelo$nq == 1L, modelo$nv == 1L)
cat(sprintf("Ejemplo R: Izz=%.12g referencia=%.12g\n", I[3,3], referencia))
