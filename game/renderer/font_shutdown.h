/**
 * @file font_shutdown.h
 * @brief Données globales définies par font_shutdown.c.
 */
#ifndef FT_GAME_RENDERER_FONT_SHUTDOWN_H
#define FT_GAME_RENDERER_FONT_SHUTDOWN_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Routine appelée à la libération : ft_render_shutdown_lft_font_system. */
extern FtRegisteredMemoryResourceReleaseCallback g_render_lft_font_cleanup_callback;
/** Nom de l'entrée du registre : la chaîne « fontExit() ». */
extern const char *g_render_lft_font_cleanup_name;
/** Valeur rangée avec l'entrée du registre (toujours 0). */
extern int32_t g_render_lft_font_cleanup_value;
/** Propriétaire des ressources des polices dans le registre, pris à l'initialisation ; la
 *  fermeture désactive toutes les ressources de ce propriétaire. */
extern int32_t g_render_lft_font_resource_owner;

#ifdef __cplusplus
}
#endif

#endif
