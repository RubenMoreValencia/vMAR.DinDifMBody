args_rnea <- function() {
  id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
  list(marcos=c(1L,2L),padres=c(-1L,0L),tipos=c(0L,1L),ejes=rbind(c(0,0,0),c(0,0,1)),
       home=rbind(c(id,1,1),c(id,1,2)),propiedades=matrix(c(2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2),nrow=1))
}
test_that('gravity and support reaction', {
  r <- do.call(dinamica_inversa,c(args_rnea(),list(q=0,v=0,a=0,gravedad=c(0,-9.81,0))))
  expect_equal(r$tau,15.696,tolerance=1e-12)
  expect_equal(r$reaccion_raiz,c(0,0,15.696,0,19.62,0),tolerance=1e-12)
})
test_that('external torque', {
  r <- do.call(dinamica_inversa,c(args_rnea(),list(q=0,v=0,a=2,externas=rbind(rep(0,6),c(0,0,3,0,0,0)))))
  expect_equal(r$tau,-.04,tolerance=1e-12)
})
test_that('invalid state', {
  expect_error(do.call(dinamica_inversa,c(args_rnea(),list(q=NaN,v=0,a=0))),'status=9')
  expect_error(do.call(dinamica_inversa,c(args_rnea(),list(q=numeric(),v=0,a=0))),'Dimensiones')
})
test_that('fixed root only', {
  r <- dinamica_inversa(1L,-1L,0L,matrix(0,1,3),matrix(c(1,0,0,0,1,0,0,0,1,0,0,0,1,1),1),matrix(0,0,15),numeric(),numeric(),numeric(),externas=matrix(c(0,0,0,0,5,0),1))
  expect_length(r$tau,0); expect_equal(r$reaccion_raiz,c(0,0,0,0,-5,0))
})
