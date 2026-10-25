#ifndef FUNTRACKS_APPLICATION_DIAGNOSTICS_H
#define FUNTRACKS_APPLICATION_DIAGNOSTICS_H

#include "base_types.h"
#include "platform/ft_fs.h"

int ft_diag_publish_build_information(void);
void ft_diag_set_debug_log_file_name(const char *file_name);
int ft_diag_initialize_debug_log(void);
int ft_diag_shutdown_debug_log(void);
int ft_diag_debug_log(const char *format, ...);

/* Storage remains in its existing owners until the original layout is proven. */
extern char g_diag_default_debug_log_file_name[256];
#ifndef FT_DEBUG_LOG_SWITCHES_DEFINED
#define FT_DEBUG_LOG_SWITCHES_DEFINED
/* Debug log switches, three bytes in a row (0x004BAC80). */
typedef struct FtDebugLogSwitches {
    unsigned char enabled;
    unsigned char console_output;
    unsigned char file_output;
} FtDebugLogSwitches;
#endif
extern FtDebugLogSwitches g_diag_debug_log_switches;
/* Fichier du journal (Default.fil), ouvert à la première écriture. */
extern FtFsFile *g_diag_debug_log_stream;

#endif
