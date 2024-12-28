/**
 * Copyright (c) Eric Helgeson 2024
 * All rights reserved
 *
 */

#ifndef __CGI_H__
#define __CGI_H__

void  cgi_init();
const char * cgi_handler_ping_bluescsi(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]);
const char * cgi_handler_bluescsi_eject_cd(int iIndex, int iNumParams, char *pcParam[], char *pcValue[]);

#endif // __CGI_H__
