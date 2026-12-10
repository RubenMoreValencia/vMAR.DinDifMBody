# Six application labs; run from repository root with installed package.
local({
 library(vMAR.DinDifMBody)
 pose <- function(to,fr,x=0,R=c(1,0,0,0,1,0,0,0,1)) c(R,x,0,0,to,fr)
 prop <- function(f,m,d,J) c(f,1,m,d,0,0,J,0,0,0,J,0,0,0,J)
 p <- list(marcos=c(1L,2L),padres=c(-1L,0L),tipos=c(0L,1L),ejes=rbind(c(0,0,0),c(0,0,1)),home=rbind(pose(1,1),pose(1,2)),propiedades=matrix(c(2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2),1),gravedad=c(0,-9.81,0))
 chain <- function(k=1L) list(marcos=c(1L,2L,3L),padres=c(-1L,0L,1L),tipos=c(0L,1L,k),ejes=rbind(c(0,0,0),c(0,0,1),if(k==1L)c(0,0,1) else c(1,0,0)),home=rbind(pose(1,1),pose(1,2),pose(2,3,.8)),propiedades=rbind(prop(2,2,.4,.2),prop(3,1.5,.3,.1)),gravedad=p$gravedad)
 call <- function(fun,model,...) do.call(fun,c(model,list(...)))
 near <- function(a,b,tol=2e-10) stopifnot(length(a)==length(b),all(is.finite(a)),all(abs(a-b)<=tol*pmax(1,abs(b))))
 balance <- function(z) {v <- max(abs(z$balance_trabajo));stopifnot(v<1e-5);v}
 passed <- function(n) cat(sprintf('LAB-%02d PASS\n',n))
 output <- file.path('build-vmar','labs','R');dir.create(output,recursive=TRUE,showWarnings=FALSE)
 guardar <- function(z,n) write.csv(z,file.path(output,paste0(n,'.csv')),row.names=FALSE)
 # 01: conservative trajectory and refinement.
 near(call(construir_modelo_fisico,p[names(p)!='gravedad'])$cuerpos[[2]]$espacial[3,3],1.48)
 z1 <- call(integrar_trayectoria,p,q=-pi/6,v=0,tau=0,paso=.02,pasos=100L)
 z <- call(integrar_trayectoria,p,q=-pi/6,v=0,tau=0,paso=.01,pasos=200L)
 stopifnot(balance(z)<balance(z1));near(z$T,z$T_matricial);near(z$E,.5*1.48*z$v1^2+15.696*sin(z$q1));guardar(z1,'LAB-01_h0.02');guardar(z,'LAB-01_h0.01');passed(1)
 # 02: prescribed RR states, not closed-loop tracking.
 rr <- chain();sweep <- do.call(rbind,lapply(0:40,function(i){t<-i*.05;q<-c(.4*sin(t),.3*cos(t));v<-c(.4*cos(t),-.3*sin(t));a<-c(-.4*sin(t),-.3*cos(t));tau<-call(dinamica_inversa,rr,q=q,v=v,a=a)$tau;m<-call(operadores_dinamicos,rr,q=q,v=v)$M;ref<-call(operadores_dinamicos,rr,q=q,v=v,metodo='rnea')$M;A<-.62+1.5*(.73+.48*cos(q[2]));B<-.1+1.5*(.09+.24*cos(q[2]));D<-.235;near(as.vector(m),c(A,B,B,D));near(as.vector(m),as.vector(ref));aa<-call(dinamica_directa,rr,q=q,v=v,tau=tau);bb<-call(dinamica_directa,rr,q=q,v=v,tau=tau,metodo='crba');stopifnot(aa$solucion=='unica',bb$solucion=='unica');near(aa$a,a);near(bb$a,a);c(tiempo=t,q1=q[1],q2=q[2],tau1=tau[1],tau2=tau[2],a1=aa$a[1],a2=aa$a[2],M11=A,M12=B,M22=D)}));guardar(sweep,'LAB-02');passed(2)
 # 03: RP.
 rp<-chain(2L);q<-c(.4,.1);v<-c(.7,-.3);a<-c(.8,.2);rad<-.8+q[2]+.3;m<-call(operadores_dinamicos,rp,q=q,v=v);near(as.vector(m$M),c(.62+1.5*rad^2,0,0,1.5));near(m$b,c(3*rad*v[1]*v[2],-1.5*rad*v[1]^2));tau<-call(dinamica_inversa,rp,q=q,v=v,a=a)$tau;near(call(dinamica_directa,rp,q=q,v=v,tau=tau)$a,a);rpz<-call(integrar_trayectoria,rp,q=q,v=v,tau=tau,paso=.005,pasos=40L);balance(rpz);guardar(rpz,'LAB-03');passed(3)
 # 04: rotated 3D branches; exact motion and support reaction.
 tr<-list(marcos=c(1L,2L,3L),padres=c(-1L,0L,0L),tipos=c(0L,2L,2L),ejes=rbind(c(0,0,0),c(1,0,0),c(0,0,1)),home=rbind(pose(999,1,R=c(0,-1,0,1,0,0,0,0,1)),pose(1,2),pose(1,3)),propiedades=rbind(prop(2,2,0,.2),prop(3,3,0,.3)),gravedad=p$gravedad,externas=rbind(rep(0,6),c(0,0,0,2,0,0),c(0,0,0,0,0,3)))
 a<-c(1.19,2);tau<-c(20,3);inv<-call(dinamica_inversa,tr,q=c(0,0),v=c(0,0),a=a);near(inv$tau,tau);near(inv$reaccion_raiz,c(0,0,0,49.43,0,3));trz<-call(integrar_trayectoria,tr,q=c(0,0),v=c(0,0),tau=tau,paso=.02,pasos=50L);near(trz$q1,.5*a[1]*trz$tiempo^2);near(trz$q2,.5*a[2]*trz$tiempo^2);near(trz$v1,a[1]*trz$tiempo);near(trz$v2,a[2]*trz$tiempo);near(trz$W_articular,20*trz$q1+3*trz$q2);near(trz$W_externa,2*trz$q1+3*trz$q2);balance(trz);guardar(trz,'LAB-04');passed(4)
 # 05: singular physical model, no valid acceleration returned.
 s<-p;s$gravedad<-rep(0,3);s$propiedades<-matrix(prop(2,2,0,0),1);near(call(operadores_dinamicos,s,q=0,v=0)$M[1,1],0)
 for(u in 0:1){f<-call(dinamica_directa,s,q=0,v=0,tau=u);stopifnot(is.null(f$a),f$solucion==c('no_unica','incompatible')[u+1]);err<-tryCatch(call(integrar_trayectoria,s,q=0,v=0,tau=u,paso=.01,pasos=2L),error=conditionMessage);stopifnot(is.character(err),grepl('status=10',err,fixed=TRUE))};passed(5)
 # 06: intervention at grid boundary.
 w<-call(integrar_trayectoria,p,q=-pi/6,v=0,tau=matrix(rep(c(0,2),each=100),200,1),paso=.01,pasos=200L);near(w$q1[1:101],z$q1[1:101]);near(w$v1[1:101],z$v1[1:101]);near(tail(w$W_articular,1),2*(tail(w$q1,1)-w$q1[101]));stopifnot(abs(tail(w$q1-z$q1,1))>.1);balance(w);guardar(w,'LAB-06');passed(6)
 if(interactive()) {
   old<-par(no.readonly=TRUE);par(mfrow=c(2,2));matplot(z$tiempo,cbind(z$q1,w$q1),type='l',lty=1:2,col=c('steelblue','darkorange'),xlab='Tiempo (s)',ylab='Ángulo (rad)',main='Natural e intervenido');abline(v=1,lty=3);matplot(z$tiempo,z[,c('T','V','E')],type='l',lty=1,col=c('steelblue','darkorange','darkgreen'),xlab='Tiempo (s)',ylab='Energía (J)',main='Conservación');plot(w$tiempo,w$balance_trabajo,type='l',xlab='Tiempo (s)',ylab='Residuo (J)',main='Balance acumulado');matplot(sweep[,1],sweep[,c('tau1','tau2')],type='l',lty=1:2,xlab='Tiempo prescrito (s)',ylab='Torque (N m)',main='RR: esfuerzos requeridos');par(old)
 }
})
