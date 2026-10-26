/**
 * @file dynamic_world_object_pool.c
 * @brief Réserve des objets dynamiques du monde ; leur initialisation est dans
 * race_world_initialization.c.
 */
#include "game/data/absolute_symbols.h"
#include "game/world/world.h"
#include "game/simulation/dynamic_world_object.h"
#include "game/simulation/dynamic_world_object_pool.h"

#define FT_DYNAMIC_WORLD_BOUNDS_STORAGE_SIZE 0x27100
#define FT_DYNAMIC_WORLD_OBJECT_COUNT 200

/* Existing storage owner; initialization bodies live in race_world_initialization.c. */
/* Origine : 0x00528800 g_FtDynamicWorldObjectBoundsStorage. */
unsigned char g_dynamic_world_object_bounds_storage[FT_DYNAMIC_WORLD_BOUNDS_STORAGE_SIZE];
/* Origine : 0x0054F994 g_FtDynamicWorldOwnerSlotsByOffset54F994. */
/** Adresse des emplacements de propriétaire spatial des objets dynamiques (32 octets chacun). */
FtAnimatedObjectTransform *g_sim_dynamic_world_owner_slots;
/* Origine : 0x00563E10 g_FtDynamicWorldObjects. */
FtDynamicWorldObject g_dynamic_world_objects[FT_DYNAMIC_WORLD_OBJECT_COUNT];
