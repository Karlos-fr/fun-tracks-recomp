/**
 * @file canada_shadow_loading.h
 * @brief Ombres de la scène du Canada des menus.
 */
/**
 * @file canada_shadow_loading.h
 * @brief Données globales définies par canada_shadow_loading.c.
 */
#ifndef FT_GAME_APPLICATION_CANADA_SHADOW_LOADING_H
#define FT_GAME_APPLICATION_CANADA_SHADOW_LOADING_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Tables d'ombre de la scène du Canada (trois blocs de 64 Kio). */
extern uint8_t *g_app_canada_shadow_tables[3];
/** Allocation qui contient les tables d'ombre du Canada. */
extern uint8_t *g_app_canada_shadow_workspace_allocation;

#ifdef __cplusplus
}
#endif

#endif
