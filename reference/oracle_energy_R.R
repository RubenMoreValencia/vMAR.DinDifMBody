# Independent base-R planar analytical energy reference.
set.seed(5061)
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
        Ad <- -2*m2*L*d2*si*v[2]; Bd <- Ad/2
        V <- (m1*d1+m2*L)*g*sin(q[1])+m2*d2*g*sin(sum(q))
        b <- c(-m2*L*d2*si*(2*v[1]*v[2]+v[2]^2),m2*L*d2*si*v[1]^2)
        G2 <- m2*d2*g*cos(sum(q)); G <- c((m1*d1+m2*L)*g*cos(q[1])+G2,G2)
        ex <- c(n1+n2+L*(sin(q[2])*fx+cos(q[2])*fy),n2)
    } else {
        tipo <- 2L; eje <- c(1,0,0); radio <- L+q[2]+d2
        A <- sum(J)+m1*d1^2+m2*radio^2; B <- 0; D <- m2
        Ad <- 2*m2*radio*v[2]; Bd <- 0
        V <- (m1*d1+m2*radio)*g*sin(q[1])
        b <- c(2*m2*radio*v[1]*v[2],-m2*radio*v[1]^2)
        G <- c((m1*d1+m2*radio)*g*cos(q[1]),m2*g*sin(q[1]))
        ex <- c(n1+n2+(L+q[2])*fy,fx)
    }
    ref <- c(A,B,B,D,b,G,b+G,ex)
    args <- list(marcos=c(1L,2L,3L),padres=c(-1L,0L,1L),tipos=c(0L,1L,tipo),
        ejes=rbind(c(0,0,0),c(0,0,1),eje),home=rbind(pose(1,1),pose(1,2),pose(2,3,L)),
        propiedades=rbind(prop(2,m1,d1,J[1]),prop(3,m2,d2,J[2])),q=q,v=v,gravedad=c(0,-g,0),
        externas=rbind(rep(0,6),c(0,0,n1,0,0,0),c(0,0,n2,fx,fy,0)))
    tau <- as.vector(matrix(c(A,B,B,D),2,byrow=TRUE) %*% a)+b+G-ex
    if(caso %% 3L == 0L) tau[1] <- tau[1]+1.7
    T <- .5*(A*v[1]^2+2*B*v[1]*v[2]+D*v[2]^2)
    dT <- sum(v*as.vector(matrix(c(A,B,B,D),2,byrow=TRUE)%*%a))+.5*Ad*v[1]^2+Bd*v[1]*v[2]
    dV <- sum(G*v); pe <- sum(ex*v); pj <- sum(tau*v); r <- dT+dV-pj-pe
    ref <- c(T,T,V,T+V,dT,dV,dT+dV,pj,pe,-dV,r,abs(r)/max(1,abs(dT),abs(dV),abs(pj),abs(pe)),0)
    z <- unlist(do.call(vMAR.DinDifMBody::energia_dinamica,c(args,list(a=a,tau=tau))),use.names=FALSE)
    stopifnot(length(z)==13L,all(is.finite(z)))
    err <- abs(z-ref); scaled <- err/pmax(1,abs(ref))
    stopifnot(all(scaled<=2e-10))
    max_abs <- max(max_abs,err); max_scaled <- max(max_scaled,scaled); entries <- entries+13L
}
cat(sprintf('ENERGY planar R: cases=300 entries=%d max_abs=%.17g max_scaled=%.17g\n',entries,max_abs,max_scaled))
