#include <stdio.h> //para mostrar el resultado en consola
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "tanque_config.h"  //traemos la declaracion de ingresar_altura_tanque_cm()
#include "medir_pulso.h"  //traemos al declaracion de medir_pulso_ciclos()

#define FREC_CPU_MHZ 160.0f //frecuencia 
#define VEL_SONIDO_CM_POR_US 0.0343f //velocidad del sonido

static float calcular_nivel_agua_cm(int altura_tanque_cm, float distancia_cm) {
    float nivel = (float)altura_tanque_cm - distancia_cm;
    if (nivel < 0.0f) {
        return 0.0f;
    }
    if (nivel > (float)altura_tanque_cm) {
        return (float)altura_tanque_cm;
    }
    return nivel;
}

void app_main(void){
    printf("==Inicio del sistema de medicion de tanque ===\n");
    
    //modulo 1: pedimos y validamos la altura total del tanque
    int altura_total_cm=ingresar_altura_tanque_cm();
    printf("Altura total configurada: %d cm\n", altura_total_cm);

    //configuramos el GPIO4 y el GPIO3 antes de llamar al Assembler
    sensor_gpio_init();

    //hacemos un bucle de medicion
    while(1){
        uint32_t ciclos=medir_pulso_ciclos();
        
        if (ciclos == 0) {
            printf("Sin eco / timeout en la medicion\n");
        } else {
            float tiempo_us = (float)ciclos / FREC_CPU_MHZ;
            float distancia_cm = (tiempo_us * VEL_SONIDO_CM_POR_US) / 2.0f;
            float nivel_agua_cm = calcular_nivel_agua_cm(altura_total_cm, distancia_cm);
            float porcentaje = (nivel_agua_cm / (float)altura_total_cm) * 100.0f;

            printf("Ciclos: %lu | Eco: %.1f us | Dist: %.1f cm | Agua: %.1f cm (%.0f%%)\n",
                   (unsigned long)ciclos,
                   tiempo_us,
                   distancia_cm,
                   nivel_agua_cm,
                   porcentaje);
        }

        // Deja respirar a FreeRTOS / IDLE para que no salte el watchdog
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

    // Próximos pasos del flujo (los iremos agregando uno por uno):
    // 3.2.2 Medir respuesta del sensor (Assembler)
    // 3.2.3 Calcular distancia, porcentaje y tendencia (C)
    // 3.2.4 Reportar por UART (C)
    // 3.2.5 Evaluar estado crítico (C)
    // 3.2.6 Configurar buzzer (Assembler)
    // 3.2.7 Gestionar demoras (C)

