# MP-F5-C: analytical pendulum and two-joint parameter experiment.
library(vMAR.DinDifMBody)
id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
args <- list(marcos=c(1L,2L),padres=c(-1L,0L),tipos=c(0L,1L),
   ejes=rbind(c(0,0,0),c(0,0,1)),home=rbind(c(id,1,1),c(id,1,2)),
   propiedades=matrix(c(2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2),nrow=1),
   q=0,v=0,gravedad=c(0,-9.81,0),externas=rbind(rep(0,6),c(0,0,3,0,0,0)))
operadores <- do.call(operadores_dinamicos,c(args,list(metodo="crba")))
referencia <- do.call(operadores_dinamicos,c(args,list(metodo="rnea")))
tau <- as.vector(operadores$M %*% 2)+operadores$h-operadores$externas_generalizadas
print(operadores);print(tau)
stopifnot(max(abs(operadores$M-referencia$M))<1e-12,abs(tau-15.656)<1e-12)
cat(sprintf("MASS example: M=%.6f G=%.6f external=%.6f reconstructed_tau=%.6f\n",operadores$M[1,1],operadores$G,operadores$externas_generalizadas,tau))
# RR: sample mass matrix and smallest eigenvalue as q2 changes. R is reference only.
pose <- function(to,fr,x=0) c(1,0,0,0,1,0,0,0,1,x,0,0,to,fr)
prop <- function(f,m,d,J) c(f,1,m,d,0,0,J,0,0,0,J,0,0,0,J)
rr <- list(marcos=c(1L,2L,3L),padres=c(-1L,0L,1L),tipos=c(0L,1L,1L),
   ejes=rbind(c(0,0,0),c(0,0,1),c(0,0,1)),home=rbind(pose(1,1),pose(1,2),pose(2,3,.8)),
   propiedades=rbind(prop(2,2,.4,.2),prop(3,1.5,.3,.1)),v=c(0,0))
angulos <- seq(0,pi,length.out=181)
curva <- do.call(rbind,lapply(angulos,function(q2){
  z <- do.call(operadores_dinamicos,c(rr,list(q=c(0,q2))))$M
  c(M11=z[1,1],M12=z[1,2],M22=z[2,2],lambda_min=min(eigen(z,symmetric=TRUE,only.values=TRUE)$values))
}))
stopifnot(all(curva[,4]>0))
matplot(angulos*180/pi,curva[,1:3],type="l",lty=1,lwd=2,col=c("#2563eb","#0d9488","#d97706"),xlab="q2 (grados)",ylab="Inercia generalizada (kg m^2)",main="MP-F5-C: matriz de masa RR")
legend("topright",legend=c("M11","M12 = M21","M22"),col=c("#2563eb","#0d9488","#d97706"),lty=1,lwd=2,bty="n")
cat(sprintf("RR: lambda_min minima=%.9g\n",min(curva[,4])))
