# MP-F5-B: native inverse dynamics, then gravity/inertial decomposition.
id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
datos <- list(marcos=c(1L,2L),padres=c(-1L,0L),tipos=c(0L,1L),
    ejes=rbind(c(0,0,0),c(0,0,1)),home=rbind(c(id,1,1),c(id,1,2)),
    propiedades=matrix(c(2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2),nrow=1))
evaluar <- function(q,v=0,a=0,g=c(0,-9.81,0),externas=NULL) {
    do.call(vMAR.DinDifMBody::dinamica_inversa,c(datos,list(q=q,v=v,a=a,gravedad=g,externas=externas)))
}
resultado <- evaluar(q=0,a=2)
print(resultado)
stopifnot(abs(resultado$tau-18.656)<1e-12)
# Parametric sweep of angle: numerical engine versus analytical solution.
angulos <- seq(-pi,pi,length.out=181)
tau <- vapply(angulos,function(q)evaluar(q,a=2)$tau,numeric(1))
referencia <- 1.48*2+2*.8*9.81*cos(angulos)
experimento <- data.frame(q=angulos,tau=tau,referencia=referencia,error=abs(tau-referencia))
stopifnot(max(experimento$error)<=2e-11)
cat(sprintf('RNEA example: tau(0)=%.6f; max_abs=%.3e\n',resultado$tau,max(experimento$error)))
if(interactive()) {
  plot(angulos,tau,type='l',lwd=3,col='#007C82',xlab='Ángulo (rad)',ylab='Torque (N m)',main='Dinámica inversa del péndulo físico')
  lines(angulos,referencia,lty=2,col='#D97706',lwd=2)
  abline(h=0,lty=3); grid(); legend('bottomright',c('Motor C23','Analítico'),col=c('#007C82','#D97706'),lty=c(1,2),bty='n')
}
