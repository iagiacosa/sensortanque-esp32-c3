
#include "demoras_temporales.h"

#define DEMORA_NORMAL_MS  300000
#define DEMORA_CRITICA_MS 60000

extern void configurar_buzzer(int modo, int duracion_ms);

void demoras_temporales(estado_critico_t estado) {
    if (estado == MODO_NORMAL) {
        configurar_buzzer(estado, DEMORA_NORMAL_MS);
    } else {
        configurar_buzzer(estado, DEMORA_CRITICA_MS);
    }
}
