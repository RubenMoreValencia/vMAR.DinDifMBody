# MP-F5-Final (integrated R-HF3): local deployment flags and portable runtime string.
# Run from the project root in a fresh RStudio session.
local({
  root <- normalizePath(getwd(), mustWork = TRUE)
  work <- normalizePath(Sys.getenv('VMAR_BUILD_DIR', unset = file.path(root, 'build-vmar')), mustWork = TRUE)
  ev <- file.path(work, 'evidence'); prefix <- file.path(work, 'install')
  rbin <- R.home('bin'); r <- file.path(rbin, 'R'); rs <- file.path(rbin, 'Rscript')
  stopifnot(file.exists(file.path(ev, 'native.json')), file.exists(r), file.exists(rs))
  if ('vMAR.DinDifMBody' %in% loadedNamespaces()) stop('Reinicia RStudio antes de instalar nuevamente el paquete.')
  for (p in c('roxygen2', 'testthat')) if (!requireNamespace(p, quietly = TRUE)) stop('Instala el paquete: ', p)
  envnames <- c('PATH', 'VMAR_PREFIX', 'VMAR_DMB_LIBRARY', 'R_LIBS', 'MACOSX_DEPLOYMENT_TARGET', 'R_MAKEVARS_USER')
  old <- Sys.getenv(envnames, unset = NA_character_)
  restore <- function() for (nm in envnames) {
    if (is.na(old[[nm]])) Sys.unsetenv(nm) else do.call(Sys.setenv, setNames(list(old[[nm]]), nm))
  }
  run <- function(cmd, args, log, wd = root) {
    cat('\n>>> ', log, '\n', sep = '')
    prev <- setwd(wd); on.exit(setwd(prev), add = TRUE)
    out <- tryCatch(suppressWarnings(system2(cmd, shQuote(args), stdout = TRUE, stderr = TRUE)), error = function(err) structure(conditionMessage(err), status = 1L))
    writeLines(out, file.path(ev, log))
    cat(paste(tail(out, 30L), collapse = '\n'), '\n')
    status <- attr(out, 'status')
    if (!is.null(status) && status != 0L) stop(log, ' (status ', status, '): ', file.path(ev, log), call. = FALSE)
    invisible(out)
  }
  tryCatch({
    Sys.setenv(PATH = paste(c(rbin, Sys.getenv('PATH'), '/usr/local/bin', '/opt/homebrew/bin', '/usr/bin'), collapse = .Platform$path.sep))
    py <- Sys.getenv('PYTHON', unset = 'python3')
    py <- unname(Sys.which(path.expand(py)))
    if (!nzchar(py)) stop('python3 no disponible en RStudio. Desde Terminal ejecuta command -v python3 y fija Sys.setenv(PYTHON="ruta absoluta").')
    ext <- if (Sys.info()[['sysname']] == 'Darwin') 'dylib' else 'so'
    native <- file.path(prefix, 'lib', paste0('libvmar_dindifmbody.', ext))
    Sys.setenv(VMAR_PREFIX = prefix, VMAR_DMB_LIBRARY = native)
    run(py, c(file.path(root, 'reference/verify_native.py'), work), 'R-native-verification.log')
    # Keep failed attempts, never touch native/Python logs or installed C23 libraries.
    rlogs <- c('R-labs.log', 'R-doc-sync.log', 'R-trajectory-oracle.log', 'R-energy-oracle.log', 'R-forward-oracle.log', 'R-mass-oracle.log', 'R-inverse-oracle.log', 'final.log', 'final.json', 'R-roxygen.log', 'R-install.log', 'R-oracle.log', 'R-build.log', 'R-check.log', 'R-HF2-target.log', 'R-target.log', 'R-HF3-patch.log', 'R-link-audit.log', 'R-message.log', 'R-native-verification-final.log', 'R-receipt.log', 'R-environment.log', 'R.json')
    oldpaths <- c(file.path(work, c('R-src', 'Rlib', 'R-Makevars.user', 'vMAR.DinDifMBody_1.1.0.tar.gz', 'vMAR.DinDifMBody.Rcheck')), file.path(ev, rlogs))
    oldpaths <- oldpaths[file.exists(oldpaths)]
    if (length(oldpaths)) {
      archive <- tempfile('R-attempt-', tmpdir = ev); stopifnot(dir.create(archive))
      for (p in oldpaths) if (!file.rename(p, file.path(archive, basename(p)))) stop('No se pudo conservar: ', p)
      cat('Intento anterior conservado en: ', archive, '\n', sep = '')
    }
    pkg <- file.path(work, 'R-src'); lib <- file.path(work, 'Rlib')
    stopifnot(dir.create(pkg), dir.create(lib))
    src <- file.path(root, 'bindings', 'R')
    files <- list.files(src, all.files = TRUE, no.. = TRUE, full.names = TRUE)
    stopifnot(length(files) > 0L, all(file.copy(files, pkg, recursive = TRUE)))
    Sys.setenv(R_LIBS = paste(unique(c(lib, .libPaths())), collapse = .Platform$path.sep))
    writeLines(c(paste('R:', R.version.string), paste('R executable:', r), paste('Rscript:', rs), paste('Python:', py), paste('VMAR_PREFIX:', prefix), paste('R_LIBS:', Sys.getenv('R_LIBS')), paste('R arch:', R.version$arch)), file.path(ev, 'R-environment.log'))
    # Unicode escape is now part of the canonical source; no staged patch required.
    stopifnot(any(grepl('inv\\u00e1lidos', readLines(file.path(pkg, 'R', 'physical.R')), fixed=TRUE)))
    # Align compile/link minimum with the four binaries already validated, not the SDK version.
    if (Sys.info()[['sysname']] == 'Darwin') {
      local_makevars <- file.path(work, 'R-Makevars.user')
      target <- run('/bin/sh', c(file.path(root, 'reference/prepare_R.sh'), prefix, pkg, local_makevars), 'R-target.log')
      target <- tail(target, 1L)
      stopifnot(length(target) == 1L, grepl('^[0-9]+[.][0-9]+([.][0-9]+)?$', target))
      Sys.setenv(MACOSX_DEPLOYMENT_TARGET = target, R_MAKEVARS_USER = local_makevars)
    }
    # Bootstrap NAMESPACE for pkgload. Force roxygen2 to replace the sentinel.
    ns <- file.path(pkg, 'NAMESPACE'); rd <- file.path(pkg, 'man', c('construir_modelo_fisico.Rd','dinamica_inversa.Rd','operadores_dinamicos.Rd','dinamica_directa.Rd','energia_dinamica.Rd','campo_diferencial.Rd','integrar_trayectoria.Rd','integrar_trayectoria_proveedor.Rd'))
    writeLines(c('# Generated by roxygen2: do not edit by hand', '# HF1_BOOTSTRAP_ONLY', 'export(construir_modelo_fisico)', 'export(dinamica_inversa)', 'export(operadores_dinamicos)', 'export(dinamica_directa)', 'export(energia_dinamica)', 'export(campo_diferencial)', 'export(integrar_trayectoria)', 'export(integrar_trayectoria_proveedor)', 'useDynLib(vMAR.DinDifMBody, .registration = TRUE)'), ns)
    unlink(rd); stopifnot(all(!file.exists(rd)))
    run(rs, c('--vanilla', '-e', 'roxygen2::roxygenise(commandArgs(TRUE)[1L], roclets=c("rd","namespace"))', pkg), 'R-roxygen.log')
    stopifnot(all(file.exists(rd)), file.exists(ns), all(vapply(rd, function(f) any(grepl('Generated by roxygen2', readLines(f, n = 3L), fixed = TRUE)), logical(1))), any(grepl('Generated by roxygen2', readLines(ns), fixed = TRUE)), !any(grepl('HF1_BOOTSTRAP_ONLY', readLines(ns), fixed = TRUE)))
    cat('RDOC: Rd regenerado y NAMESPACE reemplazado por roxygen2.\n')
    unlink(list.files(file.path(pkg, 'src'), pattern = '\\.(o|so|dylib|dll)$', full.names = TRUE))
    tar <- file.path(work, 'vMAR.DinDifMBody_1.1.0.tar.gz')
    run(r, c('CMD', 'build', '--no-build-vignettes', pkg), 'R-build.log', work)
    stopifnot(file.exists(tar))
    run(r, c('CMD', 'check', '--no-manual', '--no-vignettes', tar), 'R-check.log', work)
    checklog <- file.path(work, 'vMAR.DinDifMBody.Rcheck', '00check.log')
    stopifnot(file.exists(checklog))
    checklines <- readLines(checklog, warn = FALSE)
    if (!any(trimws(checklines) == 'Status: OK')) {
      cat('\n=== R CMD check completo ===\n', paste(checklines, collapse = '\n'), '\n', sep = '')
      stop('R CMD check no alcanzó Status: OK; revisar ', checklog, call. = FALSE)
    }
    if (Sys.info()[['sysname']] == 'Darwin') {
      installlog <- file.path(work, 'vMAR.DinDifMBody.Rcheck', '00install.out')
      il <- readLines(installlog, warn = FALSE)
      flag <- paste0('-mmacosx-version-min=', target)
      compile <- il[grepl(' -c bridge.c', il, fixed = TRUE)]
      link <- il[grepl(' -o vMAR.DinDifMBody.so', il, fixed = TRUE)]
      writeLines(c(paste('Expected:', flag), compile, link), file.path(ev, 'R-link-audit.log'))
      stopifnot(length(compile) > 0L, length(link) > 0L,
                all(grepl(flag, compile, fixed = TRUE)), all(grepl(flag, link, fixed = TRUE)))
    }
    run(r, c('CMD', 'INSTALL', '-l', lib, tar), 'R-install.log', work)
    run(rs, c('--vanilla', '-e', 'e <- tryCatch(vMAR.DinDifMBody::construir_modelo_fisico(integer(),integer(),integer(),matrix(0,0,3),matrix(0,0,14),matrix(0,0,15)), error=conditionMessage); stopifnot(identical(e,"Dimensiones o tipos de transporte inv\\u00e1lidos")); cat("HF3 runtime message PASS\\n")'), 'R-message.log')
    run(rs, c('--vanilla', file.path(root, 'reference', 'oracle_R.R')), 'R-oracle.log')
    run(rs, c('--vanilla', file.path(root, 'reference', 'oracle_inverse_R.R')), 'R-inverse-oracle.log')
    run(rs, c('--vanilla', file.path(root, 'reference', 'oracle_operators_R.R')), 'R-mass-oracle.log')
    run(rs, c('--vanilla', file.path(root, 'reference', 'oracle_forward_R.R')), 'R-forward-oracle.log')
    run(rs, c('--vanilla', file.path(root, 'reference', 'oracle_energy_R.R')), 'R-energy-oracle.log')
    run(rs, c('--vanilla', file.path(root, 'reference', 'oracle_trajectory_R.R')), 'R-trajectory-oracle.log')
    run(rs, c('--vanilla', file.path(root, 'examples', 'labs', 'run_labs.R')), 'R-labs.log')
    run(py, c(file.path(root, 'reference/verify_native.py'), work), 'R-native-verification-final.log')
    run(py, c(file.path(root, 'scripts', 'sync_r_docs.py'), pkg), 'R-doc-sync.log')
    run(py, c(file.path(root, 'scripts', 'receipts.py'), 'record', work, 'R', 'R-roxygen.log', 'R-install.log', 'R-oracle.log', 'R-check.log', 'R-inverse-oracle.log', 'R-mass-oracle.log', 'R-forward-oracle.log', 'R-energy-oracle.log', 'R-trajectory-oracle.log', 'R-labs.log', 'R-doc-sync.log'), 'R-receipt.log')
    stopifnot(file.exists(file.path(ev, 'R.json')))
    .libPaths(c(lib, .libPaths()))
    stopifnot(as.character(utils::packageVersion('vMAR.DinDifMBody', lib.loc = lib)) == '1.1.0')
    cat('MP-F5-Final R PASS: ', ev, '\n', sep = '')
  }, finally = restore())
})
