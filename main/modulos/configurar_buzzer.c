#include "configurar_buzzer.h"
#include "driver/gpio.h"

#define BUZZER_GPIO GPIO_NUM_5

void buzzer_gpio_init(void) {
    gpio_reset_pin(BUZZER_GPIO);
    gpio_set_direction(BUZZER_GPIO, GPIO_MODE_OUTPUT);
    gpio_set_level(BUZZER_GPIO, 0);
}