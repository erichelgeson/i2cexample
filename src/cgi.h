/**
 * Copyright (c) Eric Helgeson 2024
 * All rights reserved
 *
 */

#ifndef __CGI_H__
#define __CGI_H__


inline char g_cgi_message[4096];/** stores any messages from cgi for done.shtml */

void  cgi_init();
const char * cgi_handler_ping_bluescsi(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]);
const char * cgi_handler_bluescsi_eject_cd(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]);
const char * cgi_handler_bluescsi_create_drive(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]);
const char * cgi_handler_bluescsi_restart(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]);
const char * cgi_handler_bluescsi_logs(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]);
const char * cgi_handler_bluescsi_debug(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]);
const char * cgi_handler_bluescsi_eject_or_disable(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]);
const char * cgi_handler_bluescsi_dir(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]);
#endif // __CGI_H__
