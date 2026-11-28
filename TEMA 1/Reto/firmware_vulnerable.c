/*
 * 
 *  Binario de prueba con vulnerabilidades intencionales (CWE-798, CWE-306, CWE-120)
 *  para análisis estático, extracción de cadenas y decompilación en Ghidra.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* [VULNERABILIDAD 1 - CWE-798]: Credenciales y llaves criptográficas incrustadas (Hardcoded)
 * Estas cadenas quedan almacenadas en texto plano en la sección .rodata del binario ELF. */
static const char *FW_VERSION       = "NET-ENV-FW-v1.0.4-arm-sim";
static const char *ADMIN_USER       = "netrunner_admin";
static const char *ADMIN_PASS       = "UNEG_IoT_2026#Master";
static const char *API_SECRET_TOKEN = "TOK-9948-SECRET-FW-KEY";
static const char *BACKDOOR_TRIGGER = "__FACTORY_OVERRIDE__";

typedef struct {
    float temperatura_c;
    float humedad_pct;
    int rele_activo;
} EstadoSensor;

/* [VULNERABILIDAD 2 - CWE-306]: Puerta trasera (Backdoor) de fábrica sin autenticación.
 * Un analista que decompile el binario descubrirá esta función oculta y la cadena activadora. */
void modo_mantenimiento_oculto(EstadoSensor *sensor) {
    printf("\n[ALERTA CRÍTICA - BACKDOOR ACTIVADO]\n");
    printf("Acceso de fábrica concedido sin credenciales.\n");
    printf("Token API interno expuesto: %s\n", API_SECRET_TOKEN);
    sensor->rele_activo = 1;
    printf("Relé de control forzado a estado: ACTIVO (1)\n");
}

int verificar_acceso_admin(const char *usuario_in, const char *clave_in) {
    /* [VULNERABILIDAD 3 - CWE-120]: Desbordamiento de búfer en pila (Stack Buffer Overflow).
     * El uso de strcpy sin verificación de longitud permite sobrescribir 'autenticado'. */
    struct {
        char buffer_clave[24];
        int autenticado;
    } marco;

    marco.autenticado = 0;
    strcpy(marco.buffer_clave, clave_in);

    if (strcmp(usuario_in, ADMIN_USER) == 0 &&
        strcmp(marco.buffer_clave, ADMIN_PASS) == 0) {
        marco.autenticado = 1;
    }

    return marco.autenticado;
}

void leer_telemetria(const EstadoSensor *sensor) {
    printf("\n--- TELEMETRÍA DEL NODO SENSOR (%s) ---\n", FW_VERSION);
    printf("Temperatura actual : %.2f °C\n", sensor->temperatura_c);
    printf("Humedad relativa   : %.2f %%\n", sensor->humedad_pct);
    printf("Estado del relé    : %s\n", sensor->rele_activo ? "ENCENDIDO" : "APAGADO");
}

int main(void) {
    EstadoSensor sensor = {26.4f, 61.8f, 0};
    char usuario[64];
    char clave[128];
    int opcion = 0;

    printf("====================================================\n");
    printf("  FIRMWARE IoT - NODO SENSOR AMBIENTAL (v1.0.4)     \n");
    printf("====================================================\n");

    while (1) {
        printf("\n1. Consultar telemetría\n");
        printf("2. Configuración administrativa (requiere clave)\n");
        printf("3. Salir\n");
        printf("Seleccione una opción: ");

        if (scanf("%d", &opcion) != 1) {
            break;
        }
        getchar(); /* Consumir salto de línea */

        if (opcion == 1) {
            leer_telemetria(&sensor);
        } else if (opcion == 2) {
            printf("Usuario: ");
            if (!fgets(usuario, sizeof(usuario), stdin)) break;
            usuario[strcspn(usuario, "\r\n")] = '\0';

            /* Activación de puerta trasera oculta */
            if (strcmp(usuario, BACKDOOR_TRIGGER) == 0) {
                modo_mantenimiento_oculto(&sensor);
                continue;
            }

            printf("Contraseña: ");
            if (!fgets(clave, sizeof(clave), stdin)) break;
            clave[strcspn(clave, "\r\n")] = '\0';

            if (verificar_acceso_admin(usuario, clave)) {
                printf("\n[OK] Acceso administrativo concedido.\n");
                sensor.rele_activo = !sensor.rele_activo;
                printf("Estado del relé conmutado a: %s\n",
                       sensor.rele_activo ? "ENCENDIDO" : "APAGADO");
            } else {
                printf("\n[ERROR] Credenciales inválidas.\n");
            }
        } else if (opcion == 3) {
            printf("Apagando nodo sensor...\n");
            break;
        } else {
            printf("Opción no válida.\n");
        }
    }

    return 0;
}
