#include "medir_pulso.h"
#include "driver/gpio.h"

void sensor_gpio_init(void) {
    //dejamos al GPIO4 (trig) como salida en 0
    gpio_reset_pin(GPIO_NUM_4);
    gpio_set_direction(GPIO_NUM_4, GPIO_MODE_OUTPUT);
    gpio_set_level(GPIO_NUM_4, 0);

    //dejamos al GPIO3 (echo) como entrada con pulldown antes de llamar al codigo en assembler
    gpio_reset_pin(GPIO_NUM_3);
    gpio_set_direction(GPIO_NUM_3, GPIO_MODE_INPUT);
    gpio_pulldown_en(GPIO_NUM_3); // Evita ruido flotante cuando no hay pulso
}