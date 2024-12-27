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
    "counter",  // 1
    "voltage",     // 2
    "state1",   // 3
    "state2",   // 4
    "state3",   // 5
    "state4",   // 6
    "bg1",      // 7
    "bg2",      // 8
    "bg3",      // 9
    "bg4",       // 10
    "version",  // 11
    "tableid0", //12
    "tableid1", //13
    "tableid2", //14
    "tableid3", //15
    "tableid4", //16
    "tableid5", //17
    "tableid6", //18
    "ssid", //19
};

constexpr char table_row_fmt[] = "<tr><th>%d</th><td><pre>%s</pre></td><td>%s</td><td>%d kb</td><th><button href="">%s</button></th></tr>";

u16_t __time_critical_func(ssi_handler)(int iIndex, char *pcInsert, int iInsertLen)
{
    size_t printed = 0;
    bluescsi_images_t image = {0};

    switch (iIndex) {
        case 0: /* "freemb" */
            printed = snprintf(pcInsert, iInsertLen, "%dMB", g_bluescsi_data.free_space_mb);
            break;
        case 1: /* "counter" */
        {
            static int counter;
            counter++;
            printed = snprintf(pcInsert, iInsertLen, "%d", counter);
        }
            break;
        case 2: /* "GPIO" */
        {
            const float voltage = adc_read() * 3.3f / (1 << 12);
            printed = snprintf(pcInsert, iInsertLen, "%f", voltage);
        }
            break;
        case 3: /* "state1" */
        case 4: /* "state2" */
        case 5: /* "state3" */
        case 6: /* "state4" */
        {
            bool state = false;
            if(iIndex == 3)
                state = gpio_get(LED1);
            else if(iIndex == 4)
                state = gpio_get(LED2);
            else if(iIndex == 5)
                state = gpio_get(LED3);
            else if(iIndex == 6)
                state = gpio_get(LED4);

            if(state)
                printed = snprintf(pcInsert, iInsertLen, "checked");
            else
                printed = snprintf(pcInsert, iInsertLen, " ");
        }
          break;

        case 7:  /* "bg1" */
        case 8:  /* "bg2" */
        case 9:  /* "bg3" */
        case 10: /* "bg4" */
        {
            bool state = false;
            if(iIndex == 7)
                state = gpio_get(LED1);
            else if(iIndex == 8)
                state = gpio_get(LED2);
            else if(iIndex == 9)
                state = gpio_get(LED3);
            else if(iIndex == 10)
                state = gpio_get(LED4);

            if(state)
                printed = snprintf(pcInsert, iInsertLen, "\"background-color:green;\"");
            else
                printed = snprintf(pcInsert, iInsertLen, "\"background-color:red;\"");
        }
          break;
        case 11:
            printed = snprintf(pcInsert, iInsertLen, "%s", g_bluescsi_data.bluescsi_fw_version);
            break;
        case 12:
            image = g_bluescsi_data.images[0];
            if (strlen(image.filename) > 0) {
                printed = snprintf(pcInsert, iInsertLen, table_row_fmt, 0, image.filename, typeToChar(image.type), image.file_size_kb, image.type != FIXED ? "Eject" : "Disable");
            }
            break;
        case 13:
            image = g_bluescsi_data.images[1];
            if (strlen(image.filename) > 0) {
                printed = snprintf(pcInsert, iInsertLen, table_row_fmt, 1, image.filename, typeToChar(image.type), image.file_size_kb, image.type != FIXED ? "Eject" : "Disable");
            }
            break;
        case 14:
            image = g_bluescsi_data.images[2];
        if (strlen(image.filename) > 0) {
            printed = snprintf(pcInsert, iInsertLen, table_row_fmt, 2, image.filename, typeToChar(image.type), image.file_size_kb, image.type != FIXED ? "Eject" : "Disable");
        }
        break;
        case 15:
            image = g_bluescsi_data.images[3];
            if (strlen(image.filename) > 0) {
                printed = snprintf(pcInsert, iInsertLen, table_row_fmt, 3, image.filename, typeToChar(image.type), image.file_size_kb, image.type != FIXED ? "Eject" : "Disable");
            }
            break;
        case 16:
            image = g_bluescsi_data.images[4];
            if (strlen(image.filename) > 0) {
                printed = snprintf(pcInsert, iInsertLen, table_row_fmt, 4, image.filename, typeToChar(image.type), image.file_size_kb, image.type != FIXED ? "Eject" : "Disable");
            }
            break;
        case 17:
            image = g_bluescsi_data.images[5];
            if (strlen(image.filename) > 0) {
                printed = snprintf(pcInsert, iInsertLen, table_row_fmt, 5, image.filename, typeToChar(image.type), image.file_size_kb, image.type != FIXED ? "Eject" : "Disable");
            }
            break;
        case 18:
            image = g_bluescsi_data.images[6];
            if (strlen(image.filename) > 0) {
                printed = snprintf(pcInsert, iInsertLen, table_row_fmt, 6, image.filename, typeToChar(image.type), image.file_size_kb, image.type != FIXED ? "Eject" : "Disable");
            }
            break;
        case 19:
            printed = snprintf(pcInsert, iInsertLen, "%s", g_bluescsi_data.ssid);
            break;
        default: /* unknown tag */
            printed = 0;
            break;
    }
      LWIP_ASSERT("sane length", printed <= 0xFFFF);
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
