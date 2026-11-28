# Reto Evaluado — Ingeniería Inversa, Análisis Estático y Endurecimiento de Firmware IoT

**Sistema simulado:** Nodo Sensor Ambiental IoT (`NET-ENV-2026`)

---

## 1. Descripción del proyecto

Este repositorio contiene dos versiones de un simulador de firmware embebido en C para prácticas de ingeniería inversa, decompilación y mitigación de vulnerabilidades:

| Archivo | Descripción |
| :--- | :--- |
| `firmware_vulnerable.c` | Firmware `v1.0.4` con tres vulnerabilidades intencionales (CWE-798, CWE-306 y CWE-120) compilado sin protecciones de pila. |
| `firmware_corregido.c` | Firmware `v2.0.0` endurecido que mitiga las tres fallas y se compila con protecciones del compilador. |
| `Makefile` | Automatiza la compilación y limpieza en **Linux** (`gcc` / `make`) y **Windows** (`MinGW` / `mingw32-make`). |

---

## 2. Resumen técnico de vulnerabilidades y mitigaciones

### 2.1. Credenciales incrustadas en texto plano (CWE-798)
- **Versión vulnerable (`firmware_vulnerable.c`):** Define cadenas literales en la sección `.rodata` (`ADMIN_USER`, `ADMIN_PASS`, `API_SECRET_TOKEN` y `BACKDOOR_TRIGGER`), legibles directamente con herramientas de análisis estático.
- **Versión corregida (`firmware_corregido.c`):** Elimina todas las credenciales y tokens del binario. La autenticación lee el aprovisionamiento desde variables de entorno (`IOT_PROVISIONED_USER`, `IOT_PROVISIONED_SALT`, `IOT_PROVISIONED_HASH`), deriva un hash FNV-1a de 64 bits con sal (`calcular_hash_con_sal`) y compara en tiempo constante (`comparacion_tiempo_constante`).

### 2.2. Puerta trasera oculta (CWE-306)
- **Versión vulnerable (`firmware_vulnerable.c`):** En `main`, si el usuario ingresado coincide con `__FACTORY_OVERRIDE__`, se ejecuta `modo_mantenimiento_oculto(&sensor)` sin solicitar contraseña, exponiendo `API_SECRET_TOKEN` y forzando `sensor->rele_activo = 1`.
- **Versión corregida (`firmware_corregido.c`):** Se elimina por completo la función `modo_mantenimiento_oculto` y cualquier bifurcación alternativa de acceso.

### 2.3. Desbordamiento de búfer en pila (CWE-120)
- **Versión vulnerable (`firmware_vulnerable.c`):** En `verificar_acceso_admin`, la estructura local `marco` coloca `char buffer_clave[24]` contiguo a `int autenticado`. El uso de `strcpy(marco.buffer_clave, clave_in)` sin validar longitud permite sobrescribir `marco.autenticado` con un valor distinto de cero y evadir la autenticación.
- **Versión corregida (`firmware_corregido.c`):** `verificar_acceso_admin_seguro` valida punteros nulos y comprueba longitudes máximas con `strnlen` frente a `MAX_INPUT_LEN` (`32`), limpia búferes sensibles en pila (`limpiar_memoria_segura`) y bloquea la interfaz tras `MAX_INTENTOS` (`3`).

---

## 3. Compilación

### Linux
```bash
make clean && make
```

### Windows (MinGW)
Desde CMD o PowerShell:
```bat
mingw32-make clean && mingw32-make
```
*(Si usás Git Bash o MSYS2, también podés ejecutar `make clean && make`.)*

**Banderas aplicadas por el `Makefile`:**
- `firmware_vulnerable`: `-O0 -fno-stack-protector -Wall` (preserva estructura de pila y facilita la lectura en Ghidra).
- `firmware_corregido`: `-O2 -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wall -Wextra` (y `-lssp` en Windows).

---

## 4. Inspección estática rápida (antes de Ghidra)

Ejecutá estos comandos sobre el binario vulnerable para recolectar evidencia inicial:

```bash
# 1. Extraer cadenas legibles almacenadas en el binario (.rodata)
strings firmware_vulnerable

# 2. Listar símbolos y direcciones de funciones/variables
nm firmware_vulnerable

# 3. Inspeccionar la tabla de símbolos ELF completa sin truncar nombres largos
readelf -sW firmware_vulnerable
```

**Qué deberías observar:**
- En `strings`: `netrunner_admin`, `UNEG_IoT_2026#Master`, `TOK-9948-SECRET-FW-KEY` y `__FACTORY_OVERRIDE__`.
- En `nm` / `readelf -sW`: los símbolos `modo_mantenimiento_oculto`, `verificar_acceso_admin`, `ADMIN_USER` y `ADMIN_PASS`.

---

## 5. Guía paso a paso de análisis y decompilación en Ghidra

### Paso 1: Importar y analizar el binario
1. Abrí Ghidra y creá un proyecto: **File → New Project → Non-Shared Project**.
2. Importá el ejecutable: **File → Import File...** (tecla `I`) y seleccioná `firmware_vulnerable` (o `firmware_vulnerable.exe` en Windows).
3. Confirmá el formato detectado (**ELF x86-64** en Linux / **PE x86-64** en Windows) y presioná **OK**.
4. Hacé doble clic sobre el binario en el proyecto para abrir **CodeBrowser**.
5. Cuando aparezca el aviso *"has not been analyzed. Would you like to analyze it now?"*, seleccioná **Yes** y luego **Analyze** con los analizadores por defecto.

### Paso 2: Evidenciar las tres vulnerabilidades en el Decompiler

1. **CWE-798 — Credenciales incrustadas**
   - Abrí **Window → Defined Strings**.
   - Localizá `netrunner_admin`, `UNEG_IoT_2026#Master`, `TOK-9948-SECRET-FW-KEY` y `__FACTORY_OVERRIDE__`.
   - Hacé clic en cualquiera de ellas y revisá sus referencias cruzadas (**XREF**) en el listado de ensamblador para saltar directo a las funciones que las referencian.

2. **CWE-306 — Puerta trasera oculta**
   - En el panel izquierdo **Symbol Tree → Functions**, abrí `main`.
   - En la ventana derecha (**Decompile**), ubicá la llamada a `strcmp` que compara la entrada de usuario con `"__FACTORY_OVERRIDE__"` y llama a `modo_mantenimiento_oculto(&sensor)`.
   - Abrí `modo_mantenimiento_oculto` en **Functions** para visualizar cómo expone `API_SECRET_TOKEN` y fuerza `rele_activo = 1` sin verificar credenciales.

3. **CWE-120 — Desbordamiento de búfer**
   - En **Symbol Tree → Functions**, abrí `verificar_acceso_admin`.
   - En el **Decompile**, observá la llamada `strcpy` copiando `param_2` sobre un arreglo local de 24 bytes ubicado junto a la variable entera `autenticado` en el stack.
   - *Recomendación para capturas del informe:* podés renombrar las variables locales reconstruidas (clic derecho sobre la variable → **Rename Variable**, tecla `L`) a `buffer_clave` y `autenticado` para contrastar lado a lado el código decompilado con `firmware_vulnerable.c`.

### Paso 3 (opcional): Comparativa con el binario endurecido
Importá `firmware_corregido` al mismo proyecto, ejecutá el análisis y revisá `verificar_acceso_admin_seguro` y **Defined Strings** para documentar que desaparecieron las credenciales en texto plano, `modo_mantenimiento_oculto` y las llamadas inseguras a `strcpy`.

---

## 6. Pruebas de concepto (PoC) y verificación

### En `./firmware_vulnerable`
1. **Login con credenciales extraídas (CWE-798):**
   - Opción `2` → Usuario: `netrunner_admin` → Contraseña: `UNEG_IoT_2026#Master`
   - Resultado esperado: `[OK] Acceso administrativo concedido.`
2. **Activación del backdoor (CWE-306):**
   - Opción `2` → Usuario: `__FACTORY_OVERRIDE__`
   - Resultado esperado: `[ALERTA CRÍTICA - BACKDOOR ACTIVADO]` y exposición de `TOK-9948-SECRET-FW-KEY`.
3. **Explotación del buffer overflow (CWE-120):**
   - Opción `2` → Usuario: `usuario_falso` → Contraseña: `AAAAAAAAAAAAAAAAAAAAAAAAAAAA` (28 caracteres)
   - Resultado esperado: sobrescribe `autenticado` en la pila y muestra `[OK] Acceso administrativo concedido.` pese a usar credenciales falsas.

### En `./firmware_corregido`
Al repetir las entradas de backdoor o desbordamiento sobre `./firmware_corregido`, el sistema rechaza la operación:
- Sin variables de entorno configuradas: `[SEGURIDAD] Dispositivo no aprovisionado. Acceso bloqueado.` y `[ERROR] Acceso denegado (1/3 intentos).`
- Al superar `MAX_INTENTOS` (`3`): `[BLOQUEO] Límite de intentos excedido. Interfaz bloqueada.`
- Para probar un inicio de sesión legítimo en la versión corregida, deben definirse las variables de entorno `IOT_PROVISIONED_USER`, `IOT_PROVISIONED_SALT` e `IOT_PROVISIONED_HASH` (hash FNV-1a de 64 bits en hexadecimal).