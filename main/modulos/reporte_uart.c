#include "reporte_uart.h"

void reportar_estado_uart(float porcentaje_llenado, tendencia_liquido_t tendencia){
    //convertimos el valor del enum en su string correspondiente
    const char *texto_tendencia=tendencia_a_texto(tendencia);

    //enviamos el porcentaje y la tendencia con formato claro hacia el puerto UART
    printf("Porcentaje de llenado: %.1f%% | Tendencia: %s\r\n",porcentaje_llenado,texto_tendencia);
    
    //forzamos a vaciar el bufer de salida hacia la UART en ese momento, en vez de esperar a que se llene o se acumule
    fflush(stdout); 
}