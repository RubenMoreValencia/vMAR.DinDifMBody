# Independent base-R planar RR/RP and classical RK4 reference.
set.seed(5072)
pose <- function(to,fr,x=0) c(1,0,0,0,1,0,0,0,1,x,0,0,to,fr)
prop <- function(f,m,d,J) c(f,1,m,d,0,0,J,0,0,0,J,0,0,0,J)
rk4 <- function(f,x,h) {
  k1 <- f(x);k2 <- f(x+h*k1/2);k3 <- f(x+h*k2/2);k4 <- f(x+h*k3)
  x+h*(k1+2*k2+2*k3+k4)/6
}
max_abs <- max_scaled <- 0;entries <- 0L
for (caso in seq_len(30L)) {
  m <- runif(2,.5,3);d <- runif(3,.3,1.2);J <- runif(2,.15,.8)
  g <- runif(1,0,10);q <- runif(2,-1,1);v <- runif(2,-1,1)
  m1 <- m[1];m2 <- m[2];d1 <- d[1];d2 <- d[2];L <- d[3]
  tipo <- if(caso %% 2L==0L) 1L else 2L;eje <- if(tipo==1L) c(0,0,1) else c(1,0,0)
  tau <- matrix(runif(20,-2,2),10,2); cargas <- matrix(runif(40,-1,1),10,4)
  ext <- array(0,c(3,6,10))
  for(i in seq_len(10L)) {ext[2,3,i] <- cargas[i,1];ext[3,c(3,4,5),i] <- cargas[i,2:4]}
  f <- function(x,tau,carga) {
    q1 <- x[1];q2 <- x[2];v1 <- x[3];v2 <- x[4]
    n1 <- carga[1];n2 <- carga[2];fx <- carga[3];fy <- carga[4]
    if(tipo==1L) {
      A <- sum(J)+m1*d1^2+m2*(L^2+d2^2+2*L*d2*cos(q2));B <- J[2]+m2*(d2^2+L*d2*cos(q2));D <- J[2]+m2*d2^2
      b <- c(-m2*L*d2*sin(q2)*(2*v1*v2+v2^2),m2*L*d2*sin(q2)*v1^2)
      G2 <- m2*d2*g*cos(q1+q2);G <- c((m1*d1+m2*L)*g*cos(q1)+G2,G2)
      ex <- c(n1+n2+L*(sin(q2)*fx+cos(q2)*fy),n2)
    } else {
      radio <- L+q2+d2;A <- sum(J)+m1*d1^2+m2*radio^2;B <- 0;D <- m2
      b <- c(2*m2*radio*v1*v2,-m2*radio*v1^2);G <- c((m1*d1+m2*radio)*g*cos(q1),m2*g*sin(q1))
      ex <- c(n1+n2+(L+q2)*fy,fx)
    }
    r <- tau+ex-b-G;det <- A*D-B^2
    c(v1,v2,(D*r[1]-B*r[2])/det,(A*r[2]-B*r[1])/det,sum(tau*x[3:4]),sum(ex*x[3:4]))
  }
  ref <- matrix(0,11,6);ref[1,] <- c(q,v,0,0)
  for(i in seq_len(10L)) ref[i+1,] <- rk4(function(x) f(x,tau[i,],cargas[i,]),ref[i,],.01)
  args <- list(marcos=c(1L,2L,3L),padres=c(-1L,0L,1L),tipos=c(0L,1L,tipo),
    ejes=rbind(c(0,0,0),c(0,0,1),eje),home=rbind(pose(1,1),pose(1,2),pose(2,3,L)),
    propiedades=rbind(prop(2,m1,d1,J[1]),prop(3,m2,d2,J[2])),q=q,v=v,tau=tau,
    gravedad=c(0,-g,0),externas=ext,paso=.01,pasos=10L)
  for(metodo in c("aba","crba")) {
    z <- do.call(vMAR.DinDifMBody::integrar_trayectoria,c(args,list(metodo=metodo)))
    err <- abs(as.matrix(z[,c("q1","q2","v1","v2","W_articular","W_externa")])-ref)
    sc <- err/pmax(1,abs(ref));stopifnot(all(is.finite(sc)),all(sc<=2e-10))
    max_abs <- max(max_abs,err);max_scaled <- max(max_scaled,sc);entries <- entries+length(sc)
  }
}
cat(sprintf('TRAJECTORY planar R: cases=30 entries=%d max_abs=%.17g max_scaled=%.17g\n',entries,max_abs,max_scaled))
