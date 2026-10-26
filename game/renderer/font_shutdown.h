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

extern FtRegisteredMemoryResourceReleaseCallback g_render_lft_font_cleanup_callback;
extern const char *g_render_lft_font_cleanup_name;
extern int32_t g_render_lft_font_cleanup_value;
extern int32_t g_render_lft_font_resource_owner;

#ifdef __cplusplus
}
#endif

#endif
