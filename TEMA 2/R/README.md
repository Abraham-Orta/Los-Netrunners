# Benchmark en R

Implementación en R puro (GNU R) para la prueba de rendimiento de la Actividad II.

## Qué hace el programa

El script `benchmark_r.R` multiplica dos matrices cuadradas densas de tamaño 300x300 (complejidad $O(n^3)$). Está implementado con bucles escalares explícitos en R puro (sin usar el operador matricial nativo `%*%` respaldado por BLAS/C) para medir el rendimiento real del intérprete y la máquina virtual de bytecode de GNU R.

Para que R, Python, Rust y Mojo trabajen exactamente con los mismos datos y se pueda comprobar que todos calculan lo mismo:

- **Matriz A:** `((i * 31 + j * 17) % 100) / 10.0` (ajustando el índice base `1` de R a `0..n-1`)
- **Matriz B:** `((i * 13 + j * 29) % 100) / 10.0`
- **Checksum:** suma de la diagonal principal de la matriz resultante `C` (para `n=300` el resultado exacto es `2201850.00`).

La multiplicación recorre las matrices en orden `i -> k -> j`. El programa hace 3 repeticiones, mide el tiempo transcurrido con `proc.time()[["elapsed"]]` y registra el pico de memoria del heap de R mediante `gc(reset = TRUE)`.

## Requisitos

- **GNU R** 4.0 o superior (`Rscript` disponible en el `PATH`).
- No requiere paquetes externos ni compilación.

## Ejecución

Desde la carpeta `TEMA 2/R`:

En Windows (PowerShell):

```powershell
Rscript benchmark_r.R
```

En Linux o WSL2:

```bash
Rscript benchmark_r.R
```

Al terminar muestra los datos básicos del entorno, el tiempo y memoria de cada corrida, el checksum de verificación y el promedio final para la tabla del informe.
