/**
 * Copyright (c) Eric Helgeson 2024
 * All rights reserved.
 */

#include "i2c.h"

#include <chrono>
#include <cstdlib>
#include <hardware/i2c.h>
#include <stdio.h>
#include <string.h>
#include <cstring>
#include <iostream>
#include <utility>

#include "pico/stdlib.h"
#include "lib/ssd1306/ssd1306.h"
#include <hardware/flash.h>
#include <hardware/sync.h>
#include <hardware/watchdog.h>

ssd1306_t ssd1306;
uint8_t receive_buffer[I2C_BUFFER_SIZE] = {0};
bool g_screen_available = false;
int g_bluescsi_available = false;
#include <new>

// void print_bluescsi_data() {
//     // if (g_bluescsi_data == NULL) {
//     //     printf("Error: null pointer passed to print_bluescsi_data\n");
//     //     return;
//     // }
//
//     printf("Toolbox API Version: %u\n", g_bluescsi_data.toolbox_api_version);
//     printf("BlueSCSI Firmware Version: %s\n", g_bluescsi_data.bluescsi_fw_version);
//
//     printf("SSID: %s\n", g_bluescsi_data.ssid);
//     printf("Key: %s\n", g_bluescsi_data.key);
//
//     switch (g_bluescsi_data.mode) {
//         case INITIATOR:
//             printf("Mode: Initiator\n");
//             break;
//         case TARGET:
//             printf("Mode: Target\n");
//             break;
//         case BRIDGE:
//             printf("Mode: Bridge\n");
//             break;
//         default:
//             printf("Mode: Unknown (%d)\n", g_bluescsi_data.mode);
//     }
//
//     printf("Initiator ID: %u\n", g_bluescsi_data.initiator_id);
//
//     printf("\nI2C Devices:\n");
//     printf("Rotary Encoder Address: 0x%02X\n", g_bluescsi_data.i2c_devices.rotary_encoder_address);
//     printf("Screen Address: 0x%02X\n", g_bluescsi_data.i2c_devices.screen_address);
//     printf("Button 1 Address: 0x%02X\n", g_bluescsi_data.i2c_devices.button1_address);
//     printf("Button 2 Address: 0x%02X\n", g_bluescsi_data.i2c_devices.button2_address);
//     printf("Button 3 Address: 0x%02X\n", g_bluescsi_data.i2c_devices.button3_address);
//     printf("Button 4 Address: 0x%02X\n", g_bluescsi_data.i2c_devices.button4_address);
//     printf("Button 5 Address: 0x%02X\n", g_bluescsi_data.i2c_devices.button5_address);
//     printf("Button 6 Address: 0x%02X\n", g_bluescsi_data.i2c_devices.button6_address);
//     printf("Button 7 Address: 0x%02X\n", g_bluescsi_data.i2c_devices.button7_address);
//
//     printf("\nImages:\n");
//     for (int i = 0; i < SCSI_DEVICES_NUM; i++) {
//         const bluescsi_images_t *image = &g_bluescsi_data.images[i];
//
//         if (strlen(image->filename) > 0) {
//             printf("SCSI ID %d:\n", i);
//             printf("Filename: %s\n", image->filename);
//             printf("File Size (KB): %u\n", image->file_size_kb);
//
//             switch (image->type) {
//                 case FIXED:
//                     printf("Type: Fixed\n");
//                     break;
//                 case REMOVEABLE:
//                     printf("Type: Removeable\n");
//                     break;
//                 case OPTICAL:
//                     printf("Type: Optical\n");
//                     break;
//                 case FLOPPY_14MB:
//                     printf("Type: Floppy 14MB\n");
//                     break;
//                 case MO:
//                     printf("Type: MO\n");
//                     break;
//                 case SEQUENTIAL:
//                     printf("Type: Sequential\n");
//                     break;
//                 case NETWORK:
//                     printf("Type: Network\n");
//                     break;
//                 case ZIP100:
//                     printf("Type: Zip100\n");
//                     break;
//                 default:
//                     printf("Type: Unknown (%d)\n", image->type);
//             }
//
//             printf("Quirks: 0x%02X\n", image->quirks);
//             printf("\n");
//         }
//     }
// }

template<typename Func, typename... Args>
auto profileFunc(Func func, Args&&... args) -> decltype(func(std::forward<Args>(args)...)) {
    auto start = std::chrono::high_resolution_clock::now();
    auto result = func(std::forward<Args>(args)...);
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    std::cout << "Function '" << __func__ << "' took "
              << duration << " microseconds." << std::endl;

    return result;
}


void screen_write(const char *message, const int row, const int x, const bool clear) {
    if (!g_screen_available)
        return;
    if (clear) {
        ssd1306_clear(&ssd1306);
    }
    ssd1306_draw_string(&ssd1306, x, row * LETTER_HEIGHT, 1, message);
    ssd1306_show(&ssd1306);
}

void bluescsi_file_rename(char *from, char *to) {
    uint16_t send_len = strlen(from) + strlen(to) + 2;
    printf("CMD:: sent bluescsi_file_rename for %s -> %s. send_len %d\n", from, to, send_len);

    if (send_len > MAX_MOVE_SEND_LEN) {
        printf("ERROR:: Move filenames too long %d > %d\n", send_len, MAX_MOVE_SEND_LEN);
        return;
    }
    // char hard_coded = *"FROM.txt\0TO.txt\0"; // 16 len
    const uint8_t cmd[10] = {
        I2C_CMD_BLUESCSI_FILE_RENAME_0xB2,
        0x00,
        (uint8_t)((send_len & 0xFF00) >> 8), // MSB
        (uint8_t)(send_len & 0x00FF),        // LSB
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    i2c_write_blocking(I2C_INST,
        BLUESCSI_I2C_ADDRESS,
        cmd,
        sizeof(cmd),
        true);
    // Char manipulation to put 2 null terminated char[] together
    char combined[send_len];
    memcpy(combined, from, strlen(from));
    combined[strlen(from)] = '\0';
    memcpy(combined + strlen(from) + 1, to, strlen(to));
    combined[send_len] = '\0';

    i2c_write_blocking(I2C_INST,
        BLUESCSI_I2C_ADDRESS,
        reinterpret_cast<const uint8_t *>(combined),
        send_len,
        true);
}

/**
 * Sends a log message to be put in log.txt of the client BlueSCSI.
 *
 * @param message Message to send to client
 * @param print_local Print locally as well, defaults to true.
 */
void bluescsi_log_to_client(char *message, const bool print_local) {
    if (print_local) {
        printf(message);
    }
    const uint16_t send_len = strlen(message) + 1;
    printf("CMD:: sent bluescsi_log_to_client for %s . send_len %d\n", message, send_len);

    if (send_len > I2C_BUFFER_SIZE) {
        printf("ERROR:: log message too long %d > %d\n", send_len, I2C_BUFFER_SIZE);
        return;
    }
    const uint8_t cmd[10] = {
        I2C_CMD_BLUESCSI_SEND_LOG_0xBA,
        0x00,
        (uint8_t)((send_len & 0xFF00) >> 8), // MSB
        (uint8_t)(send_len & 0x00FF),        // LSB
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    i2c_write_blocking(I2C_INST,
        BLUESCSI_I2C_ADDRESS,
        cmd,
        sizeof(cmd),
        true);

    i2c_write_blocking(I2C_INST,
        BLUESCSI_I2C_ADDRESS,
        reinterpret_cast<const uint8_t *>(message),
        send_len,
        true);
}

/**
 * Ejects the current media and the next media is inserted.
 * Can be called for any type except FIXED or NETWORK
 * @param scsi_id SCSI ID of the removable device.
 */
void bluescsi_drive_eject(const uint8_t scsi_id) {
    auto type = g_bluescsi_data.images[scsi_id].type;
    if (type == FIXED || type == NETWORK) {
        printf("Can not eject FIXED or NETWORK devices.\n");
        return;
    }
    const uint8_t cmd[10] = {
        I2C_CMD_BLUESCSI_DRIVE_EJECT_0xB3,
        scsi_id, // scsi id, n/a
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    i2c_write_blocking(I2C_INST,
        BLUESCSI_I2C_ADDRESS,
        cmd,
        sizeof(cmd),
        true);
    printf("sent bluescsi_drive_eject for %d\n", scsi_id);
}

void bluescsi_debug(uint8_t scsi_id_mask, const bool enable) {
    if (enable) {
        scsi_id_mask |= OPTION1_TRUE;
        printf("sent bluescsi_debug enable");
    } else {
        printf("sent bluescsi_debug disable");
    }
    const uint8_t cmd[10] = {
        I2C_CMD_BLUESCSI_DEBUG_0xB8,
        scsi_id_mask,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    i2c_write_blocking(I2C_INST,
        BLUESCSI_I2C_ADDRESS,
        cmd,
        sizeof(cmd),
        true);
}

void bluescsi_drive_create(const uint8_t scsi_id, const uint16_t size_mb) {
    const uint8_t cmd[10] = {
        I2C_CMD_BLUESCSI_DRIVE_CREATE_0xB7,
        scsi_id,
        (uint8_t)((size_mb & 0xFF00) >> 8), // MSB
        (uint8_t)(size_mb & 0x00FF),        // LSB
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    i2c_write_blocking(I2C_INST,
        BLUESCSI_I2C_ADDRESS,
        cmd,
        sizeof(cmd),
        true);
    printf("sent bluescsi_drive_create for %d - %dMB\n", scsi_id, size_mb);
}

void bluescsi_reload() {
    const uint8_t cmd[10] = {
        I2C_CMD_BLUESCSI_RELOAD_0xB9,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    i2c_write_blocking(I2C_INST,
        BLUESCSI_I2C_ADDRESS,
        cmd,
        sizeof(cmd),
        true);
}
// #define PICO_REBOOT_MAGIC 0x5eeded
// volatile uint32_t* scratch0 = (uint32_t *)(WATCHDOG_BASE + WATCHDOG_SCRATCH0_OFFSET);

void bluescsi_restart(bool to_bootloader) {
    uint8_t cdb_1 = 0x00;
    if (to_bootloader) {
        cdb_1 |= OPTION1_TRUE;
        printf("sent bluescsi_restart to bootloader");
    } else {
        printf("sent bluescsi_restart normal");
    }
    const uint8_t cmd[10] = {
        I2C_CMD_BLUESCSI_RESTART_0xB6,
        cdb_1,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    i2c_write_blocking(I2C_INST,
        BLUESCSI_I2C_ADDRESS,
        cmd,
        sizeof(cmd),
        true);
}

int bluescsi_dir(const char* dir, file_entry* entries, int max_entries) {
    uint8_t buffer[I2C_BUFFER_SIZE];
    const auto dir_len = strlen(dir);
    printf("sent bluescsi_dir dir: '%s' len: %d\n", dir, dir_len);
    const uint8_t cmd[10] = {
        I2C_CMD_BLUESCSI_DIR_0xBB,
        0x00, // SCSIID n/a
        (uint8_t)((dir_len & 0xFF00) >> 8), // MSB
        (uint8_t)(dir_len & 0x00FF),        // LSB
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    i2c_write_blocking(I2C_INST,
        BLUESCSI_I2C_ADDRESS,
        cmd,
        sizeof(cmd),
        true);
    // send CWD
    i2c_write_blocking(I2C_INST,
       BLUESCSI_I2C_ADDRESS,
       reinterpret_cast<const uint8_t *>(dir),
       dir_len,
       true);
    // Read back dir listing
    const auto bytes_read = i2c_read_blocking_until(I2C_INST,
     BLUESCSI_I2C_ADDRESS,
     buffer,
     I2C_BUFFER_SIZE,
     true, make_timeout_time_ms(10000));
    printf("bytes read dir: %d\n", bytes_read);
    // Convert buffer to file_entry array
    const uint8_t* current_ptr = buffer;
    int entry_count = 0;

    while (entry_count < max_entries && current_ptr < buffer + bytes_read) {
        memcpy(&entries[entry_count], current_ptr, sizeof(file_entry));
        entry_count++;
        current_ptr += sizeof(file_entry);
    }
    int valid_count = 0;
    for (int i = 0; i < entry_count; i++) {
        if (entries->name[i] != '\0')
            valid_count++;
    }
    return valid_count;
}

#define MAX_ENTRIES (4096 / sizeof(file_entry))
void test_dir() {
    const auto dir_path = "/";
    printf("Listing contents of '%s':\n", dir_path);
    file_entry entries[MAX_ENTRIES];
    const int entries_len = profileFunc(bluescsi_dir, dir_path, entries, MAX_ENTRIES);
    printf("entries length: %d\n", entries_len);
    for (int i = 0; i < entries_len; i++) {
        if (entries[i].name[0] != '\0')
            printf("File: %-20s | Size: %-12llu | Is Dir: %d | Is Open: %d | Is Contiguous: %d\n",
               entries[i].name,
               entries[i].size,
               entries[i].flags.is_dir,
               entries[i].flags.is_open,
               entries[i].flags.is_contiguous);
    }
}

void bluescsi_log(uint8_t *buf) {
    const uint8_t cmd[10] = {
        I2C_CMD_BLUESCSI_LOG_0xB5,
        0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    i2c_write_blocking(I2C_INST,
        BLUESCSI_I2C_ADDRESS,
        cmd,
        sizeof(cmd),
        true);

    i2c_read_blocking_until(I2C_INST,
     BLUESCSI_I2C_ADDRESS,
     buf,
     I2C_BUFFER_SIZE,
     true, make_timeout_time_ms(10000));
    // size_t log_len = strlen((char*)(buf));
}

void bluescsi_ini(uint8_t *buf, bool save) {
    uint8_t cdb_1 = 0x00;
    if (save) {
        cdb_1 |= OPTION1_TRUE;
        printf("sent bluescsi_ini for save");
    } else {
        printf("sent bluescsi_ini for view");
    }
    const uint8_t cmd[10] = {
        I2C_CMD_BLUESCSI_INI_0xB4,
        cdb_1,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    i2c_write_blocking(I2C_INST,
        BLUESCSI_I2C_ADDRESS,
        cmd,
        sizeof(cmd),
        true);

    if (save) {
        auto size_to_send = strlen((const char*)buf);
        printf("sent bluescsi_ini for save %d\n", size_to_send);
        i2c_write_blocking(I2C_INST,
         BLUESCSI_I2C_ADDRESS,
         buf,
         I2C_BUFFER_SIZE,
         true);
    } else {
        printf("read bluescsi_ini for view");
        i2c_read_blocking_until(I2C_INST,
         BLUESCSI_I2C_ADDRESS,
         buf,
         I2C_BUFFER_SIZE,
         true, make_timeout_time_ms(10000));
        size_t ini_len = strlen((char*)(buf));
        printf("ini_len = %d\n", ini_len);
    }
}

void bluescsi_drive_enable_disable(uint8_t scsi_id, const bool enable) {
    if (enable) {
        scsi_id |= OPTION1_TRUE;
    }
    const uint8_t cmd[10] = {
        I2C_CMD_BLUESCSI_DRIVE_ENABLEDISABLE_0xB1,
        scsi_id, // scsi id, n/a
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    i2c_write_blocking(I2C_INST,
        BLUESCSI_I2C_ADDRESS,
        cmd,
        sizeof(cmd),
        true);
    printf("sent get bluescsi_drive_enable_disable for %d - %s\n", (scsi_id & SCSI_ID_MASK), enable ? "enabled" : "disabled");
}

void populate_bluescsi_data(const uint8_t refresh_type) {
    int response;
    do {
        sleep_ms(1000);
        response = i2c_write_blocking_until(I2C_INST, BLUESCSI_I2C_ADDRESS, ping, 1, true, make_timeout_time_ms(1000));
        printf("Searching for a BlueSCSI at 0x%02x.... ping response: %d\n", BLUESCSI_I2C_ADDRESS, response);
    } while (response != 1);

    const uint8_t cmd[10] = {
        I2C_CMD_BLUESCSI_STATUS_0xB0,
        0x00, // scsi id, n/a
        refresh_type,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };

    i2c_write_blocking(I2C_INST, BLUESCSI_I2C_ADDRESS, cmd, sizeof(cmd), true);
    printf("sent get metadata\n");
    do {
        response = i2c_read_blocking_until(I2C_INST, BLUESCSI_I2C_ADDRESS, reinterpret_cast<uint8_t *>(&g_bluescsi_data), sizeof(bluescsi_data_t),
                                           true, make_timeout_time_ms(I2C_TIMEOUT));
        printf("response: %d\n", response);
    } while (response != sizeof(bluescsi_data_t));
    // dump buffer
    // printf("g_bluescsi_data: %p\n", &g_bluescsi_data);
    // for (int i = 0; i < (int)sizeof(bluescsi_data_t) - 1; i++) {
    //     printf("%c", ((uint8_t*)&g_bluescsi_data)[i]);
    // }
    printf("\n");
    if (strncmp(g_bluescsi_data.platform, "BlueSCSI", 7) == 0) {
        printf("%s\n", g_bluescsi_data.platform);
    } else {
        while (true)
            ;
    }
    //test_dir();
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
    memset(&ssd1306, 0, sizeof(ssd1306_t));
    printf("setup_i2c\n");
    uint baudrate = i2c_init(I2C_INST, I2C_SPEED);
    printf("i2c_init() baudrate set to %d\n", baudrate);
    gpio_set_function(GPIO_I2C_SDA, GPIO_FUNC_I2C); // PICO_DEFAULT_I2C_SDA_PIN
    gpio_set_function(GPIO_I2C_SCL, GPIO_FUNC_I2C); // PICO_DEFAULT_I2C_SCL_PIN
    gpio_pull_up(GPIO_I2C_SDA);
    gpio_pull_up(GPIO_I2C_SCL);
    g_screen_available = ssd1306_init(&ssd1306, SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_ADDRESS, I2C_INST);
    if (g_screen_available) {
        screen_write("BlueSCSI Web Toolbox", 0, 0, true);
        screen_write("Looking for BlueSCSI", 1, 0);
    }
    populate_bluescsi_data();

    if (!g_screen_available && SCREEN_ADDRESS != g_bluescsi_data.i2c_devices.screen_address) {
        printf("Screen Address changed\n");
        ssd1306_deinit(&ssd1306);
        g_screen_available = ssd1306_init(&ssd1306, SCREEN_WIDTH, SCREEN_HEIGHT,
                                          g_bluescsi_data.i2c_devices.screen_address, I2C_INST);
    }
    if (g_screen_available) {
        printf("ssd1306_init succeeded for i2c addr: 0x%02x\n", SCREEN_ADDRESS);
        screen_write("BlueSCSI Web Toolbox", 0, 0, true);
        screen_write("Connecting to WiFi...", 1, 0);
        //    save_settings((const uint8_t*)&g_bluescsi_data);
    } else {
        printf("ssd1306_init failed for i2c addr: 0x%02x\n", g_bluescsi_data.i2c_devices.screen_address);
    }
}
