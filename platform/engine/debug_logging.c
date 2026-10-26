/**
 * @file debug_logging.c
 * @brief Réglages du journal de mise au point ; les routines sont dans application_diagnostics.c.
 */
#include "platform/engine/application_diagnostics.h"
#include "platform/engine/debug_logging.h"
#ifndef FT_DEBUG_LOG_SWITCHES_DEFINED
#define FT_DEBUG_LOG_SWITCHES_DEFINED
/* Debug log switches, three bytes in a row (0x004BAC80). */
typedef struct FtDebugLogSwitches {
    unsigned char enabled;
    unsigned char console_output;
    unsigned char file_output;
} FtDebugLogSwitches;
#endif

/* Origine : 0x004BAB80 g_FtDefaultDebugLogFileName. */
char g_diag_default_debug_log_file_name[256] = "Default.fil";

/* Origine : 0x004BAC80 g_FtDebugLogSwitches. */
FtDebugLogSwitches g_diag_debug_log_switches = { 0, 0, 0 };
