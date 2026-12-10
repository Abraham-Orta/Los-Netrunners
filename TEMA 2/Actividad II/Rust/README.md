# Benchmark en Rust

Implementación en Rust nativo (sin dependencias externas) para la prueba de rendimiento de la Actividad II.

## Qué hace el programa

El programa `src/main.rs` multiplica dos matrices cuadradas densas de tamaño 300x300 (complejidad $O(n^3)$) utilizando únicamente la biblioteca estándar (`std`) y compilación nativa con LLVM.

Para que R, Python, Rust y Mojo trabajen exactamente con los mismos datos y se pueda comprobar que todos calculan lo mismo:

- **Matriz A:** `((i * 31 + j * 17) % 100) / 10.0`
- **Matriz B:** `((i * 13 + j * 29) % 100) / 10.0`
- **Checksum:** suma de la diagonal principal de la matriz resultante `C` (para `n=300` el resultado exacto es `2201850.00`).

La multiplicación recorre las matrices en orden `i -> k -> j`. El programa hace 3 repeticiones, mide el tiempo con `std::time::Instant::now()` y consulta el consumo de memoria pico del proceso directamente desde el sistema operativo (`K32GetProcessMemoryInfo` en Windows, `/proc/self/status` `VmHWM` en Linux).

## Requisitos

- **Rust** (`rustc` y `cargo`, edición 2021 o superior).
- No requiere crates externos.

## Compilación y ejecución

Desde la carpeta `TEMA 2/Rust`:

Se recomienda compilar en modo `--release` para activar las optimizaciones de LLVM:

```powershell
cargo run --release
```

O compilar directamente con `rustc`:

```powershell
rustc -O src/main.rs -o benchmark_rust.exe
.\benchmark_rust.exe
```

En Linux o WSL2:

```bash
cargo run --release
```

Al terminar muestra los datos básicos del entorno, el tiempo y memoria de cada corrida, el checksum de verificación y el promedio final para la tabla del informe.
