library(vMAR.DinDifMBody)
id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
modelo <- list(marcos=c(1L,2L),padres=c(-1L,0L),tipos=c(0L,1L),
    ejes=rbind(c(0,0,0),c(0,0,1)),home=rbind(c(id,1,1),c(id,1,2)),
    propiedades=matrix(c(2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2),nrow=1),
    gravedad=c(0,-9.81,0),externas=rbind(rep(0,6),c(0,0,3,0,0,0)))
for (metodo in c("crba","aba")) {
    resultado <- do.call(dinamica_directa,c(modelo,list(q=0,v=0,tau=15.656,metodo=metodo)))
    stopifnot(resultado$solucion=="unica",abs(resultado$a-2)<1e-12)
    print(resultado)
}
angulos <- seq(-pi,pi,length.out=181)
ref <- (15.656+3-15.696*cos(angulos))/1.48
aceleraciones <- vapply(angulos,function(q) do.call(dinamica_directa,c(modelo,list(q=q,v=0,tau=15.656)))$a,numeric(1))
stopifnot(max(abs(aceleraciones-ref))<1e-10)
plot(angulos*180/pi,aceleraciones,type="l",lwd=2,col="steelblue",xlab="Ángulo (grados)",ylab="Aceleración angular (rad/s²)",main="MP-F5-D: aceleración frente a configuración")
lines(angulos*180/pi,ref,lty=2,col="darkorange")
legend("top",c("ABA","Referencia analítica"),col=c("steelblue","darkorange"),lty=c(1,2),bty="n")
cat(sprintf("FWD example: a(0)=%.6f; max_abs=%.3e\n",aceleraciones[91],max(abs(aceleraciones-ref))))
