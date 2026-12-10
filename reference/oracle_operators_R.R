# Independent base-R planar analytical mass/bias/load reference.
set.seed(5041)
pose <- function(to,fr,x=0) c(1,0,0,0,1,0,0,0,1,x,0,0,to,fr)
prop <- function(f,m,d,J) c(f,1,m,d,0,0,J,0,0,0,J,0,0,0,J)
max_abs <- max_scaled <- 0
entries <- 0L
for (caso in seq_len(300L)) {
    m <- runif(2,.3,5); d <- runif(3,.1,2); J <- runif(2,.03,1)
    q <- runif(2,-2,2); v <- runif(2,-2,2); a <- runif(2,-2,2); g <- runif(1,0,12)
    carga <- runif(4,-3,3); n1 <- carga[1]; n2 <- carga[2]; fx <- carga[3]; fy <- carga[4]
    L <- d[3]; d1 <- d[1]; d2 <- d[2]; m1 <- m[1]; m2 <- m[2]
    if (caso %% 2L == 0L) {
        tipo <- 1L; eje <- c(0,0,1); co <- cos(q[2]); si <- sin(q[2])
        A <- sum(J)+m1*d1^2+m2*(L^2+d2^2+2*L*d2*co)
        B <- J[2]+m2*(d2^2+L*d2*co); D <- J[2]+m2*d2^2
        b <- c(-m2*L*d2*si*(2*v[1]*v[2]+v[2]^2),m2*L*d2*si*v[1]^2)
        G2 <- m2*d2*g*cos(sum(q)); G <- c((m1*d1+m2*L)*g*cos(q[1])+G2,G2)
        ex <- c(n1+n2+L*(sin(q[2])*fx+cos(q[2])*fy),n2)
    } else {
        tipo <- 2L; eje <- c(1,0,0); radio <- L+q[2]+d2
        A <- sum(J)+m1*d1^2+m2*radio^2; B <- 0; D <- m2
        b <- c(2*m2*radio*v[1]*v[2],-m2*radio*v[1]^2)
        G <- c((m1*d1+m2*radio)*g*cos(q[1]),m2*g*sin(q[1]))
        ex <- c(n1+n2+(L+q[2])*fy,fx)
    }
    ref <- c(A,B,B,D,b,G,b+G,ex)
    args <- list(marcos=c(1L,2L,3L),padres=c(-1L,0L,1L),tipos=c(0L,1L,tipo),
        ejes=rbind(c(0,0,0),c(0,0,1),eje),home=rbind(pose(1,1),pose(1,2),pose(2,3,L)),
        propiedades=rbind(prop(2,m1,d1,J[1]),prop(3,m2,d2,J[2])),q=q,v=v,gravedad=c(0,-g,0),
        externas=rbind(rep(0,6),c(0,0,n1,0,0,0),c(0,0,n2,fx,fy,0)))
    for (metodo in c("crba","rnea")) {
        z <- do.call(vMAR.DinDifMBody::operadores_dinamicos,c(args,list(metodo=metodo)))
        got <- c(as.vector(t(z$M)),z$b,z$G,z$h,z$externas_generalizadas)
        err <- abs(got-ref); scaled <- err/pmax(1,abs(ref))
        stopifnot(length(got)==12L,all(is.finite(got)),all(scaled<=2e-11),min(eigen(z$M,symmetric=TRUE,only.values=TRUE)$values)>0)
        max_abs <- max(max_abs,err); max_scaled <- max(max_scaled,scaled); entries <- entries+12L
    }
    z <- do.call(vMAR.DinDifMBody::operadores_dinamicos,args)
    got <- as.vector(z$M %*% a)+z$h-z$externas_generalizadas
    ref <- do.call(vMAR.DinDifMBody::dinamica_inversa,c(args,list(a=a)))$tau
    err <- abs(got-ref); scaled <- err/pmax(1,abs(ref))
    stopifnot(all(is.finite(got)),all(scaled<=2e-11))
    max_abs <- max(max_abs,err); max_scaled <- max(max_scaled,scaled); entries <- entries+2L
}
cat(sprintf('MASS planar R: cases=300 entries=%d max_abs=%.17g max_scaled=%.17g\n',entries,max_abs,max_scaled))
