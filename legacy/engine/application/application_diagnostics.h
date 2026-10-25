#ifndef FUNTRACKS_APPLICATION_DIAGNOSTICS_H
#define FUNTRACKS_APPLICATION_DIAGNOSTICS_H

#include "base_types.h"

int PublishBuildInformation(void);
void SetDebugLogFileName(const char *file_name);
int InitializeDebugLog(void);
int ShutdownDebugLog(void);
int DebugLog(const char *format, ...);

/* Storage remains in its existing owners until the original layout is proven. */
extern char g_FtDefaultDebugLogFileName[256];
#ifndef FT_DEBUG_LOG_SWITCHES_DEFINED
#define FT_DEBUG_LOG_SWITCHES_DEFINED
/* Debug log switches, three bytes in a row (0x004BAC80). */
typedef struct FtDebugLogSwitches {
    unsigned char enabled;
    unsigned char console_output;
    unsigned char file_output;
} FtDebugLogSwitches;
#endif
extern FtDebugLogSwitches g_FtDebugLogSwitches;
extern FtAddress32 g_FtDebugLogStream;

#endif
