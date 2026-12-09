#include "calculo_nivel.h"

//definimos por si no fueron definidas antes en otro archivo o en el compilador

#ifndef FREC_CPU_MHZ
#define FREC_CPU_MHZ 160.0f
#endif

#ifndef VEL_SONIDO_CM_POR_US
#define VEL_SONIDO_CM_POR_US 0.0343f
#endif

resultado_nivel_t calcular_estado_liquido(
    uint32_t ciclos_echo,
    int altura_tanque_cm,
    float porcentaje_anterior,
    bool tiene_lectura_previa,
    float umbral_tolerancia_pct
){
    //creamos una estructura resultado_nivel_t con valores seguros por defecto por si hay datos inalidos
    resultado_nivel_t res={
        .distancia_cm=0.0f,
        .altura_agua_cm=0.0f,
        .porcentaje_llenado=0.0f,
        .tendencia=TENDENCIA_ESTABLE,
        .tiene_lectura_previa=tiene_lectura_previa
    };

    //validamos para evitar divisiones por cero o mediciones sin eco
    if (altura_tanque_cm<=0 || ciclos_echo==0){
        return res;
    }

    //convertirmos los ciclos de reloj a microsegundos, 
    //multiplicamos por la velocidad y dividimos por 2 porque el ultrasonido va hasta el agua y vuelve
    float tiempo_us=(float)ciclos_echo/FREC_CPU_MHZ;
    res.distancia_cm=(tiempo_us*VEL_SONIDO_CM_POR_US)/2.0f;

    //restamos la distancia medida (del sensor al agua) a la altura total del tanque
    //y la acotamos entre 0 y la altura_tanque para que nunca de negativo ni supere el tanque
    float altura_agua=(float)altura_tanque_cm-res.distancia_cm;
    if (altura_agua<0.0f){
        altura_agua=0.0f;
    } else if (altura_agua>(float)altura_tanque_cm){
        altura_agua=(float)altura_tanque_cm;
    }
    res.altura_agua_cm=altura_agua;

    //calculamos el porcentaje y lo recortamos
    float porcentaje=(altura_agua/(float)altura_tanque_cm)*100;
    if (porcentaje<0.0f){
        porcentaje=0.0f;
    } else if (porcentaje>100.0f){
        porcentaje=100.0f;
    }
    res.porcentaje_llenado=porcentaje;

    //primero aseguramos que la tolerancia no sea negativa
    float tolerancia=(umbral_tolerancia_pct>=0.0f)?umbral_tolerancia_pct:0.0f;
    //si tiene lectura previa calcula la diferencioa 
    if (tiene_lectura_previa){
        float diferencia= res.porcentaje_llenado-porcentaje_anterior;
        if (diferencia>tolerancia){
            res.tendencia=TENDENCIA_SUBIENDO;
        } else if (diferencia<-tolerancia){
            res.tendencia=TENDENCIA_BAJANDO;
        } else {
            //si esta dentro de [-tolerancia,+tolerancia]
            res.tendencia=TENDENCIA_ESTABLE; 
        }
    } else {
        res.tendencia=TENDENCIA_ESTABLE;
    }
    return res;
}

//traducimos el valor a una cadena legibler para imprimirla facilmente por UART
const char *tendencia_a_texto(tendencia_liquido_t tendencia){
    switch (tendencia){
    case TENDENCIA_SUBIENDO:
        return "SUBIENDO";
    case TENDENCIA_BAJANDO:
        return "BAJANDO";
    case TENDENCIA_ESTABLE:
        return "ESTABLE";
    default:
        return "ESTABLE";
    }
}