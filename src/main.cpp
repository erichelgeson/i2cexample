#include <string.h>
#include <stdlib.h>

#include "lwip/apps/httpd.h"
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"

#include "lwipopts.h"
#include "cgi.h"
#include "ssi.h"
#include "i2c.h"

#define LED_ON cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, true);
#define LED_OFF cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, false);
#define MAX_URL_IP_LEN (7 + 16)
[[noreturn]] void run_server() {
    httpd_init();
    ssi_init();
    cgi_init();
    printf("http server initialized.\n");
    // infinite loop for now
    for (;;) {}
}

int main() {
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

    printf("Connecting to WiFi...\n");
    if (cyw43_arch_wifi_connect_timeout_ms("ClassicMac", NULL, CYW43_AUTH_OPEN, 30000)) {
        printf("Failed to connect.\n");
        return 1;
    }
    printf("Connected.\n");
    setup_i2c();

    const auto ip_addr = cyw43_state.netif[CYW43_ITF_STA].ip_addr.addr;
    char url_string[MAX_URL_IP_LEN];
    snprintf(url_string, MAX_URL_IP_LEN, "http://%lu.%lu.%lu.%lu",
             ip_addr & 0xFF, ip_addr >> 8 & 0xFF,
             ip_addr >> 16 & 0xFF, ip_addr >> 24);

    printf("URL: %s\n", url_string);
    screen_write(url_string, 1);
    screen_write("SSID: " "ClassicMac", 2);
    LED_ON;
    // while (1) {
    //     LED_OFF;
    //     ping_bluescsi();
    //     sleep_ms(500);
    //     LED_ON;
    // }

    run_server();
}