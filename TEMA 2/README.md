# Tema 2

**Los lenguajes de programación:** Paradigmas, propósito, estructuras morfológicas y sintácticas, benchmarking en procesamiento intensivo y diseño de un Lenguaje de Dominio Específico (DSL).

## Material del Tema 2 (Google Drive)

En la siguiente carpeta compartida de Google Drive se encuentran el **informe de investigación** y los **4 videos de defensa individual unidos en un solo video** correspondientes al Tema 2:

- [Carpeta de Google Drive — Tema 2 (Los Netrunners)](https://drive.google.com/drive/folders/1GtPAhHqNczC121na4v_EMLBYH8gsx7HC?usp=sharing)

> **Nota:** La **Actividad I** (*Matriz Descriptiva y Análisis Paradigmático*) se encuentra desarrollada íntegramente en el informe de investigación disponible en la carpeta de Google Drive.

## Contenido en este repositorio

- [`Actividad II/`](./Actividad%20II/): Implementaciones independientes del benchmark de multiplicación de matrices densas `300x300` ($O(n^3)$, checksum diagonal `2201850.00`) con sus respectivos `README.md` de compilación y ejecución:
  - [`Mojo/`](./Actividad%20II/Mojo/) — Compilación nativa AOT (MLIR + LLVM)
  - [`Python/`](./Actividad%20II/Python/) — Intérprete CPython puro
  - [`R/`](./Actividad%20II/R/) — GNU R interpretado / Bytecode VM
  - [`Rust/`](./Actividad%20II/Rust/) — Compilación nativa (LLVM)
- [`Actividad III/`](./Actividad%20III/): Programas escritos en el DSL **Boggs** para sistemas ciberfísicos de vuelo y control de drones:
  - [`EscenarioA.ggs`](./Actividad%20III/EscenarioA.ggs) — Evasión dinámica de obstáculos y gestión crítica de batería en ruta
  - [`EscenarioB.ggs`](./Actividad%20III/EscenarioB.ggs) — Misión de entrega y respuesta en entorno variable
