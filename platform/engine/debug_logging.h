/**
 * @file debug_logging.h
 * @brief Réglages du journal de mise au point.
 */
/**
 * @file debug_logging.h
 * @brief Données globales définies par debug_logging.c.
 */
#ifndef FT_PLATFORM_ENGINE_DEBUG_LOGGING_H
#define FT_PLATFORM_ENGINE_DEBUG_LOGGING_H

#include "game/base_types.h"
#include "game/application/game_lifecycle_graphics.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Interrupteurs du journal (actif, console, fichier). */
extern FtDebugLogSwitches g_diag_debug_log_switches;
/** Fichier du journal (Default.fil). */
extern char g_diag_default_debug_log_file_name[256];

#ifdef __cplusplus
}
#endif

#endif
