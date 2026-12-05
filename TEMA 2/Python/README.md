Benchmark en Python

Implementación en Python puro para la prueba de rendimiento de la Actividad II.

Qué hace el programa

El script `benchmark_python.py` multiplica dos matrices cuadradas densas de tamaño 300x300 (complejidad O(n^3)). Está hecho sin librerías externas en C como NumPy para medir el rendimiento real del intérprete CPython.

Para que R, Python, Rust y Mojo trabajen exactamente con los mismos datos y se pueda comprobar que todos calculan lo mismo:

 Matriz A: `((i * 31 + j * 17) % 100) / 10.0`
 Matriz B: `((i * 13 + j * 29) % 100) / 10.0`
 Checksum: suma de la diagonal principal de la matriz resultante `C` (para `n=300` el resultado exacto es `2201850.00`).

La multiplicación recorre las matrices en orden `i -> k -> j`. El programa hace 3 repeticiones, mide el tiempo con `time.perf_counter()` y rastrea el pico de memoria con `tracemalloc`.

Requisitos

 Python 3.10 o superior (por las anotaciones de tipo usadas en las funciones).
 No requiere dependencias externas ni compilación.

Ejecución

Desde la carpeta `TEMA 2/Python`:

En Windows:

```powershell
python benchmark_python.py
 ```

En Linux o WSL2:

```bash
python3 benchmark_python.py
```

Al terminar muestra los datos básicos del entorno, el tiempo y memoria de cada corrida, el checksum de verificación y el promedio final para la tabla del informe