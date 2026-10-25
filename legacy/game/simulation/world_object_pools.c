/* World object pools, weather and cameras (0x0041CD60-0x0041D17F). Original file proven by its constant pool 0x00479880-0x0047988F: 0.0 and 0.0f, second copies after those of ft_sim_create_world_objects (0x00479850, 0x00479870). */
#include "simulation/world_object_pools.h"
#include "reconstruction/global_data_links.h"

#define FT_ARENA_ALLOCATED_BYTE_COUNT \
    g_FtArenaAllocatedByteCountByOffset494960
#define FT_DYNAMIC_WORLD_BOUNDS_BASE \
    ((unsigned long)(uintptr_t)&g_dynamic_world_object_bounds_storage[0])
#define FT_DYNAMIC_WORLD_OWNER_SLOTS \
    g_FtDynamicWorldOwnerSlotsByOffset54F994
#define FT_MAIN_MEMORY_ARENA g_FtMainMemoryArenaByOffset55307C
#define FT_DYNAMIC_WORLD_OBJECTS \
    ((unsigned long)(uintptr_t)&g_dynamic_world_objects[0])
#define FT_DYNAMIC_WORLD_OBJECTS_END \
    ((FtDynamicWorldObject *)&g_dynamic_world_objects[20000])

/* Origine : 0x0041CD60 InitializeDynamicWorldObjectPool. */
/* Initialize the slot pool, allocate its owners and create each spatial object.
 * Parameters: none.
 * Returns: nothing; allocation/creation failures invoke the original handlers.
 */
void ft_sim_initialize_dynamic_world_object_pool(void)
{
    FtDynamicWorldObject *object;
    unsigned long bounds;
    long owner_offset;
    unsigned long allocation;

    ft_sim_initialize_world_object_slot_pool();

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
        memset(object, 0, sizeof(long));
        if (ft_scene_allocate_world_spatial_object(
                FT_DYNAMIC_WORLD_OWNER_SLOTS + owner_offset,
                bounds,
                1,
                0,
                0,
                -1,
                0) == -1) {
            ft_diag_debug_log("Error while creating the world");
            exit(1);
        }
        EnsureDynamicWorldOwnerSlots(FT_DYNAMIC_WORLD_OWNER_SLOTS);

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

#define FT_ARENA_ALLOCATED_BYTE_COUNT \
    g_FtArenaAllocatedByteCountByOffset494960
#define FT_MAIN_MEMORY_ARENA g_FtMainMemoryArenaByOffset55307C
#define FT_WORLD_OBJECT_SLOT_COUNT g_FtWorldObjectSlotCountByOffset5532F0
#define FT_WORLD_OBJECT_SLOT_RECORDS \
    g_FtWorldObjectSlotRecordsByOffset563CEC
#define FT_WORLD_OBJECT_SHARED_BOUNDS \
    ((FtAddress32)(uintptr_t)&g_FtWorldObjectSharedBoundsByOffset568C40)

/* Origine : 0x0041CE10 InitializeWorldObjectSlotPool. */
void ft_sim_initialize_world_object_slot_pool(void)
{
    int32_t offset;
    FtAddress32 allocation;

    allocation = ft_platform_allocate_from_memory_arena(
        FT_MAIN_MEMORY_ARENA,
        FT_WORLD_OBJECT_SLOT_STORAGE_SIZE);
    FT_WORLD_OBJECT_SLOT_RECORDS = allocation;
    FT_ARENA_ALLOCATED_BYTE_COUNT += FT_WORLD_OBJECT_SLOT_STORAGE_SIZE;
    if (allocation == 0u) {
        ft_app_fatal_out_of_memory();
    }

    offset = 0;
    do {
        if (ft_scene_allocate_world_spatial_object(
                FT_WORLD_OBJECT_SLOT_RECORDS + offset,
                FT_WORLD_OBJECT_SHARED_BOUNDS,
                0,
                0,
                0,
                -1,
                0) == -1) {
            ft_diag_debug_log("Maximum of objects reached!\n");
            exit(1);
        }
        offset += FT_WORLD_OBJECT_SLOT_SIZE;
    } while (offset < FT_WORLD_OBJECT_SLOT_STORAGE_SIZE);

    FT_WORLD_OBJECT_SLOT_COUNT = 0;
}
#undef FT_ARENA_ALLOCATED_BYTE_COUNT
#undef FT_MAIN_MEMORY_ARENA
#undef FT_WORLD_OBJECT_SLOT_COUNT
#undef FT_WORLD_OBJECT_SLOT_RECORDS
#undef FT_WORLD_OBJECT_SHARED_BOUNDS
#undef FT_MAXIMUM_OBJECTS_REACHED_MESSAGE


#define g_app_selected_track_index g_app_selected_track_index
#define g_FtWeatherMode g_race_speed_range_rule_mode
#define g_FtWeatherState (g_FtObservedAbsoluteData_00563CF4)
#define g_FtMainMemoryArena g_FtMainMemoryArenaByOffset55307C
#define g_FtCameraCount g_race_player_view_count
#define g_FtWeatherBoundsPrimary (*(FtAddress32 *)(g_FtObservedAbsoluteData_00563C30 + 0x4))
#define g_FtWeatherBoundsSecondary (*(FtAddress32 *)g_FtObservedAbsoluteData_00563C30)
#define g_FtWeatherSpatialOwners (*(FtAddress32 *)g_FtObservedAbsoluteData_00553030)
#define g_FtArenaAllocatedByteCount (*(int32_t *)&g_FtArenaAllocatedByteCountByOffset494960)
#define g_car_state_base g_car_state_base
#define g_FtWeatherError "Error while creating the weather"
#define g_FtTooManyCamerasError "Error, does not support more than 2 cameras!!!\n"
#define g_FtWeatherSoundHandles ((int32_t *)g_FtOpaqueZeroFillRegion_00525E50)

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

    g_FtWeatherState = 0;
    g_FtWeatherMode = 0;
    if (g_app_selected_track_index == 0) g_FtWeatherMode = 1;
    if (g_app_selected_track_index == 4) g_FtWeatherMode = 2;
    if (g_app_selected_track_index == 1) g_FtWeatherMode = 3;

    if (g_FtWeatherMode == 1 || g_FtWeatherMode == 2) {
        g_FtWeatherBoundsPrimary = ft_platform_allocate_from_memory_arena(g_FtMainMemoryArena, 0x9C40u);
        g_FtWeatherBoundsSecondary = ft_platform_allocate_from_memory_arena(g_FtMainMemoryArena, 0x9C40u);

        bounds_camera_index = 0;
        if (g_FtCameraCount > bounds_camera_index) {
            do {
                FtWeatherBoundsHeader *bounds_header;
                if (bounds_camera_index == 0)
                    bounds = g_FtWeatherBoundsPrimary;
                else
                    bounds = g_FtWeatherBoundsSecondary;
                bounds_header = (FtWeatherBoundsHeader *)(uintptr_t)bounds;
                ++bounds_camera_index;
                bounds_header->first = 0;
                bounds_header->second = 0;
            } while (g_FtCameraCount > bounds_camera_index);
        }

        g_FtWeatherSpatialOwners = ft_platform_allocate_from_memory_arena(
            g_FtMainMemoryArena,
            g_FtCameraCount * 9 * 32);
        g_FtArenaAllocatedByteCount += g_FtCameraCount * 9 * 32;
        if (g_FtWeatherSpatialOwners == 0)
            ft_app_fatal_out_of_memory();

        camera_index = 0;
        if (g_FtCameraCount > camera_index) {
            owner_offset = 0;
            do {
                remaining = 9;
                zero = 0;
                do {
                    if (camera_index == 0) {
                        if (ft_scene_allocate_world_spatial_object(
                                g_FtWeatherSpatialOwners + owner_offset,
                                g_FtWeatherBoundsPrimary,
                                2, 200, zero, 1000, zero) == -1) {
                            ft_diag_debug_log(g_FtWeatherError);
                            exit(1);
                        }
                    } else if (camera_index == 1) {
                        if (ft_scene_allocate_world_spatial_object(
                                g_FtWeatherSpatialOwners + owner_offset,
                                g_FtWeatherBoundsSecondary,
                                2, 200, zero, 1000, zero) == -1) {
                            ft_diag_debug_log(g_FtWeatherError);
                            exit(1);
                        }
                    } else {
                        ft_diag_debug_log(g_FtTooManyCamerasError);
                        exit(1);
                    }

                    ((FtWeatherSpatialOwner *)(uintptr_t)(g_FtWeatherSpatialOwners + owner_offset))->position_x =
                        (int32_t)*(double *)(uintptr_t)(g_car_state_base + 0);
                    ((FtWeatherSpatialOwner *)(uintptr_t)(g_FtWeatherSpatialOwners + owner_offset))->position_y =
                        (int32_t)*(double *)(uintptr_t)(g_car_state_base + 8);
                    ((FtWeatherSpatialOwner *)(uintptr_t)(g_FtWeatherSpatialOwners + owner_offset))->position_z =
                        (int32_t)*(double *)(uintptr_t)(g_car_state_base + 16);
                    ((FtWeatherSpatialOwner *)(uintptr_t)(g_FtWeatherSpatialOwners + owner_offset))->angle_x = zero;
                    ((FtWeatherSpatialOwner *)(uintptr_t)(g_FtWeatherSpatialOwners + owner_offset))->angle_y = zero;
                    ((FtWeatherSpatialOwner *)(uintptr_t)(g_FtWeatherSpatialOwners + owner_offset))->angle_z = zero;
                    ft_scene_insert_world_spatial_object((FtWeatherSpatialOwner *)(uintptr_t)(g_FtWeatherSpatialOwners + owner_offset));
                    owner_offset += 0x20;
                    --remaining;
                } while (remaining != 0);
                ++camera_index;
            } while (g_FtCameraCount > camera_index);
        }

        (*(double *)g_FtObservedAbsoluteData_00563D28)=0.0;
        (*(double *)g_FtObservedAbsoluteData_00563D38)=0.0;
        g_sim_participant0_speed_range_flag=0; g_sim_participant1_speed_range_flag=0;
        (*(int32_t *)(g_FtObservedAbsoluteData_00525E18 + 0x18))=0; (*(int32_t *)(g_FtObservedAbsoluteData_00525E18 + 0x20))=0;
        (*(int32_t *)(g_FtObservedAbsoluteData_00525E18 + 0x1c))=0; (*(int32_t *)(g_FtObservedAbsoluteData_00525E18 + 0x24))=0;
    }

    if (g_FtWeatherMode == 1 || g_FtWeatherMode == 2 || g_FtWeatherMode == 3) {
        camera_index = 0;
        if (g_FtCameraCount > camera_index) {
            do {
                if (g_FtWeatherMode == 1) {
                    g_FtWeatherSoundHandles[camera_index] =
                        ft_sound_start_positional_sound(1,0,0,-1,0,0,0,0,0);
                }
                if (g_FtWeatherMode == 3) {
                    g_FtWeatherSoundHandles[camera_index] =
                        ft_sound_start_positional_sound(1,0,2,-1,0,0,0,0,0);
                }
                ++camera_index;
            } while (g_FtCameraCount > camera_index);
        }
    }
}
#undef g_app_selected_track_index
#undef g_FtWeatherMode
#undef g_FtWeatherState
#undef g_FtMainMemoryArena
#undef g_FtCameraCount
#undef g_FtWeatherBoundsPrimary
#undef g_FtWeatherBoundsSecondary
#undef g_FtWeatherSpatialOwners
#undef g_FtArenaAllocatedByteCount
#undef g_car_state_base
#undef g_FtWeatherError
#undef g_FtTooManyCamerasError
#undef g_FtWeatherSoundHandles
