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
#define BLUESCSI_I2C_ADDRESS 0xBB
void ping_bluescsi() {
  uint8_t buffer[] = {0xB1}; // GET FILES b1
  uint8_t receive_buffer[4096] = {0};
  i2c_write_blocking(I2C_INST, BLUESCSI_I2C_ADDRESS, buffer, sizeof(buffer), true);
  printf("buffer: %s\n", buffer);
  // read size first
  i2c_read_blocking(I2C_INST, BLUESCSI_I2C_ADDRESS, receive_buffer, 1, true);
  auto size = receive_buffer[0];
  // read rest of data if avalible.
  printf("size: %d\n", size);
  i2c_read_blocking(I2C_INST, BLUESCSI_I2C_ADDRESS, receive_buffer, size - 1, true);
  for (unsigned int i = 0; i < (unsigned int)size - 1; i++) {
    printf("%c", receive_buffer[i]);
  }
}

bool g_screen_avalible = false;
int g_bluescsi_available = false;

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
  g_screen_avalible = ssd1306_init(&ssd1306, SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_ADDRESS, I2C_INST);
  if(g_screen_avalible) {
    printf("ssd1306_init succeeded for i2c addr: 0x%02x\n", SCREEN_ADDRESS);
    screen_write("BlueSCSI!!", 0, 0, true);
  } else {
    printf("ssd1306_init failed for i2c addr: 0x%02x\n", SCREEN_ADDRESS);
  }
//  uint8_t buffer[] = {0};
//  g_bluescsi_available = i2c_read_blocking_until(I2C_INST, BLUESCSI_I2C_ADDRESS, buffer, 1, true, 50);
//  if(g_bluescsi_available != PICO_ERROR_GENERIC) {
//    printf("BlueSCSI available at i2c addr: 0x%02x\n", BLUESCSI_I2C_ADDRESS);
//  } else {
//    printf("BlueSCSI not found at i2c addr: 0x%02x\n", BLUESCSI_I2C_ADDRESS);
//  }
}
