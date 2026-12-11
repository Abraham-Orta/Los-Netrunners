# Benchmark en Mojo

Implementación en Mojo nativo (compilado mediante MLIR y LLVM, sin dependencias externas) para la prueba de rendimiento de la Actividad II.

## Qué hace el programa

El programa `benchmark_mojo.mojo` multiplica dos matrices cuadradas densas de tamaño 300x300 (complejidad $O(n^3)$) utilizando únicamente la biblioteca estándar de Mojo (`std`).

Para que R, Python, Rust y Mojo trabajen exactamente con los mismos datos y se pueda comprobar que todos calculan lo mismo:

- **Matriz A:** `((i * 31 + j * 17) % 100) / 10.0`
- **Matriz B:** `((i * 13 + j * 29) % 100) / 10.0`
- **Checksum:** suma de la diagonal principal de la matriz resultante `C` (para `n=300` el resultado exacto es `2201850.00`).

La multiplicación recorre las matrices en orden `i -> k -> j`. El programa hace 3 repeticiones y mide el tiempo de ejecución con `std.time.perf_counter_ns()`.

## Requisitos

- **Pixi** (gestor de entornos oficial para Mojo) y **Mojo 1.2.0** (definido en `pixi.toml`).
- Compilador C del sistema (`gcc` o `clang` con cabeceras de `libc`) para enlazar el binario nativo AOT con `mojo build`.

Instalación del entorno desde la carpeta `TEMA 2/Actividad II/Mojo`:

```bash
curl -fsSL https://pixi.sh/install.sh | sh
pixi install
```

## Compilación y ejecución

### Compilación a binario nativo AOT (recomendado)

```bash
pixi run mojo build benchmark_mojo.mojo -o benchmark_mojo
/usr/bin/time -v ./benchmark_mojo
```

### Ejecución directa (JIT)

```bash
pixi run mojo benchmark_mojo.mojo
```

Al terminar muestra los parámetros del entorno, el tiempo en milisegundos y *checksum* de cada corrida, y el promedio final para la tabla del informe.
