#ifndef ESTADO_CRITICO_H
#define ESTADO_CRITICO_H

#define MODO_NORMAL 0
#define MODO_NIVEL_BAJO 1
#define MODO_TANQUE_LLENO 2

#define UMBRAL_NIVEL_BAJO_PCT 15.0f
#define UMBRAL_TANQUE_LLENO_PCT 95.0f

#include <stdbool.h>
#include <stdint.h>

//evalua el porcentaje de llenado y devuelve
//0=normal, 1=nivel bajo (<15%), 2=tanque lleno (>95%)
int evaluar_estado_critico(float porcentaje_llenado);

//transformamso el numero a un texto legible 
const char *modo_a_texto(int modo);

#endif