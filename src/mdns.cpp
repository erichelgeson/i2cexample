/**
 * Copyright (c) Eric Helgeson 2024
 * All rights reserved.
 * Based on work by Copyright (c) 2022 Raspberry Pi (Trading) Ltd. -  BSD-3-Clause
 */

#include "mdns.h"
#include <lwip/apps/mdns.h>
#include "pico/cyw43_arch.h"

#if LWIP_MDNS_RESPONDER
static void srv_txt(struct mdns_service *service, void *txt_userdata)
{
    err_t res;
    LWIP_UNUSED_ARG(txt_userdata);

    res = mdns_resp_add_service_txtitem(service, "path=/", 6);
    LWIP_ERROR("mdns add service txt failed\n", (res == ERR_OK), return);
}
#endif

void setup_mdns() {
#if LWIP_MDNS_RESPONDER
    char hostname[] = "bluescsi\0";
    // Setup mdns
    cyw43_arch_lwip_begin();
    mdns_resp_init();
    printf("mdns service at: http://%s.local/\n", hostname);
#if LWIP_VERSION_MAJOR >= 2 && LWIP_VERSION_MINOR >= 2
    mdns_resp_add_netif(&cyw43_state.netif[CYW43_ITF_STA], hostname);
    mdns_resp_add_service(&cyw43_state.netif[CYW43_ITF_STA], "bluescsi_httpd", "_http", DNSSD_PROTO_TCP, 80, srv_txt, NULL);
#else
    mdns_resp_add_netif(&cyw43_state.netif[CYW43_ITF_STA], hostname);
    mdns_resp_add_service(&cyw43_state.netif[CYW43_ITF_STA], "bluescsi_httpd", "_http", DNSSD_PROTO_TCP, 80, srv_txt, NULL);
#endif
    cyw43_arch_lwip_end();
#endif
}