/**
 * Copyright (c) Eric Helgeson 2024
 * All rights reserved.
 */

#include "lwip/apps/httpd.h"
#include "pico/cyw43_arch.h"
#include "lwipopts.h"
#include "cgi.h"

#include <i2c.h>


static const tCGI cgi_handlers[] = {
    {
        "/eject.cgi", cgi_handler_bluescsi_eject_cd
    },
    {
        "/ping_bluescsi.cgi", cgi_handler_ping_bluescsi
    }
};


const char *
cgi_handler_bluescsi_eject_cd(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]) {
    int i = 0;
    printf("iNumParams: %d\n", iNumParams);
    for (i = 0; i < iNumParams; i++) {
        /* check if parameter is "scsiid" */
        if (strcmp(pcParam[i] , "scsiid") == 0) {
            /* look ar argument to find which led to turn on */
            auto scsi_id = (uint8_t)atoi(pcValue[i]);
            printf("Eject cgi handler with ID: %d\n", scsi_id);
            bluescsi_drive_eject(scsi_id);
        }
    }

    return "/index.shtml";
}

const char *
cgi_handler_ping_bluescsi(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]) {
    // ping_bluescsi();
    return "/cgi.html";
}

void cgi_init()
{
    http_set_cgi_handlers(cgi_handlers, 3);
}