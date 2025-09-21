#ifndef NETWORK_DEFS_H
#define NETWORK_DEFS_H

#ifdef _WIN32
#include <windows.h>
#else
#include <stdint.h>
typedef uint16_t WORD;
#endif

#define NETCODE_CONNCOOKIELULZ 0x6969

extern unsigned int _uiRndSrvChallenge;

// Network settings
#ifndef SOCKET
typedef int SOCKET;
#endif

#endif // NETWORK_DEFS_H