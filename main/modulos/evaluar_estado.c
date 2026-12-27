#include "evaluar_estado.h"

estado_critico_t evaluar_estado(float porcentaje){
    
    //verificamos si el nivel es critico (fuera de rango)
    if (porcentaje<NIVEL_BAJO || porcentaje>NIVEL_LLENO){
        //distinguimos entre nivel bajo y tanque lleno
        if (porcentaje<NIVEL_BAJO){
            return MODO_NIVEL_BAJO;
        }else{
            return MODO_TANQUE_LLENO;
        }

        //si no es critico devolvemos modo normal
    }else{
        return MODO_NORMAL;
    }
}

//devolvemos el string
const char *modo_a_texto(estado_critico_t modo) {
    switch (modo) {
        case MODO_NORMAL:      return "NORMAL";
        case MODO_NIVEL_BAJO:  return "NIVEL BAJO";
        case MODO_TANQUE_LLENO:return "TANQUE LLENO";
        default:               return "DESCONOCIDO";
    }
}
