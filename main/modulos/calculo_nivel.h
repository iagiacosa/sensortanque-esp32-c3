#ifndef CALCULO_NIVEL_H
#define CALCULO_NIVEL_H

#ifndef FREC_CPU_MHZ
#define FREC_CPU_MHZ 160.0f
#endif

//definimos la velocidad del sonido
#ifndef VEL_SONIDO_CM_POR_US
#define VEL_SONIDO_CM_POR_US 0.0343f
#endif

#include <stdbool.h>
#include <stdint.h>

//enumeramos los tres estados posibles de tendencia con valores explicitos
typedef enum{
    TENDENCIA_ESTABLE=0,
    TENDENCIA_SUBIENDO=1,
    TENDENCIA_BAJANDO=2
} tendencia_liquido_t;

//empaquetamos todo lo que devuelve el calculo en una sola estructura
typedef struct{
    float distancia_cm; //distancia del sensor a la superficie del agua
    float altura_agua_cm; //altura del liquido calculada segun el tanque
    float porcentaje_llenado; //porcentaje actual (del 0% al 100%)
    tendencia_liquido_t tendencia;
    bool tiene_lectura_previa; //indica si ya existia un porcentaje anterior valido
} resultado_nivel_t;

//calcula la distancia, la altura del agua, el porcentaje de llenado y tendencia
//a partir de los ciclos del pulso ECHO, la altura total del tanque, 
//el porcentaje previo y un umbral de toleracia
resultado_nivel_t calcular_estado_liquido(
    uint32_t ciclos_echo,
    int altura_tanque_cm,
    float porcentaje_anterior,
    bool tiene_lectura_previa,
    float umbral_tolerancia_pct
);

//funciuon para convertir el enum de tendencia a texto legible
const char *tendencia_a_texto(tendencia_liquido_t tendencia);

#endif

