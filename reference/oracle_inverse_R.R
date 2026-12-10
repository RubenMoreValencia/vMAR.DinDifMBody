# Independent closed-form planar RR/RP Lagrange oracle, base R.
set.seed(5031)
pose <- function(to,fr,x=0) c(1,0,0,0,1,0,0,0,1,x,0,0,to,fr)
prop <- function(f,m,d,J) c(f,1,m,d,0,0,J,0,0,0,J,0,0,0,J)
max_abs <- max_scaled <- 0
entries <- 0L
for (caso in seq_len(300L)) {
    m <- runif(2,.3,5); d <- runif(3,.1,2); J <- runif(2,.03,1)
    q <- runif(2,-2,2); v <- runif(2,-2,2); a <- runif(2,-2,2); g <- runif(1,0,12)
    L <- d[3]; d1 <- d[1]; d2 <- d[2]; m1 <- m[1]; m2 <- m[2]
    if (caso %% 2L == 0L) {
        tipo <- 1L; eje <- c(0,0,1); co <- cos(q[2]); si <- sin(q[2])
        A <- sum(J)+m1*d1^2+m2*(L^2+d2^2+2*L*d2*co)
        B <- J[2]+m2*(d2^2+L*d2*co); D <- J[2]+m2*d2^2
        G <- m2*d2*g*cos(sum(q))
        ref <- c(A*a[1]+B*a[2]-m2*L*d2*si*(2*v[1]*v[2]+v[2]^2)+(m1*d1+m2*L)*g*cos(q[1])+G,
                 B*a[1]+D*a[2]+m2*L*d2*si*v[1]^2+G)
    } else {
        tipo <- 2L; eje <- c(1,0,0); radio <- L+q[2]+d2
        ref <- c((sum(J)+m1*d1^2+m2*radio^2)*a[1]+2*m2*radio*v[1]*v[2]+(m1*d1+m2*radio)*g*cos(q[1]),
                 m2*(a[2]-radio*v[1]^2+g*sin(q[1])))
    }
    got <- vMAR.DinDifMBody::dinamica_inversa(c(1L,2L,3L),c(-1L,0L,1L),c(0L,1L,tipo),
        rbind(c(0,0,0),c(0,0,1),eje),rbind(pose(1,1),pose(1,2),pose(2,3,L)),
        rbind(prop(2,m1,d1,J[1]),prop(3,m2,d2,J[2])),q,v,a,c(0,-g,0))$tau
    err <- abs(got-ref); scaled <- err/pmax(1,abs(ref))
    stopifnot(all(is.finite(got)),all(scaled<=2e-11))
    max_abs <- max(max_abs,err); max_scaled <- max(max_scaled,scaled); entries <- entries+2L
}
cat(sprintf('RNEA R: cases=300 entries=%d max_abs=%.17g max_scaled=%.17g\n',entries,max_abs,max_scaled))
