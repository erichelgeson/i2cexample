#include "i2c.h"
#include <hardware/i2c.h>
#include <stdio.h>
#include <cstring>
#include "pico/stdlib.h"
#include "lib/ssd1306/ssd1306.h"

ssd1306_t ssd1306;

void screen_write(const char* message, int row, int x, bool clear) {
  if(clear) {
    ssd1306_clear(&ssd1306);
  }
  ssd1306_draw_string(&ssd1306, x, row * LETTER_HEIGHT, 1, message);
  ssd1306_show(&ssd1306);
}

void setup_i2c() {
  memset(&ssd1306,0,sizeof(ssd1306_t));
  printf("setup_i2c\n");
  uint baudrate = i2c_init(I2C_INST, I2C_SPEED);
  printf("i2c_init() baudrate set to %d\n", baudrate);
  gpio_set_function(PICO_DEFAULT_I2C_SDA_PIN, GPIO_FUNC_I2C);
  gpio_set_function(PICO_DEFAULT_I2C_SCL_PIN, GPIO_FUNC_I2C);
  gpio_pull_up(PICO_DEFAULT_I2C_SDA_PIN);
  gpio_pull_up(PICO_DEFAULT_I2C_SCL_PIN);
  // probe for screen/button/bluescsi
  bool screen_init = ssd1306_init(&ssd1306, SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_ADDRESS, I2C_INST);
  if(screen_init) {
    printf("ssd1306_init succeeded for i2c addr: 0x%02x\n", SCREEN_ADDRESS);
    screen_write("BlueSCSI!!", 0, 0, true);
  } else {
    printf("ssd1306_init failed for i2c addr: 0x%02x\n", SCREEN_ADDRESS);
  }
}
