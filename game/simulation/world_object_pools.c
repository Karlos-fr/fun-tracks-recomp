/* World object pools, weather and cameras (0x0041CD60-0x0041D17F). Original file proven by its constant pool 0x00479880-0x0047988F: 0.0 and 0.0f, second copies after those of ft_sim_create_world_objects (0x00479850, 0x00479870). */
#include "game/simulation/world_object_pools.h"
#include "game/data/global_data_links.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/world_asset_loading.h"
#include "game/data/unresolved_absolute_tables.h"
#include "game/renderer/renderer_byte_lookup.h"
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
#include "game/simulation/world_object_slot_pool.h"
#include "game/ui/pause_menu_overlay.h"
#include "game/world/transparent_sprite_object_update.h"

#define FT_ARENA_ALLOCATED_BYTE_COUNT \
    g_game_arena_allocated_byte_count
#define FT_DYNAMIC_WORLD_OWNER_SLOTS \
    g_sim_dynamic_world_owner_slots
#define FT_MAIN_MEMORY_ARENA g_race_memory_arena
#define FT_DYNAMIC_WORLD_OBJECTS \
    (&g_dynamic_world_objects[0])
#define FT_DYNAMIC_WORLD_OBJECTS_END \
    (&g_dynamic_world_objects[200])

/* Origine : 0x0041CD60 InitializeDynamicWorldObjectPool. */
/* Initialize the slot pool, allocate its owners and create each spatial object.
 * Parameters: none.
 * Returns: nothing; allocation/creation failures invoke the original handlers.
 */
void ft_sim_initialize_dynamic_world_object_pool(void)
{
    FtDynamicWorldObject *object;
    const uint8_t *bounds;
    int32_t owner_index;
    void *allocation;

    ft_sim_initialize_skid_mark_pool();

    allocation = ft_platform_allocate_from_memory_arena(
        FT_MAIN_MEMORY_ARENA,
        FT_DYNAMIC_WORLD_OWNER_STORAGE_SIZE);
    FT_DYNAMIC_WORLD_OWNER_SLOTS = (FtAnimatedObjectTransform *)allocation;
    FT_ARENA_ALLOCATED_BYTE_COUNT += FT_DYNAMIC_WORLD_OWNER_STORAGE_SIZE;
    if (allocation == 0) {
        ft_app_fatal_out_of_memory();
    }

    /* Un emplacement spatial et un maillage de 800 octets par objet dynamique. */
    owner_index = 0;
    bounds = g_dynamic_world_object_bounds_storage;
    object = (FtDynamicWorldObject *)FT_DYNAMIC_WORLD_OBJECTS;
    do {
        memset(object, 0, sizeof(int32_t));
        if (ft_scene_allocate_world_spatial_object(
                &FT_DYNAMIC_WORLD_OWNER_SLOTS[owner_index],
                (const FtWorldMesh *)bounds,
                1,
                0,
                0,
                -1,
                0) == -1) {
            ft_diag_debug_log("Error while creating the world");
            exit(1);
        }
        ensure_dynamic_world_owner_slots(FT_DYNAMIC_WORLD_OWNER_SLOTS);

        ++owner_index;
        bounds += FT_DYNAMIC_WORLD_BOUNDS_STRIDE;
        ++object;
    } while (object < FT_DYNAMIC_WORLD_OBJECTS_END);

    ft_sim_initialize_world_weather_and_cameras();
}
#undef FT_ARENA_ALLOCATED_BYTE_COUNT
#undef FT_WORLD_CREATION_ERROR_MESSAGE
#undef FT_DYNAMIC_WORLD_OWNER_SLOTS
#undef FT_MAIN_MEMORY_ARENA
#undef FT_DYNAMIC_WORLD_OBJECTS
#undef FT_DYNAMIC_WORLD_OBJECTS_END

/* Origine : 0x0041CE10 InitializeWorldObjectSlotPool. */
/* Alloue les objets spatiaux de l'anneau des traces de pneus, chacun rattaché à la zone des
 * géométries, puis remet l'anneau à son premier emplacement. */
void ft_sim_initialize_skid_mark_pool(void)
{
    int32_t index;
    void *allocation;

    allocation = ft_platform_allocate_from_memory_arena(
        g_race_memory_arena,
        FT_SIM_SKID_MARK_SPATIAL_SLOTS_SIZE);
    g_sim_skid_mark_spatial_slots = (FtAnimatedObjectTransform *)allocation;
    g_game_arena_allocated_byte_count += FT_SIM_SKID_MARK_SPATIAL_SLOTS_SIZE;
    if (allocation == 0) {
        ft_app_fatal_out_of_memory();
    }

    index = 0;
    do {
        /* Chaque objet vise d'abord la première géométrie ; la trace posée plus tard
         * (process_active_car_effect_set0.c) le rattache à la sienne. */
        if (ft_scene_allocate_world_spatial_object(
                &g_sim_skid_mark_spatial_slots[index],
                (const FtWorldMesh *)g_sim_skid_mark_geometry,
                0,
                0,
                0,
                -1,
                0) == -1) {
            ft_diag_debug_log("Maximum of objects reached!\n");
            exit(1);
        }
        ++index;
    } while (index < FT_SIM_SKID_MARK_COUNT);

    g_sim_skid_mark_next_index = 0;
}


#define g_app_selected_track_index g_app_selected_track_index
#define g_car_state_base g_car_state_base

/* Origine : 0x0041CE90 InitializeWorldWeatherAndCameras. */
void ft_sim_initialize_world_weather_and_cameras(void)
{
    uint8_t *bounds;
    int32_t remaining;
    int32_t owner_index;
    /* This position preserves the original loop CMP operands in the merged CU. */
    int32_t bounds_camera_index;
    int32_t camera_index;
    int32_t zero;

    (g_sim_weather_phase) = 0;
    g_race_speed_range_rule_mode = 0;
    if (g_app_selected_track_index == 0) g_race_speed_range_rule_mode = 1;
    if (g_app_selected_track_index == 4) g_race_speed_range_rule_mode = 2;
    if (g_app_selected_track_index == 1) g_race_speed_range_rule_mode = 3;

    if (g_race_speed_range_rule_mode == 1 || g_race_speed_range_rule_mode == 2) {
        g_race_level_info = (uint8_t *)ft_platform_allocate_from_memory_arena(g_race_memory_arena, 0x9C40u);
        g_sim_weather_secondary_bounds = (uint8_t *)ft_platform_allocate_from_memory_arena(g_race_memory_arena, 0x9C40u);

        bounds_camera_index = 0;
        if (g_race_player_view_count > bounds_camera_index) {
            do {
                FtWeatherBoundsHeader *bounds_header;
                if (bounds_camera_index == 0)
                    bounds = g_race_level_info;
                else
                    bounds = g_sim_weather_secondary_bounds;
                bounds_header = (FtWeatherBoundsHeader *)bounds;
                ++bounds_camera_index;
                bounds_header->first = 0;
                bounds_header->second = 0;
            } while (g_race_player_view_count > bounds_camera_index);
        }

        g_sim_weather_spatial_owners = (FtAnimatedObjectTransform *)ft_platform_allocate_from_memory_arena(
            g_race_memory_arena,
            g_race_player_view_count * 9 * (uint32_t)sizeof(FtAnimatedObjectTransform));
        (*(int32_t *)&g_game_arena_allocated_byte_count) += g_race_player_view_count * 9 * 32;
        if (g_sim_weather_spatial_owners == 0)
            ft_app_fatal_out_of_memory();

        camera_index = 0;
        if (g_race_player_view_count > camera_index) {
            owner_index = 0;
            do {
                remaining = 9;
                zero = 0;
                do {
                    if (camera_index == 0) {
                        if (ft_scene_allocate_world_spatial_object(
                                &g_sim_weather_spatial_owners[owner_index],
                                (const FtWorldMesh *)g_race_level_info,
                                2, 200, zero, 1000, zero) == -1) {
                            ft_diag_debug_log("Error while creating the weather");
                            exit(1);
                        }
                    } else if (camera_index == 1) {
                        if (ft_scene_allocate_world_spatial_object(
                                &g_sim_weather_spatial_owners[owner_index],
                                (const FtWorldMesh *)g_sim_weather_secondary_bounds,
                                2, 200, zero, 1000, zero) == -1) {
                            ft_diag_debug_log("Error while creating the weather");
                            exit(1);
                        }
                    } else {
                        ft_diag_debug_log("Error, does not support more than 2 cameras!!!\n");
                        exit(1);
                    }

                    g_sim_weather_spatial_owners[owner_index].position_x = (int32_t)g_car_state_base->position_x;
                    g_sim_weather_spatial_owners[owner_index].position_y = (int32_t)g_car_state_base->position_y;
                    g_sim_weather_spatial_owners[owner_index].position_z = (int32_t)g_car_state_base->position_z;
                    g_sim_weather_spatial_owners[owner_index].angle_x = zero;
                    g_sim_weather_spatial_owners[owner_index].angle_y = zero;
                    g_sim_weather_spatial_owners[owner_index].angle_z = zero;
                    ft_scene_insert_world_spatial_object(&g_sim_weather_spatial_owners[owner_index]);
                    ++owner_index;
                    --remaining;
                } while (remaining != 0);
                ++camera_index;
            } while (g_race_player_view_count > camera_index);
        }

        /* Bizarrerie d'origine : chaque paire de mots est mise à zéro par une écriture de double. */
        g_sim_precipitation_offset_x_by_camera[0]=0; g_sim_precipitation_offset_x_by_camera[1]=0;
        g_sim_precipitation_offset_y_by_camera[0]=0; g_sim_precipitation_offset_y_by_camera[1]=0;
        g_sim_participant0_speed_range_flag=0; g_sim_participant1_speed_range_flag=0;
        /* Les doubles sont mis à zéro mot par mot dans l'original. */
        g_sim_snow_sway_phase_by_camera[0]=0.0; g_sim_snow_sway_phase_by_camera[1]=0.0;
    }

    if (g_race_speed_range_rule_mode == 1 || g_race_speed_range_rule_mode == 2 || g_race_speed_range_rule_mode == 3) {
        camera_index = 0;
        if (g_race_player_view_count > camera_index) {
            do {
                if (g_race_speed_range_rule_mode == 1) {
                    g_sim_weather_sound_handles[camera_index] =
                        ft_sound_start_positional_sound(1,0,0,-1,0,0,0,0,0);
                }
                if (g_race_speed_range_rule_mode == 3) {
                    g_sim_weather_sound_handles[camera_index] =
                        ft_sound_start_positional_sound(1,0,2,-1,0,0,0,0,0);
                }
                ++camera_index;
            } while (g_race_player_view_count > camera_index);
        }
    }
}
#undef g_app_selected_track_index
#undef g_car_state_base
