from std.time import perf_counter_ns


def generar_matrices(n: Int) -> Tuple[List[Float64], List[Float64]]:
    """Genera dos matrices cuadradas deterministas de tamaño n x n."""
    var total: Int = n * n
    var a = List[Float64](capacity=total)
    var b = List[Float64](capacity=total)

    for i in range(n):
        for j in range(n):
            a.append(Float64((i * 31 + j * 17) % 100) / 10.0)
            b.append(Float64((i * 13 + j * 29) % 100) / 10.0)

    return (a^, b^)


def multiplicar_matrices(
    a: List[Float64], b: List[Float64], n: Int
) -> List[Float64]:
    """Multiplicación densa O(n^3) en Mojo puro para carga intensiva de CPU."""
    var total: Int = n * n
    var c = List[Float64](capacity=total)
    for _ in range(total):
        c.append(0.0)

    for i in range(n):
        var fila_offset: Int = i * n
        for k in range(n):
            var val_a: Float64 = a[fila_offset + k]
            if val_a != 0.0:
                var b_offset: Int = k * n
                for j in range(n):
                    c[fila_offset + j] += val_a * b[b_offset + j]

    return c^


def main():
    var n: Int = 300
    var repeticiones: Int = 3
    var tiempo_total_ns: Int = 0

    print("=== ESPECIFICACIONES DEL ENTORNO ===")
    print("Lenguaje: Mojo 1.2.0 (MLIR + LLVM)")
    print("Parámetros: Matriz", n, "x", n, "| Repeticiones:", repeticiones)

    for run in range(1, repeticiones + 1):
        var inicio = perf_counter_ns()

        var matrices = generar_matrices(n)
        var c = multiplicar_matrices(matrices[0], matrices[1], n)

        var checksum: Float64 = 0.0
        for i in range(n):
            checksum += c[i * n + i]

        var fin = perf_counter_ns()
        var duracion_ns = fin - inicio
        var duracion_ms = Float64(duracion_ns) / 1_000_000.0
        tiempo_total_ns += duracion_ns

        print(
            "Ejecución",
            run,
            ":",
            duracion_ms,
            "ms | Checksum:",
            checksum,
        )

    var promedio_ms = Float64(tiempo_total_ns) / Float64(repeticiones) / 1_000_000.0
    print("\n=== RESULTADO FINAL PARA LA TABLA ===")
    print("Tiempo de Ejecución Promedio (ms):", promedio_ms)
