argumentos_directa <- function() {
  id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
  list(marcos=c(1L,2L),padres=c(-1L,0L),tipos=c(0L,1L),ejes=rbind(c(0,0,0),c(0,0,1)),
       home=rbind(c(id,1,1),c(id,1,2)),propiedades=matrix(c(2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2),nrow=1),q=0,v=0,gravedad=c(0,-9.81,0))
}
test_that("forward with loads, both methods", {
  args <- argumentos_directa(); args$externas <- rbind(rep(0,6),c(0,0,3,0,0,0))
  for (metodo in c("aba","crba")) {
    z <- do.call(dinamica_directa,c(args,list(tau=15.656,metodo=metodo)))
    expect_equal(z$a,2); expect_equal(z$solucion,"unica"); expect_equal(z$rango,1L)
    expect_lte(z$residuo,2e-10)
  }
})
test_that("singular compatible and incompatible", {
  args <- argumentos_directa();args$propiedades <- matrix(c(2,1,2,rep(0,12)),1)
  for (metodo in c("aba","crba")) {
    z <- do.call(dinamica_directa,c(args,list(tau=0,metodo=metodo)))
    expect_null(z$a); expect_equal(z$solucion,"no_unica"); expect_equal(z$rango,0L)
    z <- do.call(dinamica_directa,c(args,list(tau=1,metodo=metodo)))
    expect_null(z$a); expect_equal(z$solucion,"incompatible")
  }
})
test_that("zero coordinate and round trip", {
  id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
  z <- dinamica_directa(1L,-1L,0L,matrix(0,1,3),matrix(c(id,1,1),1),matrix(0,0,15),numeric(),numeric(),numeric())
  expect_equal(z$a,numeric());expect_equal(z$solucion,"unica");expect_equal(z$rango,0L)
  args <- argumentos_directa();args$q <- .4;args$v <- .8
  t <- do.call(dinamica_inversa,c(args,list(a=-.3)))$tau
  expect_equal(do.call(dinamica_directa,c(args,list(tau=t)))$a,-.3)
  expect_error(do.call(dinamica_directa,c(args,list(tau=NaN))),"status=9")
})
