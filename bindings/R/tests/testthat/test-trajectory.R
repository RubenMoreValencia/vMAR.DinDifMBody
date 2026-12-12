args_tray <- function() {
 id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
 list(marcos=c(1L,2L),padres=c(-1L,0L),tipos=c(0L,1L),ejes=rbind(c(0,0,0),c(0,0,1)),
 home=rbind(c(id,1,1),c(id,1,2)),propiedades=matrix(c(2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2),1),
 q=0,v=2,tau=2.96)
}
test_that("field and constant effort trajectory", {
 args <- args_tray();z <- do.call(campo_diferencial,args);expect_equal(z$derivada,c(2,2))
 x <- do.call(integrar_trayectoria,c(args,list(paso=.1,pasos=10L)))
 expect_equal(x$q1[11],3);expect_equal(x$v1[11],4);expect_equal(x$W_articular[11],8.88)
 expect_lt(max(abs(x$balance_trabajo)),1e-12)
})
test_that("intervention and scheduled local wrench", {
 args <- args_tray();args$v <- 0;args$tau <- matrix(c(0,0,2.96,2.96),4,1)
 x <- do.call(integrar_trayectoria,c(args,list(paso=.25,pasos=4L)))
 expect_equal(x$v1[3],0);expect_equal(x$q1[5],.25);expect_equal(x$v1[5],1)
 args$tau <- 0;args$externas <- array(0,c(2,6,4));args$externas[2,3,3:4] <- 2.96
 x <- do.call(integrar_trayectoria,c(args,list(paso=.25,pasos=4L)))
 expect_equal(x$q1[5],.25);expect_equal(x$W_externa[5],.74)
})
test_that("singularity stops trajectory", {
 args <- args_tray();args$propiedades <- matrix(c(2,1,2,rep(0,12)),1);args$tau <- 0
 expect_null(do.call(campo_diferencial,args)$derivada)
 expect_error(do.call(integrar_trayectoria,c(args,list(pasos=1L))),"status=10")
})
test_that("stage provider receives feedback at RK4 stages", {
 args <- args_tray();args$tau <- NULL;seen <- 0L
 proveedor <- function(t,q,v) {seen <<- seen+1L;list(tau=2.96-.1*q-.05*v,externas=NULL)}
 x <- do.call(integrar_trayectoria_proveedor,c(args,list(proveedor=proveedor,paso=.1,pasos=1L)))
 expect_equal(seen,6L);expect_equal(attr(x,"provider_calls"),6)
 expect_gt(x$v1[2],2);expect_gt(x$q1[2],.2)
 expect_error(do.call(integrar_trayectoria_proveedor,c(args,list(proveedor=function(...) stop("provider stopped"),pasos=1L))),"provider_calls=1")
 expect_error(do.call(integrar_trayectoria_proveedor,c(args,list(proveedor=function(...) list(tau=NaN,externas=NULL),pasos=1L))),"status=9")
})
