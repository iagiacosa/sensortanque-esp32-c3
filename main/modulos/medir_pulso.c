#include "medir_pulso.h"

void sensor_gpio_init(void) {
    //dejamos al GPIO4 (trig) como salida en 0
    gpio_reset_pin(GPIO_NUM_6); //limpiamos cualquier config previa
    gpio_set_direction(GPIO_NUM_6, GPIO_MODE_OUTPUT); //lo ponemos como salida
    gpio_set_level(GPIO_NUM_6, 0); //arrancamos en cero para que el pulso de disparo salga limpio

    //dejamos al GPIO3 (echo) como entrada 
    gpio_reset_pin(GPIO_NUM_7); //limpiamos configuracion previa
    gpio_set_direction(GPIO_NUM_7, GPIO_MODE_INPUT); //lo ponemos como entrada
    gpio_pulldown_en(GPIO_NUM_7); //activa una resistencia interna hacia masa para evita ruido flotante cuando no hay pulso
}