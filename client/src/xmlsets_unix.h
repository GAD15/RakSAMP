#ifndef _XMLSETS_UNIX_H
#define _XMLSETS_UNIX_H

#include "../../common/common_unix.h"
#include <sys/socket.h>
#include <netinet/in.h>

enum eRunModes
{
    RUNMODE_RCON,
    RUNMODE_BARE,
    RUNMODE_STILL,
    RUNMODE_NORMAL,
    RUNMODE_FOLLOWPLAYER,
    RUNMODE_FOLLOWPLAYERSVEHICLE,
    RUNMODE_PLAYROUTES,
};

struct stSettings
{
    bool bDebug;
    bool bPlayback;
    bool bAutoConnect;

    int RCONSocket;
    struct sockaddr_in RCONserver;
    struct sockaddr_in RCONclient;

    bool bConsole;
    bool bVisible;
    bool bSmoothWalk;
    bool bAimLock;

    eRunModes runMode;

    char szNickName[32];
    char szHostOrIp[0xFF];
    int iPort;
    char szPass[0xFF];
    char szBindIp[0xFF];
};

extern stSettings settings;
extern char g_szNickName[32];

bool LoadSettings();
void SaveSettings();

#endif // _XMLSETS_UNIX_H