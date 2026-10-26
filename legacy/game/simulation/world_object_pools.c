/* World object pools, weather and cameras (0x0041CD60-0x0041D17F). Original file proven by its constant pool 0x00479880-0x0047988F: 0.0 and 0.0f, second copies after those of ft_sim_create_world_objects (0x00479850, 0x00479870). */
#include "simulation/world_object_pools.h"
#include "reconstruction/global_data_links.h"

#define FT_ARENA_ALLOCATED_BYTE_COUNT \
    g_game_arena_allocated_byte_count
#define FT_DYNAMIC_WORLD_BOUNDS_BASE \
    ((uint32_t)(uintptr_t)&g_dynamic_world_object_bounds_storage[0])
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
    uint32_t bounds;
    int32_t owner_offset;
    uint32_t allocation;

    ft_sim_initialize_skid_mark_pool();

    allocation = ft_platform_allocate_from_memory_arena(
        FT_MAIN_MEMORY_ARENA,
        FT_DYNAMIC_WORLD_OWNER_STORAGE_SIZE);
    FT_DYNAMIC_WORLD_OWNER_SLOTS = allocation;
    FT_ARENA_ALLOCATED_BYTE_COUNT += FT_DYNAMIC_WORLD_OWNER_STORAGE_SIZE;
    if (allocation == 0u) {
        ft_app_fatal_out_of_memory();
    }

    owner_offset = 0;
    bounds = FT_DYNAMIC_WORLD_BOUNDS_BASE;
    object = (FtDynamicWorldObject *)FT_DYNAMIC_WORLD_OBJECTS;
    do {
        memset(object, 0, sizeof(int32_t));
        if (ft_scene_allocate_world_spatial_object(
                ((uint8_t *)FT_DYNAMIC_WORLD_OWNER_SLOTS) + owner_offset,
                bounds,
                1,
                0,
                0,
                -1,
                0) == -1) {
            ft_diag_debug_log("Error while creating the world");
            exit(1);
        }
        ensure_dynamic_world_owner_slots(FT_DYNAMIC_WORLD_OWNER_SLOTS);

        owner_offset += FT_DYNAMIC_WORLD_OWNER_SLOT_SIZE;
        bounds += FT_DYNAMIC_WORLD_BOUNDS_STRIDE;
        ++object;
    } while (object < FT_DYNAMIC_WORLD_OBJECTS_END);

    ft_sim_initialize_world_weather_and_cameras();
}
#undef FT_ARENA_ALLOCATED_BYTE_COUNT
#undef FT_WORLD_CREATION_ERROR_MESSAGE
#undef FT_DYNAMIC_WORLD_BOUNDS_BASE
#undef FT_DYNAMIC_WORLD_OWNER_SLOTS
#undef FT_MAIN_MEMORY_ARENA
#undef FT_DYNAMIC_WORLD_OBJECTS
#undef FT_DYNAMIC_WORLD_OBJECTS_END

/* Origine : 0x0041CE10 InitializeWorldObjectSlotPool. */
/* Alloue les objets spatiaux de l'anneau des traces de pneus, chacun rattaché à la zone des
 * géométries, puis remet l'anneau à son premier emplacement. */
void ft_sim_initialize_skid_mark_pool(void)
{
    int32_t offset;
    FtAddress32 allocation;

    allocation = ft_platform_allocate_from_memory_arena(
        g_race_memory_arena,
        FT_SIM_SKID_MARK_SPATIAL_SLOTS_SIZE);
    g_sim_skid_mark_spatial_slots = allocation;
    g_game_arena_allocated_byte_count += FT_SIM_SKID_MARK_SPATIAL_SLOTS_SIZE;
    if (allocation == 0u) {
        ft_app_fatal_out_of_memory();
    }

    offset = 0;
    do {
        /* Chaque objet vise d'abord la première géométrie ; la trace posée plus tard
         * (process_active_car_effect_set0.c) le rattache à la sienne. */
        if (ft_scene_allocate_world_spatial_object(
                ((uint8_t *)g_sim_skid_mark_spatial_slots) + offset,
                (FtAddress32)(uintptr_t)&g_sim_skid_mark_geometry,
                0,
                0,
                0,
                -1,
                0) == -1) {
            ft_diag_debug_log("Maximum of objects reached!\n");
            exit(1);
        }
        offset += FT_SIM_SKID_MARK_SPATIAL_SLOT_SIZE;
    } while (offset < FT_SIM_SKID_MARK_SPATIAL_SLOTS_SIZE);

    g_sim_skid_mark_next_index = 0;
}


#define g_app_selected_track_index g_app_selected_track_index
#define g_car_state_base g_car_state_base

/* Origine : 0x0041CE90 InitializeWorldWeatherAndCameras. */
void ft_sim_initialize_world_weather_and_cameras(void)
{
    FtAddress32 bounds;
    int32_t remaining;
    int32_t owner_offset;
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
        g_race_level_info = ft_platform_allocate_from_memory_arena(g_race_memory_arena, 0x9C40u);
        g_sim_weather_secondary_bounds = ft_platform_allocate_from_memory_arena(g_race_memory_arena, 0x9C40u);

        bounds_camera_index = 0;
        if (g_race_player_view_count > bounds_camera_index) {
            do {
                FtWeatherBoundsHeader *bounds_header;
                if (bounds_camera_index == 0)
                    bounds = g_race_level_info;
                else
                    bounds = g_sim_weather_secondary_bounds;
                bounds_header = (FtWeatherBoundsHeader *)(uintptr_t)bounds;
                ++bounds_camera_index;
                bounds_header->first = 0;
                bounds_header->second = 0;
            } while (g_race_player_view_count > bounds_camera_index);
        }

        g_sim_weather_spatial_owners = ft_platform_allocate_from_memory_arena(
            g_race_memory_arena,
            g_race_player_view_count * 9 * 32);
        (*(int32_t *)&g_game_arena_allocated_byte_count) += g_race_player_view_count * 9 * 32;
        if (g_sim_weather_spatial_owners == 0)
            ft_app_fatal_out_of_memory();

        camera_index = 0;
        if (g_race_player_view_count > camera_index) {
            owner_offset = 0;
            do {
                remaining = 9;
                zero = 0;
                do {
                    if (camera_index == 0) {
                        if (ft_scene_allocate_world_spatial_object(
                                ((uint8_t *)g_sim_weather_spatial_owners) + owner_offset,
                                g_race_level_info,
                                2, 200, zero, 1000, zero) == -1) {
                            ft_diag_debug_log("Error while creating the weather");
                            exit(1);
                        }
                    } else if (camera_index == 1) {
                        if (ft_scene_allocate_world_spatial_object(
                                ((uint8_t *)g_sim_weather_spatial_owners) + owner_offset,
                                g_sim_weather_secondary_bounds,
                                2, 200, zero, 1000, zero) == -1) {
                            ft_diag_debug_log("Error while creating the weather");
                            exit(1);
                        }
                    } else {
                        ft_diag_debug_log("Error, does not support more than 2 cameras!!!\n");
                        exit(1);
                    }

                    ((FtWeatherSpatialOwner *)(uintptr_t)(((uint8_t *)g_sim_weather_spatial_owners) + owner_offset))->position_x =
                        (int32_t)*(double *)(uintptr_t)(((uint8_t *)g_car_state_base) + 0);
                    ((FtWeatherSpatialOwner *)(uintptr_t)(((uint8_t *)g_sim_weather_spatial_owners) + owner_offset))->position_y =
                        (int32_t)*(double *)(uintptr_t)(((uint8_t *)g_car_state_base) + 8);
                    ((FtWeatherSpatialOwner *)(uintptr_t)(((uint8_t *)g_sim_weather_spatial_owners) + owner_offset))->position_z =
                        (int32_t)*(double *)(uintptr_t)(((uint8_t *)g_car_state_base) + 16);
                    ((FtWeatherSpatialOwner *)(uintptr_t)(((uint8_t *)g_sim_weather_spatial_owners) + owner_offset))->angle_x = zero;
                    ((FtWeatherSpatialOwner *)(uintptr_t)(((uint8_t *)g_sim_weather_spatial_owners) + owner_offset))->angle_y = zero;
                    ((FtWeatherSpatialOwner *)(uintptr_t)(((uint8_t *)g_sim_weather_spatial_owners) + owner_offset))->angle_z = zero;
                    ft_scene_insert_world_spatial_object((FtWeatherSpatialOwner *)(uintptr_t)(((uint8_t *)g_sim_weather_spatial_owners) + owner_offset));
                    owner_offset += 0x20;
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
                    ((int32_t *)g_sim_weather_sound_handles)[camera_index] =
                        ft_sound_start_positional_sound(1,0,0,-1,0,0,0,0,0);
                }
                if (g_race_speed_range_rule_mode == 3) {
                    ((int32_t *)g_sim_weather_sound_handles)[camera_index] =
                        ft_sound_start_positional_sound(1,0,2,-1,0,0,0,0,0);
                }
                ++camera_index;
            } while (g_race_player_view_count > camera_index);
        }
    }
}
#undef g_app_selected_track_index
#undef g_car_state_base
