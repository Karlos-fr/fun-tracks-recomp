/**
 * @file race_world_initialization.h
 * @brief Préparation du monde de la course : objets spatiaux, météo et objets du monde.
 */
#ifndef FUNTRACKS_RACE_WORLD_INITIALIZATION_H
#define FUNTRACKS_RACE_WORLD_INITIALIZATION_H
#include <stdio.h>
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
    FT_CAR_AUXILIARY_STATE_SIZE = 200,
    FT_CAR_STATE_SIZE = (int32_t)sizeof(FtSimCar)
};
#pragma pack(pop)

/**
 * Sépare le mot de genre de chaque objet de placement : les bits 12 à 15, 16 à 23 et 24 à 31
 * vont dans g_world_object_component_table (trois mots par objet), seuls les bits 0 à 11 (le
 * genre) restent dans la table de placement.
 */
void ft_sim_split_placement_kind_components(void);
/**
 * @brief Alloue la table de sélection d'octets du rendu (64 Kio alignés sur 64 Kio) et la partage avec le
 *        rendu du monde, qui reçoit aussi la table de mélange des couleurs de la course.
 * @return La table alignée.
 */
uint8_t *ft_sim_initialize_renderer_byte_lookup(void);
/** Crée les objets spatiaux du décor d'après la table de placement du niveau, les tables des objets
 * de collision, des sons, des objets animés et des émetteurs, puis les objets des voitures (caisse,
 * roues, ombre, nom, flèche du joueur) ; prépare aussi les textures du niveau et la vue du rendu.
 * L'appelant (0x00418BD0) ignore le résultat. */
void ft_sim_create_world_objects(void);

/** Disposition de la réserve des objets dynamiques (world_object_pools.c). */
enum FtSimDynamicWorldPoolLayout {
    FT_DYNAMIC_WORLD_OBJECT_COUNT = 200,
    FT_DYNAMIC_WORLD_OWNER_SLOT_SIZE = (int)sizeof(FtAnimatedObjectTransform),
    FT_DYNAMIC_WORLD_OWNER_STORAGE_SIZE = FT_DYNAMIC_WORLD_OBJECT_COUNT * FT_DYNAMIC_WORLD_OWNER_SLOT_SIZE,
    FT_DYNAMIC_WORLD_BOUNDS_STRIDE = 800,
    FT_DYNAMIC_WORLD_BOUNDS_STORAGE_SIZE = 160000
};
/**
 * @brief Arrête le jeu (manque de mémoire) si l'allocation des objets du monde a échoué.
 * @param allocation Allocation vérifiée.
 */
static __inline void ensure_dynamic_world_owner_slots(const FtAnimatedObjectTransform *allocation)
{
    if (allocation == 0) {
        ft_app_fatal_out_of_memory();
    }
}
/** Disposition de l'anneau des traces de pneus (world_object_slot_pool.c). */
enum FtSimSkidMarkPoolLayout {
    FT_SIM_SKID_MARK_COUNT = 700,
    FT_SIM_SKID_MARK_SPATIAL_SLOT_SIZE = (int)sizeof(FtAnimatedObjectTransform),
    FT_SIM_SKID_MARK_SPATIAL_SLOTS_SIZE = FT_SIM_SKID_MARK_COUNT * FT_SIM_SKID_MARK_SPATIAL_SLOT_SIZE,
    FT_SIM_SKID_MARK_GEOMETRY_SIZE = 196,
    FT_SIM_SKID_MARK_GEOMETRY_STORAGE_SIZE = FT_SIM_SKID_MARK_COUNT * FT_SIM_SKID_MARK_GEOMETRY_SIZE
};
/** Position de départ de la première voiture (x, y, z arrondis) ; aucun
 *  lecteur dans l'original. */
extern int32_t g_sim_first_car_start_position[3];

/** Composantes du genre de chaque objet de placement. */
extern FtWorldObjectComponents *g_world_object_component_table;

#endif
