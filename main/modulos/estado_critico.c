#include "estado_critico.h"

int evaluar_estado_critico(float porcentaje_llenado){
    //verificamos si el porcentaje esta fuera de rango 
    bool es_critico=(porcentaje_llenado<UMBRAL_NIVEL_BAJO_PCT)|| (porcentaje_llenado>UMBRAL_TANQUE_LLENO_PCT);

    //si no es critico (nivel de agua seguro)
    if (!es_critico){
        return MODO_NORMAL; //0=normal
    }

    //si ay sabemos que es critico entonces  hacemos la distinciom
    if (porcentaje_llenado<UMBRAL_NIVEL_BAJO_PCT){
        return MODO_NIVEL_BAJO; //1=nivel baujo
    }

    return MODO_TANQUE_LLENO; //2=tanque llenmo
}

const char *modo_a_texto(int modo){
    switch(modo){
        case MODO_NIVEL_BAJO:
           return "NIVEL BAJO";
        case MODO_TANQUE_LLENO:
           return "TANQUE LLENO";
        case MODO_NORMAL:
        default:
           return "NORMAL";
    }
}