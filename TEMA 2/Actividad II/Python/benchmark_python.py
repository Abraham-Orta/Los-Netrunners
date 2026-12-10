import os
import platform
import time
import tracemalloc


def generar_matrices(n: int) -> tuple[list[list[float]], list[list[float]]]:
    """Genera dos matrices cuadradas deterministas de tamaño n x n."""
    a = [[((i * 31 + j * 17) % 100) / 10.0 for j in range(n)] for i in range(n)]
    b = [[((i * 13 + j * 29) % 100) / 10.0 for j in range(n)] for i in range(n)]
    return a, b


def multiplicar_matrices(
    a: list[list[float]], b: list[list[float]], n: int
) -> list[list[float]]:
    """Multiplicación densa O(n^3) en Python puro para carga intensiva de CPU."""
    c = [[0.0] * n for _ in range(n)]
    for i in range(n):
        fila_a = a[i]
        fila_c = c[i]
        for k in range(n):
            val_a = fila_a[k]
            if val_a != 0.0:
                fila_b = b[k]
                for j in range(n):
                    fila_c[j] += val_a * fila_b[j]
    return c


def ejecutar_benchmark(n: int = 300, repeticiones: int = 3) -> None:
    print("ESPECIFICACIONES DEL ENTORNO ")
    print(f"Lenguaje: Python {platform.python_version()} (CPython)")
    print(f"SO: {platform.system()} {platform.release()} ({platform.machine()})")
    print(f"Procesador: {platform.processor() or 'N/D'} | Núcleos lógicos: {os.cpu_count()}")
    print(f"Parámetros: Matriz {n}x{n} | Repeticiones: {repeticiones}\n")

    tiempos_ms = []
    memoria_pico_mb = 0.0
    checksum = 0.0

    for run in range(1, repeticiones + 1):
        tracemalloc.start()
        inicio = time.perf_counter()

        a, b = generar_matrices(n)
        c = multiplicar_matrices(a, b, n)
        checksum = sum(c[i][i] for i in range(n))

        fin = time.perf_counter()
        _, pico_bytes = tracemalloc.get_traced_memory()
        tracemalloc.stop()

        duracion_ms = (fin - inicio) * 1000.0
        pico_mb = pico_bytes / (1024 * 1024)
        tiempos_ms.append(duracion_ms)
        if pico_mb > memoria_pico_mb:
            memoria_pico_mb = pico_mb

        print(
            f"Ejecución {run}: {duracion_ms:.2f} ms | "
            f"Memoria pico: {pico_mb:.2f} MB | Checksum: {checksum:.2f}"
        )

    promedio_ms = sum(tiempos_ms) / len(tiempos_ms)
    print("\nRESULTADO FINAL PARA LA TABLA")
    print(f"Tiempo de Ejecución Promedio: {promedio_ms:.2f} ms")
    print(f"Consumo de Memoria Pico: {memoria_pico_mb:.2f} MB")


if __name__ == "__main__":
    ejecutar_benchmark(n=300, repeticiones=3)
