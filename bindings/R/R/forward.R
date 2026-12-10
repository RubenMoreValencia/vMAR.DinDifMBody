#' Dinámica directa de sistemas articulados
#'
#' Resuelve los esfuerzos generalizados por ABA o CRBA con Cholesky de NumAlg.
#' No regulariza ni devuelve una aceleración para sistemas no únicos o incompatibles.
#' @inheritParams construir_modelo_fisico
#' @param q Coordenadas generalizadas en orden de entrada.
#' @param v Velocidades generalizadas en orden de entrada.
#' @param gravedad Aceleración de gravedad en el marco mundo (3 componentes).
#' @param externas NULL o matriz n por 6 de cargas locales, momento y fuerza.
#' @param tau Esfuerzos generalizados aplicados en orden de entrada (SI).
#' @param metodo "aba" (por defecto) o "crba" (referencia matricial).
#' @return Lista con a (aceleraciones o NULL), solucion (clasificación numérica),
#'   rango, pivote_minimo (indicador, no número de condición), residuo RNEA y
#'   compatibilidad (residuo de proyección en sistemas de rango deficiente).
#' @examples
#' id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
#' dinamica_directa(c(1L,2L),c(-1L,0L),c(0L,1L),
#'   rbind(c(0,0,0),c(0,0,1)),rbind(c(id,1,1),c(id,1,2)),
#'   matrix(c(2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2),nrow=1),
#'   q=0,v=0,tau=18.656,gravedad=c(0,-9.81,0))$a
#' @export
dinamica_directa <- function(marcos,padres,tipos,ejes,home,propiedades,
                             q,v,tau,gravedad=c(0,0,0),externas=NULL,
                             metodo=c("aba","crba")) {
  metodo <- match.arg(metodo)
  n <- validar_transporte(marcos,padres,tipos,ejes,home,propiedades)
  nq <- sum(tipos %in% c(1L,2L))
  vector_valido <- function(x,k) is.numeric(x) && is.null(dim(x)) && length(x)==k
  if (!vector_valido(q,nq) || !vector_valido(v,nq) || !vector_valido(tau,nq) ||
      !vector_valido(gravedad,3L)) stop("Dimensiones de estado inv\u00e1lidas")
  if (!is.null(externas) && (!is.matrix(externas) || !is.numeric(externas) ||
      !identical(dim(externas),c(as.integer(n),6L)))) stop("Dimensiones de cargas inv\u00e1lidas")
  ext <- if (is.null(externas)) double() else as.double(t(externas))
  z <- .C("dmb_r_forward",as.integer(n),as.integer(marcos),as.integer(padres),
    as.integer(tipos),as.double(t(ejes)),as.double(t(home)),as.double(t(propiedades)),
    as.integer(nrow(propiedades)),as.double(q),as.double(v),as.double(tau),as.integer(nq),
    as.double(gravedad),ext,as.integer(length(ext)),as.integer(metodo=="aba"),
    salida=double(nq+5L),diag=integer(5),status=integer(1),NAOK=TRUE,PACKAGE="vMAR.DinDifMBody")
  if (z$status != 0L) stop(sprintf("DinDifMBody status=%d; body/entry/cin/geo/numalg=%s",z$status,paste(z$diag,collapse=",")))
  codigo <- as.integer(z$salida[nq+1L])
  list(a=if(codigo==0L) z$salida[seq_len(nq)] else NULL,
       solucion=c("unica","no_unica","incompatible","no_resuelta")[codigo+1L],
       rango=as.integer(z$salida[nq+2L]),pivote_minimo=z$salida[nq+3L],
       residuo=if(codigo==0L) z$salida[nq+4L] else NA_real_,
       compatibilidad=if(codigo %in% c(1L,2L)) z$salida[nq+5L] else NA_real_)
}
