# Reto Evaluado — Ingeniería Inversa y Endurecimiento de Firmware IoT

**Equipo:** Los Netrunners  
**Asignatura:** Lenguajes y Compiladores (UNEG, 2026-II)  
**Proyecto:** Simulador de Firmware Embebido IoT (`NET-ENV-2026`)

## Contenido del repositorio

- `firmware_vulnerable.c`: Simulador de firmware con tres vulnerabilidades intencionales para análisis estático y decompilación en Ghidra:
  1. **CWE-798 — Credenciales incrustadas:** Usuario, contraseña, token API y disparador de backdoor almacenados en texto plano en la sección `.rodata`.
  2. **CWE-306 — Puerta trasera oculta:** La función `modo_mantenimiento_oculto` permite activar el relé y exponer el token interno sin autenticación mediante el usuario `__FACTORY_OVERRIDE__`.
  3. **CWE-120 — Desbordamiento de búfer en pila:** `verificar_acceso_admin` usa `strcpy` sin validar longitud sobre `marco.buffer_clave[24]`, permitiendo sobrescribir `marco.autenticado`.
- `firmware_corregido.c`: Versión endurecida que elimina credenciales en texto plano (aprovisionamiento externo por variables de entorno + hash FNV-1a 64-bit con sal y comparación en tiempo constante), remueve el backdoor, valida longitudes con `strnlen` (límite `MAX_INPUT_LEN = 32`), limpia memoria sensible y bloquea tras 3 intentos fallidos.
- `Makefile`: Automatiza la compilación de ambos binarios.

## Compilación

En Linux (con `gcc` y `make`):

```bash
make clean && make
```

En Windows (con MinGW):

```bash
mingw32-make clean && mingw32-make
```

Esto genera los ejecutables `firmware_vulnerable` (compilado con `-O0 -fno-stack-protector -Wall`) y `firmware_corregido` (compilado con `-O2 -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wall -Wextra`).

## Inspección estática rápida (antes de Ghidra)

```bash
# Extraer cadenas expuestas (credenciales, token y disparador del backdoor)
strings firmware_vulnerable

# Listar símbolos y direcciones de funciones
nm firmware_vulnerable

# Inspeccionar la tabla de símbolos ELF completa sin truncar nombres
readelf -sW firmware_vulnerable
```

## Pruebas de concepto (PoC)

### 1. Firmware vulnerable (`./firmware_vulnerable`)

- **Acceso con credenciales extraídas (CWE-798):**
  - Opción `2` → Usuario: `netrunner_admin` → Contraseña: `UNEG_IoT_2026#Master`
- **Activación del backdoor (CWE-306):**
  - Opción `2` → Usuario: `__FACTORY_OVERRIDE__`
- **Explotación de buffer overflow (CWE-120):**
  - Opción `2` → Usuario: `usuario_falso` → Contraseña: `AAAAAAAAAAAAAAAAAAAAAAAAAAAA` (28 caracteres; desborda `buffer_clave[24]` y sobrescribe `autenticado`)

### 2. Firmware corregido (`./firmware_corregido`)

Al repetir las entradas anteriores sobre `./firmware_corregido`, el backdoor no existe, el desbordamiento queda bloqueado por validación de longitud y el acceso administrativo permanece denegado mientras el dispositivo no esté aprovisionado mediante las variables de entorno:

- `IOT_PROVISIONED_USER`
- `IOT_PROVISIONED_SALT`
- `IOT_PROVISIONED_HASH` (hash FNV-1a de 64 bits en hexadecimal)
