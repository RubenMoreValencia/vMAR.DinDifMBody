#' Construir un modelo físico articulado
#'
#' Utiliza exclusivamente el motor nativo instalado. Las filas de las matrices
#' corresponden a cuerpos en orden de entrada, salvo propiedades que se asocian
#' por marco. La raíz geométrica puede omitirse. Un cuerpo móvil requiere masa positiva.
#' @param marcos Vector entero de identificadores positivos únicos.
#' @param padres Índices base cero; -1 indica raíz.
#' @param tipos 0 fija, 1 revoluta, 2 prismática.
#' @param ejes Matriz n por 3, ejes locales.
#' @param home Matriz n por 14: rotación por filas, traslación, marco destino y origen.
#' @param propiedades Matriz p por 15: marco, presencia 0/1, masa, centro 3, tensor central por filas 9.
#' @return Lista con cuerpos, orden, offsets, raíz, nq y nv. Cada cuerpo tiene
#'   masa, centro, tensor central e inercia espacial. Índices base cero.
#' @examples
#' id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
#' x <- vMAR.DinDifMBody::construir_modelo_fisico(
#'   c(1L,2L),c(-1L,0L),c(0L,1L),rbind(c(0,0,0),c(0,0,1)),
#'   rbind(c(id,1,1),c(id,1,2)),
#'   matrix(c(2,1,2,0,-.8,0,.15,0,0,0,.15,0,0,0,.2),nrow=1))
#' x$cuerpos[[2]]$espacial[3,3]
#' @useDynLib vMAR.DinDifMBody, .registration = TRUE
#' @export
construir_modelo_fisico <- function(marcos, padres, tipos, ejes, home, propiedades) {
  n <- validar_transporte(marcos, padres, tipos, ejes, home, propiedades)
  z <- .C("dmb_r_build", as.integer(n), as.integer(marcos), as.integer(padres),
    as.integer(tipos), as.double(t(ejes)), as.double(t(home)), as.double(t(propiedades)),
    as.integer(nrow(propiedades)), salida=double(50*n), orden=integer(n),
    offset=integer(n), meta=integer(3), diag=integer(4), status=integer(1),
    NAOK=TRUE, PACKAGE="vMAR.DinDifMBody")
  if (z$status != 0L) stop(sprintf("DinDifMBody status=%d; body/entry/cin/geo=%s", z$status,paste(z$diag,collapse=",")))
  m <- matrix(z$salida,nrow=n,byrow=TRUE)
  cuerpos <- lapply(seq_len(n), function(i) list(marco=marcos[i], presente=as.logical(m[i,1]),
    masa=m[i,2], centro=m[i,3:5], central=matrix(m[i,6:14],3,byrow=TRUE),
    espacial=matrix(m[i,15:50],6,byrow=TRUE)))
  list(cuerpos=cuerpos,orden=z$orden,offset=z$offset,raiz=z$meta[1],nq=z$meta[2],nv=z$meta[3])
}

validar_transporte <- function(marcos, padres, tipos, ejes, home, propiedades) {
  n <- length(marcos)
  entero <- function(x) is.numeric(x) && all(is.finite(x)) && all(x == trunc(x)) && all(x >= -.Machine$integer.max & x <= .Machine$integer.max)
  forma <- function(x, nr, nc) is.matrix(x) && is.numeric(x) && identical(dim(x), c(as.integer(nr),as.integer(nc)))
  if (n < 1L || n > 256L || length(padres)!=n || length(tipos)!=n ||
      !entero(marcos) || !entero(padres) || !entero(tipos) ||
      !forma(ejes,n,3L) || !forma(home,n,14L) || !is.matrix(propiedades) ||
      !is.numeric(propiedades) || ncol(propiedades)!=15L || nrow(propiedades)>n)
    stop("Dimensiones o tipos de transporte inv\u00e1lidos")
  n
}
