library(vMAR.DinDifMBody)
id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
modelo <- list(marcos=c(1L,2L),padres=c(-1L,0L),tipos=c(0L,1L),
 ejes=rbind(c(0,0,0),c(0,0,1)),home=rbind(c(id,1,1),c(id,1,2)),
 propiedades=matrix(c(2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2),1),
 gravedad=c(0,-9.81,0))
# q measures angle from horizontal; stable equilibrium -pi/2.
z <- do.call(integrar_trayectoria,c(modelo,list(q=-pi/6,v=0,tau=0,paso=.01,pasos=200L)))
print(head(z));print(tail(z,1))
stopifnot(max(abs(z$balance_trabajo))<1e-5)
cat(sprintf("DIF example conservative: E0=%.9f Efinal=%.9f max_abs_balance=%.3e\n",z$E[1],tail(z$E,1),max(abs(z$balance_trabajo))))
# Intervene over exact grid intervals: first second no torque, second second +2 N m.
w <- do.call(integrar_trayectoria,c(modelo,list(q=-pi/6,v=0,tau=matrix(rep(c(0,2),each=100),200,1),paso=.01,pasos=200L)))
cat(sprintf("DIF example intervention: work=%.9f max_abs_balance=%.3e\n",tail(w$W_articular,1),max(abs(w$balance_trabajo))))
old <- par(no.readonly=TRUE);par(mfrow=c(2,2))
plot(z$tiempo,z$q1,type="l",lwd=2,xlab="Tiempo (s)",ylab="Ángulo (rad)",main="Trayectoria conservativa")
matplot(z$tiempo,z[,c("T","V","E")],type="l",lty=1,lwd=2,col=c("#2563eb","#d97706","#0d9488"),xlab="Tiempo (s)",ylab="Energía (J)",main="Energías conservativas")
legend("bottomleft",c("T","V","E"),col=c("#2563eb","#d97706","#0d9488"),lty=1,bty="n")
matplot(w$tiempo,cbind(w$E-w$E[1],w$W_articular),type="l",lty=c(1,2),col=c("#2563eb","#d97706"),lwd=2,xlab="Tiempo (s)",ylab="Trabajo y cambio de E (J)",main="Intervención a t=1 s")
legend("topleft",c("Cambio de E","Trabajo"),col=c("#2563eb","#d97706"),lty=c(1,2),bty="n")
plot(w$tiempo,w$balance_trabajo,type="l",lwd=2,xlab="Tiempo (s)",ylab="Residuo (J)",main="Balance acumulado")
par(old)
