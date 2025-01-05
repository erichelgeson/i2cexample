/**
 * Copyright (c) Eric Helgeson 2024
 * All rights reserved.
 * Based on work by Copyright (c) 2022 Krzysztof Mazur - MIT
 */

#include <string.h>
#include <stdlib.h>

#include "lwip/apps/httpd.h"
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"

#include "lwipopts.h"
#include "cgi.h"
#include "ssi.h"
#include "i2c.h"
#include "mdns.h"

#define LED_ON cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, true);
#define LED_OFF cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, false);
#define MAX_URL_IP_LEN 70
[[noreturn]] void run_server() {
    httpd_init();
    ssi_init();
    cgi_init();
    printf("http server initialized.\n");
    // infinite loop for now
    for (;;) {}
}

int main() {
    char char_buffer[MAX_URL_IP_LEN] = {0};

    stdio_init_all();

    if (cyw43_arch_init()) {
        printf("Failed to initialise cyw43_arch_init\n");
        return 1;
    }
    cyw43_arch_enable_sta_mode();
    // this seems to be the best be can do using the predefined `cyw43_pm_value` macro:
    cyw43_wifi_pm(&cyw43_state, CYW43_PERFORMANCE_PM);
    // however it doesn't use the `CYW43_NO_POWERSAVE_MODE` value, so we do this instead:
    // cyw43_wifi_pm(&cyw43_state, cyw43_pm_value(CYW43_NO_POWERSAVE_MODE, 20, 1, 1, 1));

    setup_i2c();

    auto auth_type = CYW43_AUTH_OPEN;
    if (g_bluescsi_data.ssid[0] != '\0') {
        printf("Connecting to WiFi SSID: '%s' WPA/WPA2 PSK...\n", g_bluescsi_data.ssid);
        auth_type = CYW43_AUTH_WPA2_MIXED_PSK;
    } else {
        printf("Connecting to WiFi SSID: '%s' no authentication...\n", g_bluescsi_data.ssid);
    }
    if (const int err = cyw43_arch_wifi_connect_timeout_ms(g_bluescsi_data.ssid, g_bluescsi_data.key, auth_type, 30000)) {
        if (err == CYW43_LINK_BADAUTH || err == PICO_ERROR_BADAUTH) { // -3 / -7
            snprintf(char_buffer, MAX_URL_IP_LEN, "BlueSCSI Toolbox web failed to connect to Wi-Fi - Bad Auth. %d\n", err);
            bluescsi_log_to_client(char_buffer);
            screen_write("Failed: bad auth", 2);
        } else {
            snprintf(char_buffer, MAX_URL_IP_LEN, "BlueSCSI Toolbox web failed to connect to Wi-Fi. CYW43 err: %d\n", err);
            bluescsi_log_to_client(char_buffer);
            snprintf(char_buffer, MAX_URL_IP_LEN, "Failed. CYW43 err: %d\n", err);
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
        return 1;
    }
    printf("Connected.\n");

    setup_mdns();

    const auto ip_addr = cyw43_state.netif[CYW43_ITF_STA].ip_addr.addr;
    snprintf(char_buffer, MAX_URL_IP_LEN, "http://%lu.%lu.%lu.%lu",
             ip_addr & 0xFF, ip_addr >> 8 & 0xFF,
             ip_addr >> 16 & 0xFF, ip_addr >> 24);

    bluescsi_log_to_client(char_buffer);
    screen_write("BlueSCSI Toolbox Web", 0, 0, true);
    screen_write(char_buffer, 1);
    snprintf(char_buffer, MAX_URL_IP_LEN, "SSID: %s", g_bluescsi_data.ssid);
    screen_write(char_buffer, 2);
    LED_ON;


    run_server();
}