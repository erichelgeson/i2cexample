/**
 * Copyright (c) Eric Helgeson 2024
 * All rights reserved.
 * Based on work by Copyright (c) 2022 Krzysztof Mazur - MIT
 */

#include <string.h>

#include "lwip/apps/httpd.h"
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"

#include "lwipopts.h"
#include "cgi.h"
#include "ssi.h"
#include "i2c.h"
#include "led.h"
#include "mdns.h"
#include "wifi.h"

[[noreturn]] void run_server() {
    httpd_init();
    ssi_init();
    cgi_init();
    printf("http server initialized.\n");
    LED_ON;
    // infinite loop for now
    for (;;) {}
}
// shared used for log messages.
#define MAX_URL_IP_LEN 70
char char_buffer[MAX_URL_IP_LEN] = {0};



int main() {
    stdio_init_all();
    setup_i2c();
    setup_wifi();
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

    run_server();
}