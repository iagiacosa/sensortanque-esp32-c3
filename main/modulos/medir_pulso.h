//extern le avisa a C que la funcion "medir_pulso_ciclos(void) "existe y devuelve un uint32_t

#ifndef MEDIR_PULSO_H
#define MEDIR_PULSO_H

#include <stdint.h>
#include "driver/gpio.h"

//configura GPIO4 (Trig) como salida en 0 y GPIO3 (ECHO) como entrada
void sensor_gpio_init(void);

//rutina de assembler 
//emite pulso trig de 10 us exactos y edvuelve la cantidad de ciclos de reloj que ECHO erstuvo en alto
extern uint32_t medir_pulso_ciclos(void);

#endif