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
        "/create_drive.cgi", cgi_handler_bluescsi_create_drive
    },
    {
        "/restart.cgi", cgi_handler_bluescsi_restart
    },
 {
        "/logs.cgi", cgi_handler_bluescsi_logs
    },
 {
        "/debug.cgi", cgi_handler_bluescsi_debug
    },
    {
        "/eject_or_disable.cgi", cgi_handler_bluescsi_eject_or_disable
    }
};
const char *
cgi_handler_bluescsi_eject_or_disable(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]) {
    int i = 0;
    for (i = 0; i < iNumParams; i++) {
        if (strcmp(pcParam[i] , "id") == 0) {
            auto scsi_id = (uint8_t)atoi(pcValue[i]);
            if (g_bluescsi_data.images[scsi_id].type != FIXED && g_bluescsi_data.images[scsi_id].type != NETWORK) {
                printf("Eject cgi handler with ID: %d\n", scsi_id);
                snprintf(g_cgi_message, sizeof(g_cgi_message), "Ejected drive with SCSI ID: %d.", scsi_id);
                bluescsi_drive_eject(scsi_id);
                populate_bluescsi_data(I2C_OPTION_REFRESH_IMAGES);
            } else {
                printf("Disabled handler with ID: %d\n", scsi_id);
                snprintf(g_cgi_message, sizeof(g_cgi_message), "Disabled (not implemented yet) drive with SCSI ID: %d.", scsi_id);
                // TODO: reload if requested? or will happen next restart.
            }
        }
    }

    return "/done.shtml";
}

const char *
cgi_handler_bluescsi_debug(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]) {
    int i = 0;
    uint8_t mask = 0;
    printf("cgi_handler_bluescsi_debug iNumParams: %d\n", iNumParams);
    for (i = 0; i < iNumParams; i++) {
        if (strcmp(pcParam[i] , "debug_mask") == 0) {
            mask = (uint8_t)atoi(pcValue[i]);
            snprintf(g_cgi_message, sizeof(g_cgi_message), "Enabled debug with mask: %d", mask);

            if (mask == 0) {
                bluescsi_debug(0, false);
                snprintf(g_cgi_message, sizeof(g_cgi_message), "Disabled debug.");
            } else {
                printf("cgi_handler_bluescsi_debug mask: %d\n", mask);
                bluescsi_debug(mask, true);
            }
        }
    }
    return "/done.shtml";
}

const char *
cgi_handler_bluescsi_logs(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]) {
    memset(g_cgi_message, 0, sizeof(g_cgi_message));
    bluescsi_log(reinterpret_cast<uint8_t *>(g_cgi_message));
    return "/done.shtml";
}

const char *
cgi_handler_bluescsi_restart(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]) {
    int i = 0;

    printf("cgi_handler_bluescsi_restart iNumParams: %d\n", iNumParams);
    for (i = 0; i < iNumParams; i++) {
        if (strcmp(pcParam[i] , "type") == 0) {
            if (strcmp(pcValue[i], "bootloader") == 0) {
                bluescsi_restart(true);
            } else if (strcmp(pcValue[i], "normal") == 0) {
                bluescsi_restart(false);
            } else { // reload
                bluescsi_reload();
            }
        }
    }
    snprintf(g_cgi_message, sizeof(g_cgi_message), "Restarted BlueSCSI - Currently there is a bug where i2c will not re-init with a soft reboot.");
    return "/done.shtml";
}

const char *
cgi_handler_bluescsi_create_drive(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]) {
    int i = 0;
    uint8_t scsi_id = 9;
    uint16_t size_mb = 0;
    printf("cgi_handler_bluescsi_create_drive iNumParams: %d\n", iNumParams);
    for (i = 0; i < iNumParams; i++) {
        /* check if parameter is "scsiid" */
        if (strcmp(pcParam[i] , "create_drive_scsi_id") == 0) {
            scsi_id = (uint8_t)atoi(pcValue[i]);
            printf("Create drive found create_drive_scsi_id: %d\n", scsi_id);
        } else if (strcmp(pcParam[i] , "create_drive_size_mb") == 0) {
            size_mb = (uint16_t)atoi(pcValue[i]);
            printf("Create drive found create_drive_size_mb: %d\n", size_mb);
        }
    }
    if (scsi_id < 8 && size_mb > 0) {
        bluescsi_drive_create(scsi_id, size_mb);
    }
    snprintf(g_cgi_message, sizeof(g_cgi_message), "Created Drive: HD%d %dMB.hda", scsi_id, size_mb);
    return "/done.shtml";
}

const char *
cgi_handler_bluescsi_eject_cd(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]) {
    int i = 0;
    printf("iNumParams: %d\n", iNumParams);
    for (i = 0; i < iNumParams; i++) {
        if (strcmp(pcParam[i] , "scsiid") == 0) {
            auto scsi_id = (uint8_t)atoi(pcValue[i]);
            printf("Eject cgi handler with ID: %d\n", scsi_id);
            bluescsi_drive_eject(scsi_id);
        }
    }

    return "/index.shtml";
}

void cgi_init()
{
    http_set_cgi_handlers(cgi_handlers, 6);
}