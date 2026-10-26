/**
 * @file software_render_frame_advance.h
 * @brief Séquence de rendu des menus et paramètres du rendu logiciel.
 */
/**
 * @file software_render_frame_advance.h
 * @brief Données globales définies par software_render_frame_advance.c.
 */
#ifndef FT_GAME_RENDERER_SOFTWARE_RENDER_FRAME_ADVANCE_H
#define FT_GAME_RENDERER_SOFTWARE_RENDER_FRAME_ADVANCE_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Ombres employées par le rendu des menus. */
extern uint8_t *g_gfx_active_level_shadow_data;
/** Image en cours de la séquence de rendu des menus. */
extern int32_t g_render_sequence_frame_index;
/** Enregistrement en cours de la séquence de rendu. */
extern int32_t g_render_sequence_record_index;
/** Séquence de rendu des menus (default.psq). */
extern int32_t *g_render_sequence_record_table;
/** Taille de default.psq en octets. */
extern int32_t g_render_sequence_record_table_byte_size;
/** Zone de travail commune du rendu logiciel. */
extern uint8_t *g_software_render_shared_workspace;

#ifdef __cplusplus
}
#endif

#endif
