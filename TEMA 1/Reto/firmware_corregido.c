/*
 *  Versión mitigada que erradica credenciales incrustadas (CWE-798),
 *  elimina puertas traseras (CWE-306) y previene desbordamientos (CWE-120).
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define MAX_INPUT_LEN 32
#define MAX_INTENTOS  3

static const char *FW_VERSION = "NET-ENV-FW-v2.0.0-hardened";

typedef struct {
    float temperatura_c;
    float humedad_pct;
    int rele_activo;
} EstadoSensor;

/* Función de limpieza segura en memoria para evitar residuos sensibles en pila */
static void limpiar_memoria_segura(void *ptr, size_t len) {
    volatile unsigned char *p = (volatile unsigned char *)ptr;
    while (len--) {
        *p++ = 0;
    }
}

/* Derivación criptográfica ligera (FNV-1a 64-bit con sal) para comparación sin texto plano */
static uint64_t calcular_hash_con_sal(const char *entrada, const char *sal) {
    uint64_t hash = 14695981039346656037ULL;
    const uint64_t primo = 1099511628211ULL;

    for (size_t i = 0; sal[i] != '\0'; i++) {
        hash ^= (unsigned char)sal[i];
        hash *= primo;
    }
    for (size_t i = 0; entrada[i] != '\0'; i++) {
        hash ^= (unsigned char)entrada[i];
        hash *= primo;
    }
    return hash;
}

/* Comparación en tiempo constante para mitigar ataques de temporización */
static int comparacion_tiempo_constante(uint64_t a, uint64_t b) {
    uint64_t diff = a ^ b;
    return diff == 0;
}

/* [MITIGACIÓN CWE-798 y CWE-120]:
 * - No existen contraseñas ni tokens incrustados en el binario.
 * - El hash esperado y la sal se aprovisionan externamente desde almacenamiento seguro
 *   (simulado mediante variables de entorno del sistema embebido).
 * - Se valida estrictamente la longitud de entrada antes de procesar. */
int verificar_acceso_admin_seguro(const char *usuario_in, const char *clave_in) {
    if (usuario_in == NULL || clave_in == NULL) {
        return 0;
    }

    size_t len_user = strnlen(usuario_in, MAX_INPUT_LEN + 1);
    size_t len_pass = strnlen(clave_in, MAX_INPUT_LEN + 1);

    if (len_user == 0 || len_user > MAX_INPUT_LEN ||
        len_pass == 0 || len_pass > MAX_INPUT_LEN) {
        return 0;
    }

    const char *env_user = getenv("IOT_PROVISIONED_USER");
    const char *env_salt = getenv("IOT_PROVISIONED_SALT");
    const char *env_hash = getenv("IOT_PROVISIONED_HASH");

    if (!env_user || !env_salt || !env_hash) {
        fprintf(stderr, "[SEGURIDAD] Dispositivo no aprovisionado. Acceso bloqueado.\n");
        return 0;
    }

    if (strncmp(usuario_in, env_user, MAX_INPUT_LEN) != 0) {
        return 0;
    }

    uint64_t hash_calculado = calcular_hash_con_sal(clave_in, env_salt);
    uint64_t hash_esperado  = strtoull(env_hash, NULL, 16);

    return comparacion_tiempo_constante(hash_calculado, hash_esperado);
}

void leer_telemetria(const EstadoSensor *sensor) {
    printf("\n--- TELEMETRÍA SEGURA DEL NODO (%s) ---\n", FW_VERSION);
    printf("Temperatura actual : %.2f °C\n", sensor->temperatura_c);
    printf("Humedad relativa   : %.2f %%\n", sensor->humedad_pct);
    printf("Estado del relé    : %s\n", sensor->rele_activo ? "ENCENDIDO" : "APAGADO");
}

int main(void) {
    EstadoSensor sensor = {26.4f, 61.8f, 0};
    char usuario[MAX_INPUT_LEN + 2];
    char clave[MAX_INPUT_LEN + 2];
    int opcion = 0;
    int intentos_fallidos = 0;

    printf("====================================================\n");
    printf("  FIRMWARE IoT ENDURECIDO - NODO SENSOR (v2.0.0)    \n");
    printf("====================================================\n");

    while (1) {
        printf("\n1. Consultar telemetría\n");
        printf("2. Configuración administrativa autenticada\n");
        printf("3. Salir\n");
        printf("Seleccione una opción: ");

        if (scanf("%d", &opcion) != 1) {
            break;
        }
        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        if (opcion == 1) {
            leer_telemetria(&sensor);
        } else if (opcion == 2) {
            if (intentos_fallidos >= MAX_INTENTOS) {
                printf("\n[BLOQUEO] Límite de intentos excedido. Interfaz bloqueada.\n");
                continue;
            }

            /* [MITIGACIÓN CWE-306]: Se eliminó por completo la puerta trasera de fábrica */
            printf("Usuario: ");
            if (!fgets(usuario, sizeof(usuario), stdin)) break;
            usuario[strcspn(usuario, "\r\n")] = '\0';

            printf("Contraseña: ");
            if (!fgets(clave, sizeof(clave), stdin)) break;
            clave[strcspn(clave, "\r\n")] = '\0';

            int acceso = verificar_acceso_admin_seguro(usuario, clave);
            limpiar_memoria_segura(clave, sizeof(clave));

            if (acceso) {
                intentos_fallidos = 0;
                printf("\n[OK] Autenticación verificada correctamente.\n");
                sensor.rele_activo = !sensor.rele_activo;
                printf("Estado del relé conmutado a: %s\n",
                       sensor.rele_activo ? "ENCENDIDO" : "APAGADO");
            } else {
                intentos_fallidos++;
                printf("\n[ERROR] Acceso denegado (%d/%d intentos).\n",
                       intentos_fallidos, MAX_INTENTOS);
            }

            limpiar_memoria_segura(usuario, sizeof(usuario));
        } else if (opcion == 3) {
            printf("Apagando nodo sensor de forma segura...\n");
            break;
        } else {
            printf("Opción no válida.\n");
        }
    }

    return 0;
}
