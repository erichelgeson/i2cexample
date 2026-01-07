/**
 * Copyright (c) Eric Helgeson 2024
 * All rights reserved.
 */

#ifndef I2C_H
#define I2C_H
#include <stdint.h>

#define I2C_INST i2c_default ///i2c0
#define I2C_SPEED 1000000

// Use same GPIO pins as BlueSCSI.
#define GPIO_I2C_SDA 16
#define GPIO_I2C_SCL 17

#define BLUESCSI_I2C_ADDRESS 0xBB
#define I2C_UNSET_ADDRESS 0x00

#define SCREEN_ADDRESS 0x3C
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define LETTER_HEIGHT 8

#define MAX_FILENAME_LEN 64
#define SCSI_DEVICES_NUM 7

#define FLASH_RANGE_SIZE 4096
#define I2C_BUFFER_SIZE 4096
#define I2C_CMD_PING 0x00
#define I2C_CMD_BLUESCSI_STATUS_0xB0 0xB0
#define I2C_OPTION_REFRESH_ALL 0x00
#define I2C_OPTION_REFRESH_IMAGES 0x01
#define I2C_OPTION_REFRESH_I2C_DEVICES 0x02
#define I2C_CMD_BLUESCSI_DRIVE_ENABLEDISABLE_0xB1 0xB1
#define I2C_CMD_BLUESCSI_FILE_RENAME_0xB2 0xB2
#define MAX_MOVE_PATHS 3
#define MAX_MOVE_SEND_LEN (((MAX_FILENAME_LEN * MAX_MOVE_PATHS) * 2) + 2)
#define I2C_CMD_BLUESCSI_DRIVE_EJECT_0xB3 0xB3
#define I2C_TIMEOUT (5 * 1000)
#define SCSI_ID_MASK 0x7F
#define I2C_CMD_BLUESCSI_INI_0xB4 0xB4
#define OPTION1_TRUE 10000000
#define I2C_CMD_BLUESCSI_LOG_0xB5 0xB5
#define I2C_CMD_BLUESCSI_RESTART_0xB6 0xB6
#define I2C_CMD_BLUESCSI_DRIVE_CREATE_0xB7 0xB7
#define I2C_CMD_BLUESCSI_DEBUG_0xB8 0xB8
#define I2C_CMD_BLUESCSI_RELOAD_0xB9 0xB9
#define I2C_CMD_BLUESCSI_SEND_LOG_0xBA 0xBA
#define I2C_CMD_BLUESCSI_DIR_0xBB 0xBB

struct file_entry_flags {
    bool is_dir:1;
    bool is_open:1;
    bool is_contiguous:1;
    uint8_t reserved:5;
};
struct file_entry {
    char name[MAX_FILENAME_LEN];
    uint64_t size;
    file_entry_flags flags;
};

constexpr uint8_t ping[] = {I2C_CMD_PING}; // Ping

void setup_i2c();
void display_ip(const char* ip);
void screen_write(const char* message, int row = 0, int x = 0, bool clear = false);
void ping_bluescsi();
void bluescsi_drive_eject(uint8_t scsi_id);
void populate_bluescsi_data(uint8_t refresh_type = I2C_OPTION_REFRESH_ALL);
bool bluescsi_connect();
void bluescsi_drive_create(uint8_t scsi_id, uint16_t size_mb);
void bluescsi_restart(bool to_bootloader);
void bluescsi_log(uint8_t *buf);
void bluescsi_debug(uint8_t scsi_id_mask, bool enable);
void bluescsi_reload();
void bluescsi_log_to_client(char *message, bool print_local = true);
int bluescsi_dir(const char* dir, file_entry* entries, int max_entries);


typedef enum {
    TARGET = 0,
    INITIATOR = 1,
    BRIDGE = 2,
} bluescsi_mode_t;

typedef enum
{
    FIXED,
    REMOVEABLE,
    OPTICAL,
    FLOPPY_14MB,
    MO,
    SEQUENTIAL,
    NETWORK,
    ZIP100,
} bluescsi_drive_type_t;

typedef enum
{
    QUIRKS_NONE = 0,
    QUIRKS_APPLE = 1,
    QUIRKS_OMTI = 2,
    QUIRKS_XEBEC = 4,
    QUIRKS_VMS = 8,
    QUIRKS_X68000 = 16,
} bluescsi_quirks_t;

struct image_fields {
    uint8_t image_directory:1;
    uint8_t is_raw:1;
    uint8_t reserved:6;
};

struct bluescsi_flags {
    uint8_t debug_enabled:1;
    bluescsi_mode_t mode:2;
    uint8_t wifi:1;
    uint8_t reserved:4;
};

typedef struct {
    char filename[MAX_FILENAME_LEN];
    unsigned int file_size_kb;
    bluescsi_drive_type_t type; /** fixed, cd, etc */
    bluescsi_quirks_t quirks;
    image_fields fields;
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
    char platform[9]; /** BlueSCSI */
    char bluescsi_fw_version[15]{}; /**< 2024.12.01-dev\0 >*/
    char ssid[64]{};
    char key[64]{};
    uint8_t initiator_id = 7;
    bluescsi_flags flags;
    uint16_t free_space_mb;
    uint8_t reserved[16]{};
    bluescsi_i2c_devices_t i2c_devices;
    bluescsi_images_t images[SCSI_DEVICES_NUM]{};
} bluescsi_data_t;

// void foo() { // 792
//   const int foobar = sizeof(bluescsi_data_t);
// }

inline bluescsi_data_t g_bluescsi_data = {0};

#endif //I2C_H
