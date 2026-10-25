/* Journal storage; routines are in application_diagnostics.c. */
#include "application/application_diagnostics.h"
#ifndef FT_DEBUG_LOG_SWITCHES_DEFINED
#define FT_DEBUG_LOG_SWITCHES_DEFINED
/* Debug log switches, three bytes in a row (0x004BAC80). */
typedef struct FtDebugLogSwitches {
    unsigned char enabled;
    unsigned char console_output;
    unsigned char file_output;
} FtDebugLogSwitches;
#endif

/* Version string opening the file's data; no routine reads it. */
// GLOBAL: FUNWIN 0x004BAB78
char g_FtString004BAB78[] = "1.00.0";
// GLOBAL: FUNWIN 0x004BAB80
char g_FtDefaultDebugLogFileName[256] = "Default.fil";

// GLOBAL: FUNWIN 0x004BAC80
FtDebugLogSwitches g_FtDebugLogSwitches = { 0, 0, 0 };
