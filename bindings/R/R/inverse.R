#' Dinámica inversa recursiva Newton-Euler
#'
#' Utiliza el motor C23 instalado y sus dependencias vMAR. La gravedad se
#' expresa en el marco mundo y las cargas externas en el origen de cada marco
#' corporal local, en orden angular-lineal (momento, fuerza).
#' @inheritParams construir_modelo_fisico
#' @param q Posiciones generalizadas en orden de entrada de articulaciones móviles.
#' @param v Velocidades generalizadas, mismo orden.
#' @param a Aceleraciones generalizadas, mismo orden.
#' @param gravedad Vector de tres componentes de aceleración física en el mundo (SI).
#' @param externas NULL o matriz n por 6 de cargas aplicadas locales, momento y fuerza.
#' @return Lista con tau, fuerzas (matriz de cargas acumuladas por subárbol) y
#'   reaccion_raiz (carga de soporte aplicada al sistema, en el marco raíz).
#' @examples
#' id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
#' dinamica_inversa(c(1L,2L),c(-1L,0L),c(0L,1L),
#'   rbind(c(0,0,0),c(0,0,1)),rbind(c(id,1,1),c(id,1,2)),
#'   matrix(c(2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2),nrow=1),
#'   q=0,v=0,a=0,gravedad=c(0,-9.81,0))$tau
#' @export
dinamica_inversa <- function(marcos, padres, tipos, ejes, home, propiedades,
                             q, v, a, gravedad=c(0,0,0), externas=NULL) {
  n <- validar_transporte(marcos, padres, tipos, ejes, home, propiedades)
  nq <- sum(tipos %in% c(1L,2L))
  vector_valido <- function(x, k) is.numeric(x) && is.null(dim(x)) && length(x)==k
  if (!vector_valido(q,nq) || !vector_valido(v,nq) || !vector_valido(a,nq) ||
      !vector_valido(gravedad,3L)) stop("Dimensiones de estado inv\u00e1lidas")
  if (!is.null(externas) && (!is.matrix(externas) || !is.numeric(externas) ||
      !identical(dim(externas),c(as.integer(n),6L)))) stop("Dimensiones de cargas inv\u00e1lidas")
  ext <- if (is.null(externas)) double() else as.double(t(externas))
  z <- .C("dmb_r_inverse", as.integer(n), as.integer(marcos), as.integer(padres),
    as.integer(tipos), as.double(t(ejes)), as.double(t(home)), as.double(t(propiedades)),
    as.integer(nrow(propiedades)), as.double(q), as.double(v), as.double(a), as.integer(nq),
    as.double(gravedad), ext, as.integer(length(ext)), tau=double(nq),
    fuerzas=double(6*n), diag=integer(5), status=integer(1),
    NAOK=TRUE, PACKAGE="vMAR.DinDifMBody")
  if (z$status != 0L) stop(sprintf("DinDifMBody status=%d; body/entry/cin/geo/numalg=%s",z$status,paste(z$diag,collapse=",")))
  fuerzas <- matrix(z$fuerzas,nrow=n,byrow=TRUE)
  list(tau=z$tau, fuerzas=fuerzas, reaccion_raiz=fuerzas[which(padres==-1L),])
}
