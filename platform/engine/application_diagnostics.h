#ifndef FUNTRACKS_APPLICATION_DIAGNOSTICS_H
#define FUNTRACKS_APPLICATION_DIAGNOSTICS_H

#include "game/base_types.h"
#include "platform/ft_fs.h"

int ft_diag_publish_build_information(void);
int ft_diag_initialize_debug_log(void);
/**
 * Arrête le journal et ferme son fichier. Renvoie 1, ou 0 si la fermeture a échoué.
 * En 1997, le flux fermé restait noté ; il est oublié ici, car un FtFsFile fermé est libéré.
 */
int ft_diag_shutdown_debug_log(void);
int ft_diag_debug_log(const char *format, ...);

/* Storage remains in its existing owners until the original layout is proven. */
#ifndef FT_DEBUG_LOG_SWITCHES_DEFINED
#define FT_DEBUG_LOG_SWITCHES_DEFINED
/* Debug log switches, three bytes in a row (0x004BAC80). */
typedef struct FtDebugLogSwitches {
    unsigned char enabled;
    unsigned char console_output;
    unsigned char file_output;
} FtDebugLogSwitches;
#endif
/** Fichier du journal (Default.fil), ouvert à la première écriture. */
extern FtFsFile *g_diag_debug_log_stream;

extern int32_t g_diag_last_diagnostic_line;
extern int32_t g_diag_registered_memory_resources_initialized[1];

#endif
