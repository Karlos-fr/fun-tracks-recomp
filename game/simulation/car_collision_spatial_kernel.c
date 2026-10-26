/*
 * Builds the car collision spatial result from the world geometry collection.
 *
 * 0x00412F00 is a C function with an __asm block, not assembler: its
 * prologue and body are cl code, and it has no FPO record because the
 * block moves the stack (EBP frame). Its file of origin is not proven; it
 * stays an object of its own between world_geometry_pipeline and
 * update_car_track_interaction.
 * Compiler profile: MSVC 4.2 /O2 /G5
 */
#include "game/world/world_geometry_pipeline.h"
#include "game/simulation/car_collision_spatial_kernel.h"
#include "game/simulation/update_car_track_interaction.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/active_car_sound_response.h"
#include "game/simulation/active_car_surface_effect.h"
#include "game/simulation/animated_object.h"
#include "game/simulation/dynamic_world_object_insert.h"
#include "game/simulation/dynamic_world_object_pool.h"
#include "game/simulation/dynamic_world_object_update.h"
#include "game/simulation/eligible_car_race_times.h"
#include "game/simulation/ghost_car_playback.h"
#include "game/simulation/participant_speed_range_flags.h"
#include "game/simulation/race_participant_vehicles.h"
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"

#define FT_COLLISION_DISTANCE_SENTINEL 1000000000L

/* Grille de la géométrie du décor (world/world_geometry_pipeline.h). */
#define FT_WORLD_GEOMETRY_CELL_WIDTH (g_world_geometry_collection_state.cell_width)
#define FT_WORLD_GEOMETRY_ROW_DEPTH (g_world_geometry_collection_state.cell_height)
#define FT_WORLD_GEOMETRY_ROW_CELL_COUNT (g_world_geometry_collection_state.column_count)
#define FT_WORLD_GEOMETRY_CELL_TABLE (g_world_geometry_collection_state.cells)

/* Candidate scratch of 0x00412F00 (.bss). The program references only
 * 0x005C2F40 and 0x005C2F48 before the next referenced address 0x005C30D0,
 * so the extent is at most 0x190 bytes: 50 candidates. */
/* Origine : 0x005C2F40 g_FtCollisionSpatialScratch. */
static FtSpatialHit g_collision_spatial_scratch[50];

/* Bloc résultat rendu aux appelants (0x004C53E0 dans l'original, au milieu de la zone de travail
 * 0x004C53D8..0x004C5483 du noyau ; les autres mots de cette zone ne servent que pendant l'appel). */
static FtSimTrackContact g_sim_track_contact_result;

/* Origine : 0x00412F00 BuildCarCollisionSpatialObject412F00. */
/*
 * Cherche le triangle du décor sous un point et rend le contact avec la piste (type, normale,
 * trois sommets dans le monde, étiquettes de l'objet) aux routines de mise à jour des voitures.
 *
 * fixed_position, fixed_depth : coordonnées X et Z du point ; choisissent la cellule de la grille.
 * fixed_height : hauteur comparée à la moyenne de chaque triangle candidat.
 * Retour : le bloc résultat, type -1 si aucun triangle ; il reste valable jusqu'à l'appel suivant.
 *
 * Les deux parcours de bornes, en assembleur dans l'original (arguments en registres), sont
 * appelés en C (game/simulation/spatial_bounds.c).
 */
FtSimTrackContact *ft_sim_probe_track_contact(
    int32_t fixed_position,
    int32_t fixed_height,
    int32_t fixed_depth)
{
    FtSimTrackContact *result = &g_sim_track_contact_result;
    const FtSpatialCell *cell;
    FtSpatialHit *candidate_end;
    const FtSpatialHit *best;
    const FtSpatialHit *scan;
    const FtSpatialObject *object;
    const int32_t *triangle;
    const int32_t *vertex0;
    const int32_t *vertex1;
    const int32_t *vertex2;
    int32_t origin_x, origin_y, origin_z;
    int32_t best_distance;
    int32_t best_kind;
    int32_t kind;
    int32_t distance;
    int32_t ax, ay, az;
    int32_t bx, by, bz;

    cell = (const FtSpatialCell *)FT_WORLD_GEOMETRY_CELL_TABLE
        + (fixed_depth / FT_WORLD_GEOMETRY_ROW_DEPTH) * FT_WORLD_GEOMETRY_ROW_CELL_COUNT
        + fixed_position / FT_WORLD_GEOMETRY_CELL_WIDTH;

    /* Recomp (étape 8.1) : les deux parcours de bornes (assembleur 0x004466A8 et 0x00446711)
     * sont en C (game/simulation/spatial_bounds.c), vérifiés contre l'original par tests/units. */
    candidate_end = ft_sim_collect_lower_bound_hits(
        cell->lower_items, cell->lower_count,
        fixed_depth, fixed_position, g_collision_spatial_scratch);
    candidate_end = ft_sim_collect_upper_bound_hits(
        cell->upper_items, cell->upper_count,
        fixed_depth, fixed_position, candidate_end);

    if (candidate_end == g_collision_spatial_scratch) {
        result->surface_code = -1;
        return result;
    }

    best_kind = 79;
    best = g_collision_spatial_scratch;
    if (candidate_end > g_collision_spatial_scratch + 1) {
        best_distance = FT_COLLISION_DISTANCE_SENTINEL;
        for (scan = g_collision_spatial_scratch; candidate_end > scan; scan++) {
            distance = ft_sim_average_indexed_triplet_value_with_bias(scan, fixed_position, fixed_depth);
            distance -= fixed_height;
            if (distance < 0) {
                distance = -distance;
            } else {
                distance *= distance;
            }
            /* Genre de surface : mot haut du premier mot du triangle. */
            kind = scan->triplet[0] >> 16;
            /* Prefer the nearest triangle, but keep one whose kind is 40..79
             * against a nearer one of another kind. */
            if ((best_distance > distance && (kind < 40 || kind > 79))
                    || ((best_distance > distance || kind < 40 || kind > 79)
                        && best_kind >= 40 && best_kind <= 79)) {
                best_kind = kind;
                best_distance = distance;
                best = scan;
            }
        }
    }

    /* La recherche ne connaît que le début de l'objet ; c'est un objet spatial du monde. */
    object = (const FtSpatialObject *)best->owner;
    triangle = best->triplet;
    origin_x = object->coord_0c;
    origin_y = object->coord_10;
    origin_z = object->coord_14;
    vertex0 = object->mesh_04->vertices[triangle[1]];
    vertex1 = object->mesh_04->vertices[triangle[2]];
    vertex2 = object->mesh_04->vertices[triangle[3]];

    /* Normal: (vertex0 - vertex1) x (vertex2 - vertex1). */
    ax = vertex0[0] - vertex1[0];
    ay = vertex0[1] - vertex1[1];
    az = vertex0[2] - vertex1[2];
    bx = vertex2[0] - vertex1[0];
    by = vertex2[1] - vertex1[1];
    bz = vertex2[2] - vertex1[2];
    result->surface_code = triangle[0] >> 16;
    result->normal[0] = ay * bz - az * by;
    result->normal[1] = az * bx - ax * bz;
    result->normal[2] = ax * by - ay * bx;

    /* Vertices in world space: x and z offset by the origin, y measured down. */
    result->vertices[0][0] = origin_x + vertex0[0];
    result->vertices[0][1] = vertex0[1] - origin_y;
    result->vertices[0][2] = vertex0[2] + origin_z;
    result->vertices[1][0] = origin_x + vertex1[0];
    result->vertices[1][1] = vertex1[1] - origin_y;
    result->vertices[1][2] = vertex1[2] + origin_z;
    result->vertices[2][0] = origin_x + vertex2[0];
    result->vertices[2][1] = vertex2[1] - origin_y;
    result->vertices[2][2] = origin_z + vertex2[2];
    /* Premier mot de l'objet spatial : l'objet lui-même. */
    result->object = object->link_or_self_00;
    result->track_segment = object->placement_component;
    result->object_kind = object->object_tag;
    return result;
}
