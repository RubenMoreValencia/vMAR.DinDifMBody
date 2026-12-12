#' Campo diferencial de un sistema articulado
#'
#' Reutiliza la dinámica directa; no devuelve derivada si no existe solución única.
#' @inheritParams construir_modelo_fisico
#' @param q Coordenadas generalizadas.
#' @param v Velocidades generalizadas.
#' @param tau Esfuerzos generalizados.
#' @param gravedad Campo gravitacional uniforme en mundo.
#' @param externas NULL o matriz de cargas locales.
#' @param metodo aba o crba.
#' @return Lista de diagnóstico de dinámica directa y derivada en orden c(v,a), o NULL.
#' @export
campo_diferencial <- function(marcos,padres,tipos,ejes,home,propiedades,q,v,tau,
                              gravedad=c(0,0,0),externas=NULL,metodo="aba") {
  z <- dinamica_directa(marcos,padres,tipos,ejes,home,propiedades,q,v,tau,
                        gravedad,externas,metodo)
  z["derivada"] <- list(if (identical(z$solucion,"unica")) c(v,z$a) else NULL)
  z
}

#' Integrar y observar una trayectoria multicuerpo
#'
#' Usa el integrador original vMAR (Euler o RK4), con dinámica directa ABA o CRBA.
#' Cada intervalo mantiene sus cargas constantes en todas las etapas. La fila
#' inicial usa las primeras cargas y las restantes reportan el intervalo anterior.
#' El trabajo articular y externo se integra como estado aumentado.
#' No devuelve trayectorias parciales si falla el campo o no hay solución única.
#' @inheritParams construir_modelo_fisico
#' @param q Posición generalizada inicial.
#' @param v Velocidad generalizada inicial.
#' @param tau Vector constante o matriz pasos por nv de esfuerzos por intervalo.
#' @param gravedad Gravedad uniforme en el marco mundo.
#' @param externas NULL, matriz n por 6 constante o array n por 6 por pasos.
#' @param t0 Tiempo inicial (s).
#' @param paso Paso positivo (s).
#' @param pasos Número entero de intervalos, 1 a 10000.
#' @param metodo Dinámica directa, aba o crba.
#' @param integrador Método temporal, rk4 o euler.
#' @return Data frame de pasos+1 filas con tiempo, q, v, a, trece operadores
#'   energéticos, trabajo articular y externo (J), balance_trabajo (J) y
#'   balance_trabajo_escalado (adimensional). Balance de trabajo igual a
#'   E-E inicial menos ambos trabajos. Posiciones y velocidades en unidades SI.
#' @examples
#' id <- c(1,0,0,0,1,0,0,0,1,0,0,0)
#' integrar_trayectoria(c(1L,2L),c(-1L,0L),c(0L,2L),
#'   rbind(c(0,0,0),c(1,0,0)),rbind(c(id,1,1),c(id,1,2)),
#'   matrix(c(2,1,2,rep(0,12)),nrow=1),q=0,v=0,tau=4,paso=.1,pasos=2)
#' @export
integrar_trayectoria <- function(marcos,padres,tipos,ejes,home,propiedades,q,v,tau,
                                 gravedad=c(0,0,0),externas=NULL,t0=0,paso=.01,pasos=100L,
                                 metodo="aba",integrador="rk4") {
  n <- validar_transporte(marcos,padres,tipos,ejes,home,propiedades)
  nq <- sum(tipos %in% c(1L,2L))
  vec <- function(x,k) is.numeric(x) && is.null(dim(x)) && length(x)==k
  escalar <- function(x) vec(x,1L) && is.finite(x)
  if (!escalar(pasos) || pasos!=trunc(pasos) || pasos<1 || pasos>10000 ||
      !escalar(t0) || !escalar(paso) || paso<=0) stop("Invalid time grid")
  pasos <- as.integer(pasos)
  if (!vec(q,nq) || !vec(v,nq) || !vec(gravedad,3L)) stop("Invalid state dimensions")
  if (is.matrix(tau) && is.numeric(tau) && identical(dim(tau),c(pasos,as.integer(nq)))) {
    tau <- as.double(t(tau))
  } else if (!vec(tau,nq)) stop("Invalid effort schedule")
  if (is.null(externas)) ext <- double() else if (is.numeric(externas) && identical(dim(externas),c(as.integer(n),6L))) {
    ext <- as.double(t(externas))
  } else if (is.numeric(externas) && identical(dim(externas),c(as.integer(n),6L,pasos))) {
    ext <- as.double(aperm(externas,c(2,1,3)))
  } else stop("Invalid external load schedule")
  if (!is.character(metodo) || length(metodo)!=1L || !metodo %in% c("aba","crba") ||
      !is.character(integrador) || length(integrador)!=1L || !integrador %in% c("euler","rk4")) stop("Invalid method")
  ancho <- 18L+3L*nq
  z <- .C("dmb_r_trajectory",as.integer(n),as.integer(marcos),as.integer(padres),as.integer(tipos),
    as.double(t(ejes)),as.double(t(home)),as.double(t(propiedades)),as.integer(nrow(propiedades)),
    as.double(q),as.double(v),as.double(tau),as.integer(nq),as.integer(length(tau)),as.double(gravedad),ext,as.integer(length(ext)),
    as.double(t0),as.double(paso),pasos,as.integer(metodo=="aba"),as.integer(if(integrador=="rk4") 2L else 1L),
    salida=double((pasos+1L)*ancho),diag=integer(8),status=integer(1),NAOK=TRUE,PACKAGE="vMAR.DinDifMBody")
  if(z$status!=0L) stop(sprintf("DinDifMBody status=%d; body/entry/cin/geo/numalg/step/solution/integrator=%s",z$status,paste(z$diag,collapse=",")))
  nombres <- c("tiempo",if(nq) c(paste0("q",seq_len(nq)),paste0("v",seq_len(nq)),paste0("a",seq_len(nq))),
    "T","T_matricial","V","E","dT","dV","dE","P_articular","P_externa","P_gravedad","balance","balance_escalado","diferencia_cinetica_escalada",
    "W_articular","W_externa","balance_trabajo","balance_trabajo_escalado")
  as.data.frame(matrix(z$salida,nrow=pasos+1L,byrow=TRUE,dimnames=list(NULL,nombres)))
}

#' Integrar trayectoria con proveedor de etapa sin estado interno
#'
#' El proveedor devuelve una lista con tau y externas para cada evaluación de
#' Euler/RK4. Debe depender solo del tiempo, q, v y contexto inmutable; el estado
#' propio de un controlador debe integrarse explícitamente en otra fase.
#' @inheritParams integrar_trayectoria
#' @param proveedor Función
#'   \code{function(t, q, v) list(tau=numeric(nv), externas=NULL o matriz n por 6)}.
#' @return Data frame de trayectoria; \code{attr(x, "provider_calls")} informa
#'   cuántas evaluaciones realizó el proveedor.
#' @export
integrar_trayectoria_proveedor <- function(marcos,padres,tipos,ejes,home,propiedades,q,v,
                                             proveedor,gravedad=c(0,0,0),t0=0,paso=.01,
                                             pasos=100L,metodo="aba",integrador="rk4") {
  n <- validar_transporte(marcos,padres,tipos,ejes,home,propiedades)
  nq <- sum(tipos %in% c(1L,2L))
  vec <- function(x,k) is.numeric(x) && is.null(dim(x)) && length(x)==k
  if (!is.function(proveedor)) stop("proveedor debe ser una funci\u00f3n")
  if (!is.numeric(pasos) || length(pasos)!=1L || !is.finite(pasos) || pasos!=trunc(pasos) || pasos<1 || pasos>10000 ||
      !vec(t0,1L) || !is.finite(t0) || !vec(paso,1L) || !is.finite(paso) || paso<=0) stop("Invalid time grid")
  pasos <- as.integer(pasos)
  if (!vec(q,nq) || !vec(v,nq) || !vec(gravedad,3L)) stop("Invalid state dimensions")
  if (!is.character(metodo) || length(metodo)!=1L || !metodo %in% c("aba","crba") ||
      !is.character(integrador) || length(integrador)!=1L || !integrador %in% c("euler","rk4")) stop("Invalid method")
  wrapper <- function(t, q_stage, v_stage) {
    z <- proveedor(t, q_stage, v_stage)
    if (!is.list(z) || is.null(z$tau) || !vec(z$tau,nq)) stop("proveedor debe devolver tau de longitud nv")
    if (is.null(z$externas)) external <- NULL else {
      if (!is.matrix(z$externas) || !is.numeric(z$externas) || !identical(dim(z$externas),c(as.integer(n),6L))) stop("externas debe ser NULL o matriz n por 6")
      external <- as.double(t(z$externas))
    }
    list(as.double(z$tau),external)
  }
  z <- .Call("dmb_r_trajectory_provider_call",as.integer(n),as.integer(marcos),as.integer(padres),
    as.integer(tipos),as.double(t(ejes)),as.double(t(home)),as.double(t(propiedades)),as.double(q),
    as.double(v),as.double(gravedad),as.double(t0),as.double(paso),pasos,
    as.integer(metodo=="aba"),as.integer(if(integrador=="rk4") 2L else 1L),wrapper,
    PACKAGE="vMAR.DinDifMBody")
  ancho <- 18L+3L*nq
  nombres <- c("tiempo",if(nq) c(paste0("q",seq_len(nq)),paste0("v",seq_len(nq)),paste0("a",seq_len(nq))),
    "T","T_matricial","V","E","dT","dV","dE","P_articular","P_externa","P_gravedad","balance","balance_escalado","diferencia_cinetica_escalada",
    "W_articular","W_externa","balance_trabajo","balance_trabajo_escalado")
  out <- as.data.frame(matrix(z$values,nrow=pasos+1L,byrow=TRUE,dimnames=list(NULL,nombres)))
  attr(out,"provider_calls") <- z$provider_calls
  out
}
