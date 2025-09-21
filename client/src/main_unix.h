#ifndef _MAIN_UNIX_H
#define _MAIN_UNIX_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

// Unix network includes
#include "network_unix.h"

// Basic RakNet includes
#include "RakNetworkFactory.h"
#include "RakClientInterface.h"
#include "BitStream.h"

// Custom includes
#include "netgame_unix.h"

// Global variables
extern char g_szNickName[32];
extern RakClientInterface *pRakClient;

// Function declarations
bool LoadSettings();
void Log(char *fmt, ...);

#endif // _MAIN_UNIX_H

struct stVehiclePool
{
    int iDoesExist;
    float fPos[3];
    int iModelID;
};

extern int iAreWeConnected, iConnectionRequested, iSpawned, iGameInited, iSpawnsAvailable;
extern int iReconnectTime;
extern PLAYERID g_myPlayerID;
extern char g_szNickName[32];

extern struct stPlayerInfo playerInfo[MAX_PLAYERS];
extern struct stVehiclePool vehiclePool[MAX_VEHICLES];

extern PLAYERID imitateID;

void handleQueries(char *s, int len);
void Log ( char *fmt, ... );
void SaveTextDrawData ( WORD wTextID, TEXT_DRAW_TRANSMIT *pData, CHAR* cText );
void gen_random(char *s, const int len);
extern RakClientInterface *pRakClient;