/**
 * @file canada_texture_loading.h
 * @brief Textures de la scène du Canada des menus.
 */
/**
 * @file canada_texture_loading.h
 * @brief Données globales définies par canada_texture_loading.c.
 */
#ifndef FT_GAME_APPLICATION_CANADA_TEXTURE_LOADING_H
#define FT_GAME_APPLICATION_CANADA_TEXTURE_LOADING_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Tampon de lecture des fichiers de textures du Canada. */
extern uint8_t *g_app_canada_texture_load_buffer;
/** Pages de textures du Canada (64 Kio chacune). */
extern uint8_t *g_app_canada_texture_page_table_anchor[30];

#ifdef __cplusplus
}
#endif

#endif
