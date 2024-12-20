#ifndef I2C_H
#define I2C_H
#include <stdint.h>

#define I2C_INST i2c_default ///i2c0
#define I2C_SPEED 400000

#define BLUESCSI_I2C_ADDRESS 0xBB
#define I2C_UNSET_ADDRESS 0x00

#define SCREEN_ADDRESS 0x3C
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define LETTER_HEIGHT 8

#define MAX_FILENAME_LEN 64
#define SCSI_DEVICES_NUM 7

#define FLASH_RANGE_SIZE 4096

void setup_i2c();
void display_ip(const char* ip);
void screen_write(const char* message, int row = 0, int x = 0, bool clear = false);
void ping_bluescsi();
bool bluescsi_connect();

typedef struct {
    char filename[MAX_FILENAME_LEN];
    unsigned int file_size_kb;
    uint8_t type; /** fixed, cd, etc */
    uint8_t reserved[8];
} bluescsi_images_t;

typedef struct {
    uint8_t rotary_encoder_address = I2C_UNSET_ADDRESS;
    uint8_t screen_address = SCREEN_ADDRESS;
    uint8_t button1_address = I2C_UNSET_ADDRESS;
    uint8_t button2_address = I2C_UNSET_ADDRESS;
    uint8_t button3_address = I2C_UNSET_ADDRESS;
    uint8_t button4_address = I2C_UNSET_ADDRESS;
    uint8_t button5_address = I2C_UNSET_ADDRESS;
    uint8_t button6_address = I2C_UNSET_ADDRESS;
    uint8_t button7_address = I2C_UNSET_ADDRESS;
} bluescsi_i2c_devices_t;

typedef struct {
    uint8_t toolbox_api_version = 0;
    char bluescsi_fw_version[MAX_FILENAME_LEN]{}; /**< 2024.12.01-dev\0 >*/
    char ssid[64]{};
    char key[64]{};
    char mode{}; /** initiator, target, bridge, etc. */
    uint8_t reserved[16]{};
    bluescsi_i2c_devices_t i2c_devices;
    bluescsi_images_t images[SCSI_DEVICES_NUM]{};
} bluescsi_data_t;

// void foo() { // 780
//   const int foobar = sizeof(bluescsi_data_t);
// }

#endif //I2C_H
