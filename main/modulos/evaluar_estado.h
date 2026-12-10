#ifndef EVALUAR_ESTADO_H
#define EVALUAR_ESTADO_H

typedef enum{
    MODO_NORMAL=0,
    MODO_NIVEL_BAJO=1,
    MODO_TANQUE_LLENO=2
} estado_critico_t;

estado_critico_t evaluar_estado(int porcentaje);

#endif