#ifndef RAKNET_MAIN_H
#define RAKNET_MAIN_H

#include <stdio.h>
#include <stdarg.h>
#include <unistd.h>

#ifndef SLEEP
#define SLEEP(ms) usleep((ms) * 1000)
#endif

#ifdef __cplusplus
extern "C" {
#endif
void Log(char *fmt, ...);
#ifdef __cplusplus
}
#endif

#endif // RAKNET_MAIN_H
