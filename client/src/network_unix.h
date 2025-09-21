#ifndef _NETWORK_UNIX_H
#define _NETWORK_UNIX_H

#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "NetworkTypes.h"
#include "RakClientInterface.h"

extern char g_szHostOrIp[0xFF];
extern int g_iPort;
extern char g_szNickName[32];
extern RakClientInterface* pRakClient;

#endif // _NETWORK_UNIX_H