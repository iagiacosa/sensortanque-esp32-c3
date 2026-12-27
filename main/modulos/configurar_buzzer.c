#include "configurar_buzzer.h"
#include "driver/gpio.h"


//fijamos el pin físico del buzzer en GPIO5
#define BUZZER_GPIO GPIO_NUM_5

void buzzer_gpio_init(void) {
    //limpiqamos configuraciones previas del pin
    gpio_reset_pin(BUZZER_GPIO);

    //configuramos como salida digital (habilita el registro de salida del chip para que dsp los W1TS/W1TC del .S tenganb efecto)
    gpio_set_direction(BUZZER_GPIO, GPIO_MODE_OUTPUT);

    //arrancamos en 0 (en silencio)
    gpio_set_level(BUZZER_GPIO, 0);
}