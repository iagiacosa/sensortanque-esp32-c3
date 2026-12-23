#ifndef CONFIGURAR_BUZZER_H
#define CONFIGURAR_BUZZER_H

#include <stdint.h>

void buzzer_gpio_init(void);
extern void configurar_buzzer(int modo, int duracion_ms);

#endif