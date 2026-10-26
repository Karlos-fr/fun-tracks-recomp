#ifndef FUNTRACKS_RACE_WORLD_INITIALIZATION_H
#define FUNTRACKS_RACE_WORLD_INITIALIZATION_H
#include "game/base_types.h"
#include "game/renderer/palette.h"
#include "game/application/race_loading.h"
#include "game/application/race_render_and_audio_setup.h"
#include "render/world/world_scene.h"
#include "game/audio/positional_sound.h"
#include "game/application/fatal_error.h"
#include "platform/engine/memory_resource_management.h"
#include "render/software/lft_font.h"
#include "render/software/graphics_dispatch.h"
#include "platform/engine/application_diagnostics.h"
#include "game/data/global_data_links.h"
#include "game/simulation/car.h"
#include "game/data/absolute_symbols.h"
#include <stdlib.h>
#include <string.h>
#include "game/world/world.h"
#include <math.h>
#include "game/math/game_math.h"

#include "game/simulation/world_object_records.h"

#pragma pack(push, 4)
/** Objet spatial d'un flocon ou d'une goutte (world_object_pools.c), 32 octets. */
typedef struct FtWeatherSpatialOwner {
    struct FtSpatialObject *spatial_object;
    int32_t position_x;
    int32_t position_y;
    int32_t position_z;
    int32_t angle_x;
    int32_t angle_y;
    int32_t angle_z;
    int32_t movement_mode;
} FtWeatherSpatialOwner;

/** En-tête d'une zone de météo : deux mots remis à zéro par caméra. */
typedef struct FtWeatherBoundsHeader { int32_t first; int32_t second; } FtWeatherBoundsHeader;

/** Tailles des enregistrements de voiture. */
enum FtSimCarRecordSize {
    FT_CAR_AUXILIARY_STATE_SIZE = 0xC8,
    FT_CAR_STATE_SIZE = 0x484C
};
#pragma pack(pop)

void ft_sim_split_placement_kind_components(void);
uint8_t *ft_sim_initialize_renderer_byte_lookup(void);
void ft_sim_create_world_objects(void);

extern int32_t g_sim_lens_flare_count;
extern FtAnimatedObjectTransform *g_sim_lens_flare_objects;
extern int32_t g_sim_unread_world_reset_word;
extern FtSimCarNameSprite g_sim_car_name_sprites[8];
extern int sprintf(char *, const char *, ...);
/** Disposition de la réserve des objets dynamiques (world_object_pools.c). */
enum FtSimDynamicWorldPoolLayout {
    FT_DYNAMIC_WORLD_OBJECT_COUNT = 200,
    FT_DYNAMIC_WORLD_OWNER_SLOT_SIZE = 0x20,
    FT_DYNAMIC_WORLD_OWNER_STORAGE_SIZE = 0x1900,
    FT_DYNAMIC_WORLD_BOUNDS_STRIDE = 0x320,
    FT_DYNAMIC_WORLD_BOUNDS_STORAGE_SIZE = 0x27100
};
static __inline void ensure_dynamic_world_owner_slots(const FtAnimatedObjectTransform *allocation)
{
    if (allocation == 0) {
        ft_app_fatal_out_of_memory();
    }
}
/** Disposition de l'anneau des traces de pneus (world_object_slot_pool.c). */
enum FtSimSkidMarkPoolLayout {
    FT_SIM_SKID_MARK_COUNT = 700,
    FT_SIM_SKID_MARK_SPATIAL_SLOT_SIZE = 0x20,
    FT_SIM_SKID_MARK_SPATIAL_SLOTS_SIZE = FT_SIM_SKID_MARK_COUNT * FT_SIM_SKID_MARK_SPATIAL_SLOT_SIZE,
    FT_SIM_SKID_MARK_GEOMETRY_SIZE = 196,
    FT_SIM_SKID_MARK_GEOMETRY_STORAGE_SIZE = FT_SIM_SKID_MARK_COUNT * FT_SIM_SKID_MARK_GEOMETRY_SIZE
};
extern int abs(int value);
extern int32_t g_sim_first_car_start_position[3];

extern FtWorldObjectComponents *g_world_object_component_table;

#endif
