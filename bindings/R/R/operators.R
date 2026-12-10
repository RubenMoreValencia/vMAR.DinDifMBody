#' Matriz de masa y operadores de sesgo dinámico
#'
#' Motor nativo CRBA o columnas de RNEA, sin inversión ni regularización.
#' Admite matrices de masa semidefinidas positivas, incluso singulares.
#' Las cargas externas se proyectan con signo positivo de esfuerzo aplicado.
#' La reconstrucción multiplica M por la aceleración y suma h menos las cargas generalizadas.
#' @inheritParams construir_modelo_fisico
#' @param q Vector de coordenadas en orden de entrada.
#' @param v Vector de velocidades generalizadas en orden de entrada.
#' @param gravedad Aceleración gravitacional en el marco mundo, longitud 3.
#' @param externas NULL o matriz n por 6 de momentos y fuerzas locales.
#' @param metodo "crba" (por defecto) o "rnea" (referencia por columnas).
#' @return Lista M (matriz nv por nv), b (sesgo de velocidad), G (gravedad),
#'   h (b + G) y externas_generalizadas (esfuerzo aplicado). Unidades SI.
#' @examples
#' id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
#' z <- operadores_dinamicos(c(1L,2L),c(-1L,0L),c(0L,1L),
#'   rbind(c(0,0,0),c(0,0,1)),rbind(c(id,1,1),c(id,1,2)),
#'   matrix(c(2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2),nrow=1),
#'   q=0,v=0,gravedad=c(0,-9.81,0))
#' z$M
#' @export
operadores_dinamicos <- function(marcos, padres, tipos, ejes, home, propiedades,
                                  q, v, gravedad=c(0,0,0), externas=NULL,
                                  metodo=c("crba","rnea")) {
  metodo <- match.arg(metodo)
  n <- validar_transporte(marcos,padres,tipos,ejes,home,propiedades)
  nq <- sum(tipos %in% c(1L,2L))
  vector_valido <- function(x,k) is.numeric(x) && is.null(dim(x)) && length(x)==k
  if (!vector_valido(q,nq) || !vector_valido(v,nq) || !vector_valido(gravedad,3L))
    stop("Dimensiones de estado inv\u00e1lidas")
  if (!is.null(externas) && (!is.matrix(externas) || !is.numeric(externas) ||
      !identical(dim(externas),c(as.integer(n),6L)))) stop("Dimensiones de cargas inv\u00e1lidas")
  ext <- if (is.null(externas)) double() else as.double(t(externas))
  mm <- nq*nq
  z <- .C("dmb_r_operators", as.integer(n),as.integer(marcos),as.integer(padres),
    as.integer(tipos),as.double(t(ejes)),as.double(t(home)),as.double(t(propiedades)),
    as.integer(nrow(propiedades)),as.double(q),as.double(v),as.integer(nq),as.double(gravedad),
    ext,as.integer(length(ext)),as.integer(metodo=="rnea"),salida=double(mm+4*nq),
    diag=integer(5),status=integer(1),NAOK=TRUE,PACKAGE="vMAR.DinDifMBody")
  if (z$status != 0L) stop(sprintf("DinDifMBody status=%d; body/entry/cin/geo/numalg=%s",z$status,paste(z$diag,collapse=",")))
  extraer <- function(i) z$salida[mm+i*nq+seq_len(nq)]
  list(M=matrix(z$salida[seq_len(mm)],nrow=nq,ncol=nq,byrow=TRUE),b=extraer(0L),
       G=extraer(1L),h=extraer(2L),externas_generalizadas=extraer(3L))
}
