#include "reporte_uart.h"
#include <stdio.h>

void reportar_estado_uart(float porcentaje_llenado, tendencia_liquido_t tendencia){
    const char *texto_tendencia=tendencia_a_texto(tendencia);

    //enviamos el porcentaje y la tendencia con formato claro hacia el puerto UART
    printf("Porcentaje de llenado: %.1f%% | Tendencia: %s\r\n",porcentaje_llenado,texto_tendencia);
    fflush(stdout);
}