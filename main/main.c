#include "modulos/tanque_config.h" //traemos la declaracion de ingresar_altura_tanque_cm()
#include <stdio.h> //para mostrar el resultado en consola

void app_main(void){
    printf("==Inicio del sistema de medicion de tanque ===\n");
    
    //modulo 1: pedimos y validamos la altura total del tanque
    int altura_total_cm=ingresar_altura_tanque_cm();

    printf("Altura total configurada: %d cm\n", altura_total_cm);

    // Próximos pasos del flujo (los iremos agregando uno por uno):
    // 3.2.2 Medir respuesta del sensor (Assembler)
    // 3.2.3 Calcular distancia, porcentaje y tendencia (C)
    // 3.2.4 Reportar por UART (C)
    // 3.2.5 Evaluar estado crítico (C)
    // 3.2.6 Configurar buzzer (Assembler)
    // 3.2.7 Gestionar demoras (C)

}