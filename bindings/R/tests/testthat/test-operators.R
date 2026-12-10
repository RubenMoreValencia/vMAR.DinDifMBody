argumentos_masa <- function() {
  id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
  list(marcos=c(1L,2L),padres=c(-1L,0L),tipos=c(0L,1L),ejes=rbind(c(0,0,0),c(0,0,1)),
       home=rbind(c(id,1,1),c(id,1,2)),propiedades=matrix(c(2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2),nrow=1),q=0,v=0,gravedad=c(0,-9.81,0))
}
test_that("mass and bias for both methods", {
  args <- argumentos_masa()
  for (metodo in c("crba","rnea")) {
    z <- do.call(operadores_dinamicos,c(args,list(metodo=metodo)))
    expect_equal(z$M,matrix(1.48,1)); expect_equal(z$G,15.696); expect_equal(z$h,15.696); expect_equal(z$b,0)
  }
})
test_that("external load and reconstruction", {
  args <- argumentos_masa();args$externas <- rbind(rep(0,6),c(0,0,3,0,0,0))
  z <- do.call(operadores_dinamicos,args)
  expect_equal(z$externas_generalizadas,3)
  expect_equal(as.vector(z$M %*% 2)+z$h-z$externas_generalizadas,do.call(dinamica_inversa,c(args,list(a=2)))$tau)
})
test_that("singular and zero coordinate models", {
  args <- argumentos_masa();args$propiedades <- matrix(c(2,1,2,rep(0,12)),nrow=1)
  for (metodo in c("crba","rnea")) expect_equal(do.call(operadores_dinamicos,c(args,list(metodo=metodo)))$M,matrix(0,1))
  id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
  z <- operadores_dinamicos(1L,-1L,0L,matrix(0,1,3),matrix(c(id,1,1),1),matrix(0,0,15),numeric(),numeric())
  expect_equal(dim(z$M),c(0L,0L));expect_length(z$h,0)
})
test_that("invalid state and method", {
  args <- argumentos_masa();args$q <- NaN
  expect_error(do.call(operadores_dinamicos,args),"status=9")
  expect_error(do.call(operadores_dinamicos,c(args,list(metodo="unknown"))))
})
