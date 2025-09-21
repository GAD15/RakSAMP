#ifdef _WIN32
#include "netgame.h"
#else
#include "netgame_unix.h"
#endif
#include <stdio.h>

// Default connection settings
char g_szHostOrIp[0xFF] = "127.0.0.1";
int g_iPort = 7777;

// Network stats
float g_fNetworkSend = 0.0f;
float g_fNetworkRecv = 0.0f;
int g_iNetworkRecvLastFrame = 0;

// Auto-run timer
DWORD dwAutoRunTick = 0;

void UpdateNetwork(RakClientInterface *pRakClient)
{
    Packet *pkt;
    unsigned char packetIdentifier;

while((pkt = pRakClient->Receive()))
    {
        packetIdentifier = pkt->data[0];
        g_iNetworkRecvLastFrame++;

        switch(packetIdentifier)
        {
            case ID_AUTH:
                printf("Authentication successful\n");
                break;

            default:
                printf("Unhandled packet ID: %d\n", packetIdentifier);
                break;
        }

        pRakClient->DeallocatePacket(pkt);
    }
}