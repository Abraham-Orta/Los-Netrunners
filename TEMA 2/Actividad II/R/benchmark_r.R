generar_matrices <- function(n) {
  # Genera dos matrices cuadradas deterministas de tamaño n x n (equivalente a índices 0..n-1)
  indices <- 0:(n - 1)
  a <- outer(indices, indices, function(i, j) ((i * 31 + j * 17) %% 100) / 10.0)
  b <- outer(indices, indices, function(i, j) ((i * 13 + j * 29) %% 100) / 10.0)
  list(a = a, b = b)
}

multiplicar_matrices <- function(a, b, n) {
  # Multiplicación densa O(n^3) en R puro (bucles i -> k -> j) para carga intensiva de CPU
  mat_c <- matrix(0.0, nrow = n, ncol = n)
  for (i in seq_len(n)) {
    for (k in seq_len(n)) {
      val_a <- a[i, k]
      if (val_a != 0.0) {
        for (j in seq_len(n)) {
          mat_c[i, j] <- mat_c[i, j] + val_a * b[k, j]
        }
      }
    }
  }
  mat_c
}

ejecutar_benchmark <- function(n = 300, repeticiones = 3) {
  sys_info <- Sys.info()
  nucleos <- tryCatch(parallel::detectCores(logical = TRUE), error = function(e) NA)

  cat("ESPECIFICACIONES DEL ENTORNO\n")
  cat(sprintf("Lenguaje: %s\n", R.version.string))
  cat(sprintf("SO: %s %s (%s)\n", sys_info[["sysname"]], sys_info[["release"]], sys_info[["machine"]]))
  cat(sprintf("Núcleos lógicos: %s\n", ifelse(is.na(nucleos), "N/D", as.character(nucleos))))
  cat(sprintf("Parámetros: Matriz %dx%d | Repeticiones: %d\n\n", n, n, repeticiones))

  tiempos_ms <- numeric(repeticiones)
  memoria_pico_mb <- 0.0

  for (run in seq_len(repeticiones)) {
    gc(reset = TRUE)
    inicio <- proc.time()[["elapsed"]]

    matrices <- generar_matrices(n)
    mat_c <- multiplicar_matrices(matrices$a, matrices$b, n)
    checksum <- sum(diag(mat_c))

    fin <- proc.time()[["elapsed"]]
    gc_info <- gc()

    duracion_ms <- (fin - inicio) * 1000.0
    # La columna 6 de gc() corresponde al máximo usado en MB (Ncells + Vcells)
    pico_mb <- sum(gc_info[, 6])
    tiempos_ms[run] <- duracion_ms
    if (pico_mb > memoria_pico_mb) {
      memoria_pico_mb <- pico_mb
    }

    cat(sprintf(
      "Ejecución %d: %.2f ms | Memoria pico (heap R): %.2f MB | Checksum: %.2f\n",
      run, duracion_ms, pico_mb, checksum
    ))
  }

  promedio_ms <- mean(tiempos_ms)
  cat("\nRESULTADO FINAL PARA LA TABLA\n")
  cat(sprintf("Tiempo de Ejecución Promedio: %.2f ms\n", promedio_ms))
  cat(sprintf("Consumo de Memoria Pico: %.2f MB\n", memoria_pico_mb))
}

ejecutar_benchmark(n = 300, repeticiones = 3)
