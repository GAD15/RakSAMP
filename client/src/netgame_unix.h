#ifndef _NETGAME_UNIX_H
#define _NETGAME_UNIX_H

#include <stdio.h>
#include "../../common/common_unix.h"
#include "network_unix.h"
#include "netgame.h"
#include "RakClientInterface.h"
#include "BitStream.h"
#include <unistd.h>

#define SLEEP(x) usleep((x) * 1000)

#ifndef SOCKET
typedef int SOCKET;
#endif

// Default connection settings
extern char g_szHostOrIp[0xFF];
extern int g_iPort;

// Network stats
extern float g_fNetworkSend;
extern float g_fNetworkRecv;
extern int g_iNetworkRecvLastFrame;

enum eAuthType
{
    AUTH_TYPE_NETSIGNATURE = 0,
};

enum eNetworkIDs
{
    ID_AUTH = 0,
};

// Client side network settings
static unsigned int g_uiNumOfEvents = 0;

#endif // _NETGAME_UNIX_H