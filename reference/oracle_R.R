set.seed(5020)
id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
max_abs <- 0; max_scaled <- 0; count <- 0L
for (i in seq_len(300)) {
 m <- 10^runif(1,-2,2); c0 <- runif(3,-2,2)
 A <- matrix(runif(9,-1,1),3); S <- crossprod(A); Ic <- sum(diag(S))*diag(3)-S
 K <- matrix(c(0,-c0[3],c0[2],c0[3],0,-c0[1],-c0[2],c0[1],0),3,byrow=TRUE)
 ref <- rbind(cbind(Ic+m*tcrossprod(K),m*K),cbind(-m*K,m*diag(3)))
 x <- vMAR.DinDifMBody::construir_modelo_fisico(c(10L,20L),c(-1L,0L),c(0L,1L),rbind(c(0,0,0),c(0,0,1)),rbind(c(id,10,10),c(id,10,20)),matrix(c(20,1,m,c0,as.vector(t(Ic))),nrow=1))
 err <- abs(x$cuerpos[[2]]$espacial-ref); scaled <- err/pmax(1,abs(ref))
 stopifnot(all(scaled<=2e-12),x$nq==1,!x$cuerpos[[1]]$presente)
 max_abs <- max(max_abs,err); max_scaled <- max(max_scaled,scaled); count <- count+length(err)
}
cat(sprintf("PHY-15 R: cases=300 entries=%d max_abs=%.17g max_scaled=%.17g\n",count,max_abs,max_scaled))
