#' Energía, potencia y balance instantáneo de sistemas articulados
#'
#' Evalúa estados prescritos, incluso singulares o fuera de la dinámica.
#' La energía potencial tiene como referencia el origen del marco mundo.
#' El residuo no modifica el estado ni certifica por sí solo la dinámica.
#' @inheritParams construir_modelo_fisico
#' @param q Coordenadas generalizadas en orden de entrada.
#' @param v Velocidades generalizadas en orden de entrada.
#' @param a Aceleraciones generalizadas prescritas.
#' @param gravedad Campo gravitacional uniforme en el marco mundo (3 componentes).
#' @param externas NULL o matriz n por 6 de cargas locales, momento y fuerza.
#' @param tau Esfuerzos generalizados aplicados, independientes de a.
#' @return Lista de 13 escalares: T, T_matricial, V, E, dT, dV, dE,
#'   P_articular, P_externa, P_gravedad, balance, balance_escalado y
#'   diferencia_cinetica_escalada. Energías en J, potencias en W;
#'   los dos últimos indicadores son adimensionales con escala SI de referencia 1.
#' @examples
#' id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
#' energia_dinamica(c(1L,2L),c(-1L,0L),c(0L,1L),
#'   rbind(c(0,0,0),c(0,0,1)),rbind(c(id,1,1),c(id,1,2)),
#'   matrix(c(2,1,2,.8,0,0,.15,0,0,0,.15,0,0,0,.2),nrow=1),
#'   q=0,v=2,a=2,tau=18.656,gravedad=c(0,-9.81,0))$E
#' @export
energia_dinamica <- function(marcos,padres,tipos,ejes,home,propiedades,
                             q,v,a,tau,gravedad=c(0,0,0),externas=NULL) {
  n <- validar_transporte(marcos,padres,tipos,ejes,home,propiedades)
  nq <- sum(tipos %in% c(1L,2L))
  vector_valido <- function(x,k) is.numeric(x) && is.null(dim(x)) && length(x)==k
  if (!vector_valido(q,nq) || !vector_valido(v,nq) || !vector_valido(a,nq) ||
      !vector_valido(tau,nq) || !vector_valido(gravedad,3L)) stop("Dimensiones de estado inv\u00e1lidas")
  if (!is.null(externas) && (!is.matrix(externas) || !is.numeric(externas) ||
      !identical(dim(externas),c(as.integer(n),6L)))) stop("Dimensiones de cargas inv\u00e1lidas")
  ext <- if (is.null(externas)) double() else as.double(t(externas))
  z <- .C("dmb_r_energy",as.integer(n),as.integer(marcos),as.integer(padres),
    as.integer(tipos),as.double(t(ejes)),as.double(t(home)),as.double(t(propiedades)),
    as.integer(nrow(propiedades)),as.double(q),as.double(v),as.double(a),as.double(tau),as.integer(nq),
    as.double(gravedad),ext,as.integer(length(ext)),salida=double(13L),diag=integer(5),status=integer(1),NAOK=TRUE,PACKAGE="vMAR.DinDifMBody")
  if(z$status != 0L) stop(sprintf("DinDifMBody status=%d; body/entry/cin/geo/numalg=%s",z$status,paste(z$diag,collapse=",")))
  names(z$salida) <- c("T","T_matricial","V","E","dT","dV","dE","P_articular","P_externa","P_gravedad","balance","balance_escalado","diferencia_cinetica_escalada")
  as.list(z$salida)
}
