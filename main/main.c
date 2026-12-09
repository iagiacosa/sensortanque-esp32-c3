#include <stdio.h> //para mostrar el resultado en consola
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "tanque_config.h"  //traemos la declaracion de ingresar_altura_tanque_cm()
#include "medir_pulso.h"  //traemos al declaracion de medir_pulso_ciclos()
#include "calculo_nivel.h" 

#define UMBRAL_TENDENCIA_PCT 2.0f


void app_main(void){
    printf("==Inicio del sistema de medicion de tanque ===\n");
    
    //modulo 1: pedimos y validamos la altura total del tanque
    int altura_total_cm=ingresar_altura_tanque_cm();
    printf("Altura total configurada: %d cm\n", altura_total_cm);

    //configuramos el GPIO4 y el GPIO3 antes de llamar al Assembler
    sensor_gpio_init();

    //estado hisotrico para calcular la tendencia
    float porcentaje_anterior=0.0f;
    bool tiene_lectura_previa=false;

    //hacemos un bucle de medicion
    while(1){
        //medimos el pulso echo en ciclos de CPU
        uint32_t ciclos=medir_pulso_ciclos();
        
        if (ciclos == 0) {
            printf("Sin eco / timeout en la medicion\n");
        } else {
            resultado_nivel_t estado= calcular_estado_liquido(
                ciclos,
                altura_total_cm,
                porcentaje_anterior,
                tiene_lectura_previa,
                UMBRAL_TENDENCIA_PCT
            );

            printf("Ciclos: %lu | Dist: %.1f cm | Agua: %.1f cm (%.1f%%) | Tendencia: %s\n",
                   (unsigned long)ciclos,
                   estado.distancia_cm,
                   estado.altura_agua_cm,
                   estado.porcentaje_llenado,
                   tendencia_a_texto(estado.tendencia));
            porcentaje_anterior=estado.porcentaje_llenado;
            tiene_lectura_previa=true;
        }

        // Deja respirar a FreeRTOS / IDLE para que no salte el watchdog
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

    // Próximos pasos del flujo (los iremos agregando uno por uno):
    // 3.2.4 Reportar por UART (C)
    // 3.2.5 Evaluar estado crítico (C)
    // 3.2.6 Configurar buzzer (Assembler)
    // 3.2.7 Gestionar demoras (C)

