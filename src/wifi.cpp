/**
* Copyright (c) Eric Helgeson 2024
 * All rights reserved.
 * Based on work by Copyright (c) 2022 Krzysztof Mazur - MIT
 */

#include "wifi.h"

#include <i2c.h>
#include <pico/cyw43_arch.h>
#include "led.h"

bool setup_wifi() {
    char char_buffer[70] = {0};
    if (cyw43_arch_init()) {
        printf("Failed to initialise cyw43_arch_init\n");
        return false;
    }

    cyw43_arch_enable_sta_mode();
    // this seems to be the best be can do using the predefined `cyw43_pm_value` macro:
    //cyw43_wifi_pm(&cyw43_state, CYW43_PERFORMANCE_PM);
    // however it doesn't use the `CYW43_NO_POWERSAVE_MODE` value, so we do this instead:
    cyw43_wifi_pm(&cyw43_state, cyw43_pm_value(CYW43_NO_POWERSAVE_MODE, 20, 1, 1, 1));

    auto auth_type = CYW43_AUTH_OPEN;
    if (g_bluescsi_data.key[0] == '\0') {
        printf("Connecting to WiFi SSID: '%s' no authentication...\n", g_bluescsi_data.ssid);
    } else {
        printf("Connecting to WiFi SSID: '%s' WPA/WPA2 PSK...\n", g_bluescsi_data.ssid);
        auth_type = CYW43_AUTH_WPA2_MIXED_PSK;
    }

    if (const int err = cyw43_arch_wifi_connect_timeout_ms(g_bluescsi_data.ssid, g_bluescsi_data.key, auth_type, 30000)) {
        if (err == CYW43_LINK_BADAUTH || err == PICO_ERROR_BADAUTH) { // -3 / -7
            snprintf(char_buffer, 70, "BlueSCSI Toolbox web failed to connect to Wi-Fi - Bad Auth. %d\n", err);
            bluescsi_log_to_client(char_buffer);
            screen_write("Failed: bad auth", 2);
        } else {
            snprintf(char_buffer, 70, "BlueSCSI Toolbox web failed to connect to Wi-Fi. CYW43 err: %d\n", err);
            bluescsi_log_to_client(char_buffer);
            snprintf(char_buffer, 70, "Failed. CYW43 err: %d\n", err);
            screen_write(char_buffer, 2);
        }
        while (true) {
            for (int i = abs(err); i > 0; i--) {
                LED_ON;
                sleep_ms(200);
                LED_OFF
                sleep_ms(200);
            }
            sleep_ms(2000);
        }
        return false;
    }
    printf("Connected.\n");
    return true;
}
