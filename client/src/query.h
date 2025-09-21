#ifndef _QUERY_H
#define _QUERY_H

#include <sys/socket.h>
#include <netinet/in.h>

extern char serverName[256];

char* getRuleValue(char* szSRule);
void modifyRuleValue(char* szSRule, char* szMValue);

void handleQueries(int sListen, int iAddrSize, struct sockaddr_in client, char *pBuffer);

#endif