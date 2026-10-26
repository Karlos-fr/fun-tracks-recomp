/**
 * @file renderer_byte_lookup.c
 * @brief Arène mémoire de la course et tables de combinaison de couleurs 256×256 du rendu.
 *
 * Données seules : ft_platform_allocate_from_memory_arena (0x0045B0E0) est dans
 * memory_resource_management.c ; le fichier d'origine de ces globales non initialisées n'est
 * pas prouvé.
 */
#include "game/data/absolute_symbols.h"
#include "game/application/race_session_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/renderer/renderer_byte_lookup.h"
#include "game/simulation/active_car_auxiliary_position.h"

/** Arène mémoire de la course, créée au chargement de la session ; la plupart des tampons de
 *  la course y sont pris. */
/* Origine : 0x0055307C g_FtMainMemoryArenaByOffset55307C. */
int32_t g_race_memory_arena;
/** Table de superposition 256×256 : [source * 256 + fond] vaut source, ou fond si la source est
 *  0 (couleur transparente). Prise dans g_race_memory_arena, alignée sur 64 Kio. */
/* Origine : 0x00563CF8 g_FtRendererByteLookupAllocationByOffset563CF8. */
uint8_t *g_race_transparent_overlay_table;
/** Table de combinaison 256×256 du circuit (fichier .PAN), [source * 256 + fond] donne la
 *  couleur affichée ; sert aussi de table de couleurs des textes de la course. */
/* Origine : 0x00568C34 g_FtRendererStateByOffset568C34. */
uint8_t *g_race_color_blend_table;
/** Copie de g_race_color_blend_table lue par le rendu du monde. */
/* Origine : 0x005C53C4 g_FtRenderDataByOffset5C53C4. */
uint8_t *g_world_color_blend_table;

/** Copie de g_race_transparent_overlay_table lue par le rendu du monde. */
/* Origine : 0x005C5384 g_FtRenderDataByOffset5C5384. */
uint8_t *g_world_transparent_overlay_table;
