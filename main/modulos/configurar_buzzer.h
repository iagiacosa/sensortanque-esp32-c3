#ifndef CONFIGURAR_BUZZER_H
#define CONFIGURAR_BUZZER_H

#include <stdint.h>

//declaramos la funcion que prepara el pin del buzzer en C antes de empezar
void buzzer_gpio_init(void);

//avisamos al compilador de C que configurar_buzzer existe en otro lado (.S) 
extern void configurar_buzzer(int modo, int duracion_ms);

#endif