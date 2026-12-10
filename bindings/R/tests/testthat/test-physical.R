modelo <- function(p) {
 id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
 vMAR.DinDifMBody::construir_modelo_fisico(c(1L,2L),c(-1L,0L),c(0L,1L),
    rbind(c(0,0,0),c(0,0,1)),rbind(c(id,1,1),c(id,1,2)),p)
}
test_that("péndulo y raíz geométrica", {
 x <- modelo(matrix(c(2,1,2,0,-.8,0,.15,0,0,0,.15,0,0,0,.2),nrow=1))
 expect_equal(x$cuerpos[[2]]$espacial[3,3],1.48,tolerance=1e-12)
 expect_false(x$cuerpos[[1]]$presente)
 expect_equal(x$nq,1L)
})
test_that("rechaza masa y ausencia de asociación", {
 expect_error(modelo(matrix(c(2,1,-2,rep(0,12)),nrow=1)),"status=5")
 expect_error(modelo(matrix(numeric(),0,15)),"status=4")
})
