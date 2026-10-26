/**
 * @file renderer_byte_lookup.h
 * @brief Données globales définies par renderer_byte_lookup.c.
 */
#ifndef FT_GAME_RENDERER_RENDERER_BYTE_LOOKUP_H
#define FT_GAME_RENDERER_RENDERER_BYTE_LOOKUP_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Table de combinaison 256×256 du circuit (fichier .PAN), [source * 256 + fond] donne la
 *  couleur affichée ; sert aussi de table de couleurs des textes de la course. */
extern uint8_t *g_race_color_blend_table;
/** Arène mémoire de la course, créée au chargement de la session ; la plupart des tampons de
 *  la course y sont pris. */
extern int32_t g_race_memory_arena;
/** Table de superposition 256×256 : [source * 256 + fond] vaut source, ou fond si la source est
 *  0 (couleur transparente). Prise dans g_race_memory_arena, alignée sur 64 Kio. */
extern uint8_t *g_race_transparent_overlay_table;
/** Copie de g_race_color_blend_table lue par le rendu du monde. */
extern uint8_t *g_world_color_blend_table;
/** Copie de g_race_transparent_overlay_table lue par le rendu du monde. */
extern uint8_t *g_world_transparent_overlay_table;

#ifdef __cplusplus
}
#endif

#endif
