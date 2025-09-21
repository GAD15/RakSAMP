#ifdef _WIN32
#include "xmlsets.h"
#else
#include "xmlsets_unix.h"
#include "netgame_unix.h"
#endif

#include <string.h>

bool LoadSettings()
{
    // Set default values for now
    g_szNickName[0] = 'P';
    g_szNickName[1] = 'l';
    g_szNickName[2] = 'a';
    g_szNickName[3] = 'y';
    g_szNickName[4] = 'e';
    g_szNickName[5] = 'r';
    g_szNickName[6] = '\0';

    strncpy(g_szHostOrIp, "127.0.0.1", sizeof(g_szHostOrIp) - 1);
    g_szHostOrIp[sizeof(g_szHostOrIp) - 1] = '\0';

    g_iPort = 7777;
    
    return true;
}