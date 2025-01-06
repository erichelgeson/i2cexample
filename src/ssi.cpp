/**
 * Copyright (c) Eric Helgeson 2024
 * All rights reserved.
 * Based on work by Copyright (c) 2022 Krzysztof Mazur - MIT
 */

#include "hardware/adc.h"
#include "lwip/apps/httpd.h"
#include "pico/cyw43_arch.h"
#include "lwipopts.h"
#include "ssi.h"

#include <i2c.h>

#include "cgi.h"

const char * typeToChar(int deviceType)
{
    switch (deviceType)
    {
        case OPTICAL:
            return "Optical";
        case FIXED:
            return "Fixed";
        case FLOPPY_14MB:
            return "Floppy1.4MB";
        case MO:
            return "MO";
        case NETWORK:
            return "Network";
        case SEQUENTIAL:
            return "Tape";
        case REMOVEABLE:
            return "Removable";
        case ZIP100:
            return "ZIP100";
        default:
            return "Unknown";
    }
}

const char * quirksToChar(int quirks)
{
    switch (quirks)
    {
        case QUIRKS_APPLE:
            return "Apple";
        case QUIRKS_OMTI:
            return "OMTI";
        case QUIRKS_VMS:
            return "VMS";
        case QUIRKS_XEBEC:
            return "XEBEC";
        case QUIRKS_X68000:
            return "X68000";
        case QUIRKS_NONE:
            return "None";
        default:
            return "Unknown";
    }
}

// max length of the tags defaults to be 8 chars
// LWIP_HTTPD_MAX_TAG_NAME_LEN
const char * __not_in_flash("httpd") ssi_example_tags[] = {
    "freemb",    // 0
    "version",   // 1
    "tableid0",  // 2
    "tableid1",  // 3
    "tableid2",  // 4
    "tableid3",  // 5
    "tableid4",  // 6
    "tableid5",  // 7
    "tableid6",  // 8
    "ssid",      // 9
    "message",   // 10
};

constexpr char table_row_fmt[] = "<tr><th>%d</th><td><pre>%s</pre></td><td>%s</td><td>%.1f MB</td><th><button><a href='/eject_or_disable.cgi?id=%d'>%s</a></button></th></tr>";

u16_t __time_critical_func(ssi_handler)(int iIndex, char *pcInsert, int iInsertLen)
{
    printf("iInsertLen: %d\n", iInsertLen);

    size_t printed = 0;
    bluescsi_images_t image = {0};

    switch (iIndex) {
        case 0: /* "freemb" */
            printed = snprintf(pcInsert, iInsertLen, "%dMB", g_bluescsi_data.free_space_mb);
            break;
        case 1: /* version */
            printed = snprintf(pcInsert, iInsertLen, "%s", g_bluescsi_data.bluescsi_fw_version);
            break;
        case 2: /* tableid0 */
            image = g_bluescsi_data.images[0];
            if (strlen(image.filename) > 0) {
                printed = snprintf(pcInsert, iInsertLen, table_row_fmt, 0, image.filename, typeToChar(image.type), (image.file_size_kb / 1024.0), 0, image.type != FIXED ? "Eject" : "Disable");
            }
            break;
        case 3:  /* tableid1 */
            image = g_bluescsi_data.images[1];
            if (strlen(image.filename) > 0) {
                printed = snprintf(pcInsert, iInsertLen, table_row_fmt, 1, image.filename, typeToChar(image.type), (image.file_size_kb / 1024.0), 1, image.type != FIXED ? "Eject" : "Disable");
            }
            break;
        case 4:  /* tableid2 */
            image = g_bluescsi_data.images[2];
            if (strlen(image.filename) > 0) {
                printed = snprintf(pcInsert, iInsertLen, table_row_fmt, 2, image.filename, typeToChar(image.type), (image.file_size_kb / 1024.0), 2, image.type != FIXED ? "Eject" : "Disable");
            }
            break;
        case 5:  /* tableid3 */
            image = g_bluescsi_data.images[3];
            if (strlen(image.filename) > 0) {
                printed = snprintf(pcInsert, iInsertLen, table_row_fmt, 3, image.filename, typeToChar(image.type), (image.file_size_kb / 1024.0), 3, image.type != FIXED ? "Eject" : "Disable");
            }
            break;
        case 6: /* tableid4 */
            image = g_bluescsi_data.images[4];
            if (strlen(image.filename) > 0) {
                printed = snprintf(pcInsert, iInsertLen, table_row_fmt, 4, image.filename, typeToChar(image.type), (image.file_size_kb / 1024.0), 4, image.type != FIXED ? "Eject" : "Disable");
            }
            break;
        case 7: /* tableid5 */
            image = g_bluescsi_data.images[5];
            if (strlen(image.filename) > 0) {
                printed = snprintf(pcInsert, iInsertLen, table_row_fmt, 5, image.filename, typeToChar(image.type), (image.file_size_kb / 1024.0), 5, image.type != FIXED ? "Eject" : "Disable");
            }
            break;
        case 8: /* tableid6 */
            image = g_bluescsi_data.images[6];
            if (strlen(image.filename) > 0) {
                printed = snprintf(pcInsert, iInsertLen, table_row_fmt, 6, image.filename, typeToChar(image.type), (image.file_size_kb / 1024.0), 6, image.type != FIXED ? "Eject" : "Disable");
            }
            break;
        case 9: /* ssid */
            printed = snprintf(pcInsert, iInsertLen, "%s", g_bluescsi_data.ssid);
            break;
        case 10: /* message */
            printed = snprintf(pcInsert, iInsertLen, "%s", g_cgi_message);
            // memset(g_cgi_message, 0, sizeof(g_cgi_message));
            break;
        default: /* unknown tag */
            printed = 0;
            break;
    }
    printf("printed: %d\n", printed);
    LWIP_ASSERT("sane length", printed <= LWIP_HTTPD_MAX_TAG_INSERT_LEN);
    return (u16_t)printed;
}

void ssi_init()
{
    adc_init();
    adc_gpio_init(26);
    adc_select_input(0);
    for (size_t i = 0; i < LWIP_ARRAYSIZE(ssi_example_tags); i++) {
        LWIP_ASSERT("tag too long for LWIP_HTTPD_MAX_TAG_NAME_LEN",
                    strlen(ssi_example_tags[i]) <= LWIP_HTTPD_MAX_TAG_NAME_LEN);
    }

      http_set_ssi_handler(ssi_handler,
                           ssi_example_tags, LWIP_ARRAYSIZE(ssi_example_tags)
      );
}
