library(vMAR.DinDifMBody)
id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
modelo <- list(marcos=c(1L,2L),padres=c(-1L,0L),tipos=c(0L,1L),
 ejes=rbind(c(0,0,0),c(0,0,1)), home=rbind(c(id,1,1),c(id,1,2)),
 propiedades=matrix(c(2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2),nrow=1),
 gravedad=c(0,-9.81,0), externas=rbind(rep(0,6),c(0,0,3,0,0,0)))
z <- do.call(energia_dinamica,c(modelo,list(q=0,v=2,a=2,tau=15.656)))
print(z);stopifnot(abs(z$T-2.96)<1e-12,abs(z$dE-37.312)<1e-12,z$balance_escalado<=2e-10)
mal <- do.call(energia_dinamica,c(modelo,list(q=0,v=2,a=2,tau=19.656)))
cat(sprintf('Estado no equilibrado: balance=%.6f W\n',mal$balance));stopifnot(abs(mal$balance+8)<1e-12)
# Instantaneous states along prescribed angles; NOT a time integration.
angulos <- seq(-pi/2,pi/2,length.out=181)
resultados <- do.call(rbind,lapply(angulos,function(q){
  a <- do.call(dinamica_directa,c(modelo,list(q=q,v=2,tau=15.656)))$a
  unlist(do.call(energia_dinamica,c(modelo,list(q=q,v=2,a=a,tau=15.656))))
}))
stopifnot(max(resultados[,"balance_escalado"])<=2e-10)
cat(sprintf('ENERGY example: T=%.6f dE=%.6f max_scaled=%.3e\n',z$T,z$dE,max(resultados[,"balance_escalado"])))
matplot(angulos*180/pi,resultados[,c("T","V","E")],type="l",lty=1,lwd=2,col=c("#2563eb","#d97706","#0d9488"),xlab="Ángulo (grados)",ylab="Energía (J)",main="Estados instantáneos del péndulo")
legend("topleft",c("Cinética","Potencial","Total"),col=c("#2563eb","#d97706","#0d9488"),lty=1,bty="n")
