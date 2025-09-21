#include "main_unix.h"
#include "xmlsets_unix.h"
#include <stdarg.h>

// Global variables
char g_szNickName[32];
RakClientInterface *pRakClient;

// Local variables
static bool quit = false;

int main(int argc, char** argv)
{
    // Initialize
    pRakClient = RakNetworkFactory::GetRakClientInterface();

    printf("SA:MP Client 0.3.7 (Minimal Unix Build)\n");
    printf("(C) 2005-2015 San Andreas Multiplayer Team\n");
    
    if(!LoadSettings())
    {
        puts("Failed to load settings.");
        getc(stdin);
        return 0;
    }

    // Try to Connect
    printf("Connecting to %s:%d...\n", g_szHostOrIp, g_iPort);

    while(pRakClient->Connect(g_szHostOrIp, g_iPort, 0, 0, 5) == false)
    {
        puts("Connection failed. Retrying...");
        usleep(1000 * 1000); // 1 second
    }

    puts("Connected.");

    // Main Loop
    while(!quit)
    {
        // Process packets
        Packet *packet;
while((packet = pRakClient->Receive()))
        {
            printf("Received packet with ID: %d\n", packet->data[0]);
            pRakClient->DeallocatePacket(packet);
        }

        usleep(5 * 1000); // 5ms
    }

    // Cleanup
    if(pRakClient)
    {
        pRakClient->Disconnect(0);
    }
    RakNetworkFactory::DestroyRakClientInterface(pRakClient);

    return 0;
}

void Log(char *fmt, ...)
{
    char buffer[512];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);

    printf("%s\n", buffer);

    FILE *flLog = fopen("client.log", "at");
    if(flLog)
    {
        fprintf(flLog, "%s\n", buffer);
        fclose(flLog);
    }
}