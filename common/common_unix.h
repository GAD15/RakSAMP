#ifndef COMMON_UNIX_H
#define COMMON_UNIX_H

#include <stdint.h>

// Windows to Unix type mappings
typedef uint8_t  BYTE;
typedef uint16_t WORD;
typedef uint32_t DWORD;
typedef float    FLOAT;
typedef char     CHAR;

typedef uint32_t BOOL;
#define TRUE 1
#define FALSE 0

#define CALLBACK

#ifdef isfinite
#undef isfinite
#endif

#include "common.h"
#undef vsnprintf
#undef isfinite

#endif // COMMON_UNIX_H