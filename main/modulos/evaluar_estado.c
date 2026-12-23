#include "evaluar_estado.h"

#define NIVEL_BAJO 15
#define NIVEL_LLENO 95

estado_critico_t evaluar_estado(float porcentaje){
    
    // verificamos si el nivel es critico
    if (porcentaje < NIVEL_BAJO || porcentaje > NIVEL_LLENO){

        // distinguimos entre nivel bajo y tanque lleno
        if (porcentaje < NIVEL_BAJO){
            return MODO_NIVEL_BAJO;
        }else{
            return MODO_TANQUE_LLENO;
        }

    }else{
        return MODO_NORMAL;
    }
}

const char *modo_a_texto(estado_critico_t modo) {
    switch (modo) {
        case MODO_NORMAL:       return "NORMAL";
        case MODO_NIVEL_BAJO:  return "NIVEL BAJO";
        case MODO_TANQUE_LLENO: return "TANQUE LLENO";
        default:                return "DESCONOCIDO";
    }
}
