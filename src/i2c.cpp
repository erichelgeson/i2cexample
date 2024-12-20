#include "i2c.h"
#include <hardware/i2c.h>
#include <stdio.h>
#include <string.h>
#include <cstring>
#include "pico/stdlib.h"
#include "lib/ssd1306/ssd1306.h"
#include <hardware/flash.h>
#include <hardware/sync.h>

ssd1306_t ssd1306;

void screen_write(const char* message, int row, int x, bool clear) {
  if(clear) {
    ssd1306_clear(&ssd1306);
  }
  ssd1306_draw_string(&ssd1306, x, row * LETTER_HEIGHT, 1, message);
  ssd1306_show(&ssd1306);
}

void ping_bluescsi() {
  uint8_t buffer[] = {0xB1}; // GET FILES b1
  uint8_t receive_buffer[4096] = {0};
  i2c_write_blocking(I2C_INST, BLUESCSI_I2C_ADDRESS, buffer, sizeof(buffer), true);
  printf("buffer: %p\n", buffer);
  // read size first
  i2c_read_blocking(I2C_INST, BLUESCSI_I2C_ADDRESS, receive_buffer, 1, true);
  const auto size = receive_buffer[0];
  // read rest of data if available.
  printf("size: %d\n", size);
  i2c_read_blocking(I2C_INST, BLUESCSI_I2C_ADDRESS, receive_buffer, size - 1, true);
  for (uint8_t i = 0; i < size - 1; i++) {
    printf("%c", receive_buffer[i]);
  }
}
bool g_screen_available = false;
int g_bluescsi_available = false;
bluescsi_data_t g_bluescsi_data;

void populate_bluescsi_data(bluescsi_data_t *data) {
  strcpy(data->bluescsi_fw_version, "2024.12.01-dev");

  strcpy(data->ssid, "MyWiFiNetwork");
  strcpy(data->key, "mysecretpassword123");

  data->i2c_devices.rotary_encoder_address = 0x40;
  data->i2c_devices.rotary_encoder_address = 0x40;
  data->i2c_devices.screen_address = 0x3C;
  data->i2c_devices.button1_address = 0x44;
  data->i2c_devices.button2_address = 0x45;
  data->i2c_devices.button3_address = 0x46;
  data->i2c_devices.button4_address = 0x47;
  data->i2c_devices.button5_address = 0x48;
  data->i2c_devices.button6_address = 0x49;
  data->i2c_devices.button7_address = 0x4A;

  for (int i = 0; i < SCSI_DEVICES_NUM; i++) {
    sprintf(data->images[i].filename, "image_%d.hda", i);
    data->images[i].file_size_kb = 1024 + i * 10; // Example size
    data->images[i].type = 'h' + (i % 26); // Cycle through letters 'h' to 'z'
  }
}

/**
* save settings in flash
*/
void save_settings(const uint8_t *data) {
  extern char __flash_binary_end;
  unsigned int flashAddress = (__flash_binary_end + FLASH_RANGE_SIZE) & 0xfffff000;
  uint32_t flashOffset = flashAddress - XIP_BASE;
  printf("Saving settings... flashOffset: %lu\n", flashOffset);

  uint32_t ints = save_and_disable_interrupts();
  flash_range_erase(flashOffset, FLASH_RANGE_SIZE);
  flash_range_program(flashOffset, data, FLASH_RANGE_SIZE);
  restore_interrupts(ints);
  printf("Saving settings done\n");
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
  //  uint8_t buffer[] = {0};
  //  g_bluescsi_available = i2c_read_blocking_until(I2C_INST, BLUESCSI_I2C_ADDRESS, buffer, 1, true, 50);
  //  if(g_bluescsi_available != PICO_ERROR_GENERIC) {
  //    printf("BlueSCSI available at i2c addr: 0x%02x\n", BLUESCSI_I2C_ADDRESS);
  //  } else {
  //    printf("BlueSCSI not found at i2c addr: 0x%02x\n", BLUESCSI_I2C_ADDRESS);
  //  }
  g_screen_available = ssd1306_init(&ssd1306, SCREEN_WIDTH, SCREEN_HEIGHT, g_bluescsi_data.i2c_devices.screen_address, I2C_INST);
  if(g_screen_available) {
    printf("ssd1306_init succeeded for i2c addr: 0x%02x\n", SCREEN_ADDRESS);
    screen_write("BlueSCSI Web Toolbox", 0, 0, true);
    populate_bluescsi_data(&g_bluescsi_data);
    printf("Firmware version: %s\n", g_bluescsi_data.bluescsi_fw_version);
    printf("SSID: %s\n", g_bluescsi_data.ssid);
    printf("I2C Rotary Encoder Address: 0x%02X\n", g_bluescsi_data.i2c_devices.rotary_encoder_address);
    for (int i = 0; i < SCSI_DEVICES_NUM; i++) {
      printf("%d - %s - %d - %dkb\n", i, g_bluescsi_data.images[i].filename, g_bluescsi_data.images[i].type, g_bluescsi_data.images[i].file_size_kb);
    }
//    save_settings((const uint8_t*)&g_bluescsi_data);
  } else {
    printf("ssd1306_init failed for i2c addr: 0x%02x\n", g_bluescsi_data.i2c_devices.screen_address);
  }

}
