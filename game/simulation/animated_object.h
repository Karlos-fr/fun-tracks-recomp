/**
 * @file animated_object.h
 * @brief Données globales définies par animated_object.c.
 */
#ifndef FT_GAME_SIMULATION_ANIMATED_OBJECT_H
#define FT_GAME_SIMULATION_ANIMATED_OBJECT_H

#include "game/base_types.h"
#include "game/simulation/car.h"
#include "game/world/world.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Transformations des objets du niveau (FtAnimatedObjectTransform, 32 octets), une par
 * placement de g_sim_level_placements, dans le même ordre ; allouées au chargement du niveau.
 */
extern FtAnimatedObjectTransform *g_sim_level_object_transforms;
/** Table de placement du niveau (FtSimPlacementTable), lue dans le fichier du circuit. */
extern FtSimPlacementTable *g_sim_level_placements;
/**
 * Contenu du fichier LEVELS\<circuit>.POS : un mot par placement de g_sim_level_placements ;
 * -1 pour un placement sans entrée (les objets 350 et 351 avec entrée sont alors sautés).
 */
extern int32_t *g_sim_level_pos_entries;

#ifdef __cplusplus
}
#endif

#endif
