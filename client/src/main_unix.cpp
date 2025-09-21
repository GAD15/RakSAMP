#ifdef _WIN32
#include "main.h"
#else
#include "main_unix.h"
#endif

#include <chrono>

DWORD GetTickCount() {
    using namespace std::chrono;
    auto now = system_clock::now();
    auto duration = now.time_since_epoch();
    return (DWORD)duration_cast<milliseconds>(duration).count();
}

static bool quit = false;

int main(int argc, char** argv)
{
    // Initialize
    pRakClient = RakNetworkFactory::GetRakClientInterface();

    printf("SA:MP Client 0.3.7\n");
    printf("(C) 2005-2015 San Andreas Multiplayer Team\n");
    
    if(!LoadSettings())
    {
        puts("Failed to load settings from the xmlfile.");
        getc(stdin);
        return 0;
    }

    // Try to Connect
    printf("Connecting to %s:%d...\n", g_szHostOrIp, g_iPort);

    while(pRakClient->Connect(g_szHostOrIp, g_iPort, 0, 0, 5) == false)
    {
        puts("Connection failed. Retrying...");
        SLEEP(1000);
    }

    puts("Connected. Joining game...");

    char szPlayerName[32];
    strcpy(szPlayerName, g_szNickName);
    RakNet::BitStream bsAuth;
    bsAuth.Write((BYTE)ID_AUTH);
    bsAuth.Write((BYTE)AUTH_TYPE_NETSIGNATURE);
    bsAuth.Write(szPlayerName, 32);
    pRakClient->Send(&bsAuth, HIGH_PRIORITY, RELIABLE, 0);

    // Main Loop
    while(!quit) {
        UpdateNetwork();
        SLEEP(5);

        DWORD tick = GetTickCount();
        if(dwAutoRunTick && tick - dwAutoRunTick > 5000) {
            dwAutoRunTick = 0;
        }
    }

    // Cleanup
    if(pRakClient) {
        pRakClient->Disconnect(0);
    }
    RakNetworkFactory::DestroyRakClientInterface(pRakClient);

    return 0;
}

void Log ( char *fmt, ... )
{
    CHAR buffer[512];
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