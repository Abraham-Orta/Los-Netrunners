use std::env;
use std::hint::black_box;
use std::thread;
use std::time::Instant;

fn generar_matrices(n: usize) -> (Vec<Vec<f64>>, Vec<Vec<f64>>) {
    let mut a = vec![vec![0.0_f64; n]; n];
    let mut b = vec![vec![0.0_f64; n]; n];

    for i in 0..n {
        for j in 0..n {
            a[i][j] = ((i * 31 + j * 17) % 100) as f64 / 10.0;
            b[i][j] = ((i * 13 + j * 29) % 100) as f64 / 10.0;
        }
    }

    (a, b)
}

fn multiplicar_matrices(a: &[Vec<f64>], b: &[Vec<f64>], n: usize) -> Vec<Vec<f64>> {
    let mut c = vec![vec![0.0_f64; n]; n];

    for i in 0..n {
        for k in 0..n {
            let val_a = a[i][k];
            if val_a != 0.0 {
                for j in 0..n {
                    c[i][j] += val_a * b[k][j];
                }
            }
        }
    }

    c
}

#[cfg(windows)]
fn obtener_memoria_pico_mb() -> f64 {
    use std::ffi::c_void;
    use std::mem::size_of;

    #[repr(C)]
    struct ProcessMemoryCounters {
        cb: u32,
        page_fault_count: u32,
        peak_working_set_size: usize,
        working_set_size: usize,
        quota_peak_paged_pool_usage: usize,
        quota_paged_pool_usage: usize,
        quota_peak_non_paged_pool_usage: usize,
        quota_non_paged_pool_usage: usize,
        pagefile_usage: usize,
        peak_pagefile_usage: usize,
    }

    extern "system" {
        fn GetCurrentProcess() -> *mut c_void;
        fn K32GetProcessMemoryInfo(
            process: *mut c_void,
            ppsmem_counters: *mut ProcessMemoryCounters,
            cb: u32,
        ) -> i32;
    }

    let mut counters = ProcessMemoryCounters {
        cb: size_of::<ProcessMemoryCounters>() as u32,
        page_fault_count: 0,
        peak_working_set_size: 0,
        working_set_size: 0,
        quota_peak_paged_pool_usage: 0,
        quota_paged_pool_usage: 0,
        quota_peak_non_paged_pool_usage: 0,
        quota_non_paged_pool_usage: 0,
        pagefile_usage: 0,
        peak_pagefile_usage: 0,
    };

    let ok = unsafe {
        K32GetProcessMemoryInfo(GetCurrentProcess(), &mut counters, counters.cb)
    };

    if ok != 0 {
        counters.peak_working_set_size as f64 / (1024.0 * 1024.0)
    } else {
        0.0
    }
}

#[cfg(target_os = "linux")]
fn obtener_memoria_pico_mb() -> f64 {
    if let Ok(status) = std::fs::read_to_string("/proc/self/status") {
        for line in status.lines() {
            if let Some(rest) = line.strip_prefix("VmHWM:") {
                if let Some(kb_str) = rest.split_whitespace().next() {
                    if let Ok(kb) = kb_str.parse::<f64>() {
                        return kb / 1024.0;
                    }
                }
            }
        }
    }
    0.0
}

#[cfg(not(any(windows, target_os = "linux")))]
fn obtener_memoria_pico_mb() -> f64 {
    0.0
}

fn ejecutar_benchmark(n: usize, repeticiones: usize) {
    let nucleos = thread::available_parallelism()
        .map(|p| p.get().to_string())
        .unwrap_or_else(|_| "N/D".to_string());

    println!("ESPECIFICACIONES DEL ENTORNO");
    println!("Lenguaje: Rust (Compilación nativa LLVM)");
    println!("SO: {} ({})", env::consts::OS, env::consts::ARCH);
    println!("Núcleos lógicos: {}", nucleos);
    println!("Parámetros: Matriz {}x{} | Repeticiones: {}\n", n, n, repeticiones);

    let mut tiempos_ms = Vec::with_capacity(repeticiones);
    let mut memoria_pico_mb = 0.0_f64;

    for run in 1..=repeticiones {
        let inicio = Instant::now();

        let (a, b) = generar_matrices(n);
        let c = multiplicar_matrices(&a, &b, n);
        let checksum: f64 = black_box((0..n).map(|i| c[i][i]).sum());

        let duracion_ms = inicio.elapsed().as_secs_f64() * 1000.0;
        let pico_mb = obtener_memoria_pico_mb();

        tiempos_ms.push(duracion_ms);
        if pico_mb > memoria_pico_mb {
            memoria_pico_mb = pico_mb;
        }

        println!(
            "Ejecución {}: {:.2} ms | Memoria pico: {:.2} MB | Checksum: {:.2}",
            run, duracion_ms, pico_mb, checksum
        );
    }

    let promedio_ms = tiempos_ms.iter().sum::<f64>() / tiempos_ms.len() as f64;
    println!("\nRESULTADO FINAL PARA LA TABLA");
    println!("Tiempo de Ejecución Promedio: {:.2} ms", promedio_ms);
    println!("Consumo de Memoria Pico: {:.2} MB", memoria_pico_mb);
}

fn main() {
    ejecutar_benchmark(300, 3);
}
