argumentos_energia <- function() {
  id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
  list(marcos=c(1L,2L),padres=c(-1L,0L),tipos=c(0L,1L),ejes=rbind(c(0,0,0),c(0,0,1)),
       home=rbind(c(id,1,1),c(id,1,2)),propiedades=matrix(c(2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2),nrow=1),
       q=0,v=2,a=2,tau=15.656,gravedad=c(0,-9.81,0),externas=rbind(rep(0,6),c(0,0,3,0,0,0)))
}
test_that("energy, rates and applied power", {
  z <- do.call(energia_dinamica,argumentos_energia())
  expect_equal(unlist(z,use.names=FALSE),c(2.96,2.96,0,2.96,5.92,31.392,37.312,31.312,6,-31.392,0,0,0),tolerance=1e-12)
})
test_that("off dynamics and singular states", {
  args <- argumentos_energia(); args$tau <- 19.656
  z <- do.call(energia_dinamica,args);expect_equal(z$balance,-8);expect_gt(z$balance_escalado,.1)
  args$propiedades <- matrix(c(2,1,2,rep(0,12)),1); args$tau <- 0;args$externas <- NULL
  z <- do.call(energia_dinamica,args);expect_equal(z$T,0);expect_equal(z$balance,0)
  args$a <- NaN;expect_error(do.call(energia_dinamica,args),"status=9")
})
