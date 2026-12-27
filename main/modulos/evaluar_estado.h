#ifndef EVALUAR_ESTADO_H
#define EVALUAR_ESTADO_H

//definimos los macros de umbral
#define NIVEL_BAJO 15
#define NIVEL_LLENO 95

//definimos los tres modos con valores enteros explicitos
typedef enum{
    MODO_NORMAL=0,
    MODO_NIVEL_BAJO=1,
    MODO_TANQUE_LLENO=2
} estado_critico_t;

//evalua el porcentaje y devuelve el modo
estado_critico_t evaluar_estado(float porcentaje);

//convierte el enum a un string que se pueda leer
const char *modo_a_texto(estado_critico_t modo);

#endif