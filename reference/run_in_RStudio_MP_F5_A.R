# Ejecutar en la raíz del proyecto, en una sesión nueva.
raiz <- normalizePath(getwd(), mustWork = TRUE)
trabajo <- Sys.getenv("VMAR_F5A_WORK", unset = file.path(raiz, "buid-mpf5a"))
stopifnot(file.exists(file.path(trabajo, "evidence", "native.json")))
Sys.setenv(PATH = paste(R.home("bin"), Sys.getenv("PATH"), sep = .Platform$path.sep), VMAR_F5A_WORK = trabajo,
           R_LIBS = paste(.libPaths(), collapse = .Platform$path.sep))
stopifnot(requireNamespace("roxygen2", quietly = TRUE), requireNamespace("testthat", quietly = TRUE))
estado <- system2("bash", c(shQuote(file.path(raiz, "scripts", "validar_mpf5a.sh")), "R"))
if (estado != 0L) stop("Gate R incompleto; revisar evidence en ", trabajo)
.libPaths(c(file.path(trabajo, "Rlib"), .libPaths()))
stopifnot(as.character(utils::packageVersion("vMAR.DinDifMBody")) == "0.2.0")
