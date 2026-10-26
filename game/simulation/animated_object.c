/**
 * @file animated_object.c
 * @brief Adresses des tables du niveau chargé : placements, transformations, animations.
 *
 * Les routines qui les remplissent et les lisent sont dans race_world_initialization.c et
 * dynamic_world_simulation.c ; les adresses restent des entiers 32 bits jusqu'à l'étape 8.
 */
#include "game/base_types.h"
#include "game/simulation/car.h"
#include "game/world/world.h"
#include "game/application/race_session_loading.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/animated_object.h"

/**
 * Transformations des objets du niveau (FtAnimatedObjectTransform, 32 octets), une par
 * placement de g_sim_level_placements, dans le même ordre ; allouées au chargement du niveau.
 */
/* Origine : 0x0054F908 g_FtAnimatedObjectTransforms. */
FtAnimatedObjectTransform *g_sim_level_object_transforms;

/** Table de placement du niveau (FtSimPlacementTable), lue dans le fichier du circuit. */
/* Origine : 0x0054F9CC g_FtAnimatedObjectCountPointer. */
FtSimPlacementTable *g_sim_level_placements;

/**
 * Contenu du fichier LEVELS\<circuit>.POS : un mot par placement de g_sim_level_placements ;
 * -1 pour un placement sans entrée (les objets 350 et 351 avec entrée sont alors sautés).
 */
/* Origine : 0x00553064 g_FtAnimationSequenceTable. */
int32_t *g_sim_level_pos_entries;
