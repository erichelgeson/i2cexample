#include "i2c.h"
#include <hardware/i2c.h>
#include "pico/stdlib.h"
#include "stdio.h"

void setup_i2c() {
    printf("setup_i2c\n");
    uint baudrate = i2c_init(i2c0, 1000000);
    printf("i2c_init() baudrate set to %d\n", baudrate);
    gpio_set_function(PICO_DEFAULT_I2C_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(PICO_DEFAULT_I2C_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(PICO_DEFAULT_I2C_SDA_PIN);
    gpio_pull_up(PICO_DEFAULT_I2C_SCL_PIN);
}
