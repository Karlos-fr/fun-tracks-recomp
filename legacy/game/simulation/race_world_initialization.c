/* Audit 2026-10-17: reconstructed bodies 0x0041B350-0x0041F38D inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
/* Initialize the race world, object pools, cars and renderer resources.
 * Canonical bodies for 0041B350..0041E980; original object boundary unproven. */
#include "simulation/race_world_initialization.h"
extern long g_graphics_mode_selection;
#define FT_WORLD_OBJECT_SOURCE g_sim_animated_object_count_pointer
#define FT_MAIN_MEMORY_ARENA g_FtMainMemoryArenaByOffset55307C
#define FT_WORLD_OBJECT_COMPONENTS g_world_object_component_table

// GLOBAL: FUNWIN 0x0054F9B8
long g_FtObservedAbsoluteData_0054F9B8;

/* Origine : 0x00552E40 g_FtWorldObjectComponentTable. */
FtAddress32 g_world_object_component_table;

// GLOBAL: FUNWIN 0x005530BC
uint8_t g_FtObservedAbsoluteData_005530BC[12];

// GLOBAL: FUNWIN 0x00553460
long g_FtObservedAbsoluteData_00553460;

// GLOBAL: FUNWIN 0x00563DA0
long g_FtObservedAbsoluteData_00563DA0;

// GLOBAL: FUNWIN 0x005C2710
unsigned char g_FtObservedAbsoluteData_005C2710[480];


// FUNCTION: FUNWIN 0x0041B350
/*
 * Allocate three words per object, extract bits 12..15, 16..23 and 24..31,
 * and retain only bits 0..11 in the source record.
 * Parameters: none. Returns: nothing.
 */
void PrepareWorldObjectComponentsByOffset41B350(void)
{
    long index;
    unsigned long packed;

    FT_WORLD_OBJECT_COMPONENTS = ft_platform_allocate_from_memory_arena(
        FT_MAIN_MEMORY_ARENA,
        ((FtWorldObjectSourceTable *)FT_WORLD_OBJECT_SOURCE)->count *
            sizeof(FtWorldObjectComponents));
    /* Indexed accesses let MSVC form the original 20/12-byte cursors. */
    for (index = 0; index < ((FtWorldObjectSourceTable *)FT_WORLD_OBJECT_SOURCE)->count; ++index) {
        packed = ((FtWorldObjectSourceTable *)FT_WORLD_OBJECT_SOURCE)->records[index].packed_components;
        ((FtWorldObjectComponents *)FT_WORLD_OBJECT_COMPONENTS)[index].component_12_15 =
            (packed & 0xF000) >> 12;
        ((FtWorldObjectComponents *)FT_WORLD_OBJECT_COMPONENTS)[index].component_16_23 =
            (packed & 0xFF0000) >> 16;
        ((FtWorldObjectComponents *)FT_WORLD_OBJECT_COMPONENTS)[index].component_24_31 =
            packed >> 24;
        ((FtWorldObjectSourceTable *)FT_WORLD_OBJECT_SOURCE)->records[index].packed_components &= 0xFFF;
    }
}
#undef FT_WORLD_OBJECT_SOURCE
#undef FT_MAIN_MEMORY_ARENA
#undef FT_WORLD_OBJECT_COMPONENTS

#define FT_ARENA_ALLOCATED_BYTE_COUNT \
    g_FtArenaAllocatedByteCountByOffset494960
#define FT_MAIN_MEMORY_ARENA g_FtMainMemoryArenaByOffset55307C
#define FT_BYTE_LOOKUP_ALLOCATION \
    g_FtRendererByteLookupAllocationByOffset563CF8
#define FT_RENDERER_STATE_568C34 g_FtRendererStateByOffset568C34
#define FT_RENDER_DATA_5C53C4 g_FtRenderDataByOffset5C53C4

/* Origine : 0x0041B3F0 InitializeRendererByteLookup. */
FtAddress32 ft_sim_initialize_renderer_byte_lookup(void)
{
    FtAddress32 result;

    FT_BYTE_LOOKUP_ALLOCATION =
        ft_platform_allocate_from_memory_arena(FT_MAIN_MEMORY_ARENA, 0x20000u);
    FT_ARENA_ALLOCATED_BYTE_COUNT += 0x20000u;
    if (FT_BYTE_LOOKUP_ALLOCATION == 0u) {
        ft_app_fatal_out_of_memory();
    }
    FT_BYTE_LOOKUP_ALLOCATION =
        (FT_BYTE_LOOKUP_ALLOCATION + 0xFFFFu) & 0xFFFF0000u;
    result = ft_gfx_initialize_byte_selection_lookup_table(FT_BYTE_LOOKUP_ALLOCATION);
    g_FtRenderDataByOffset5C5384 = FT_BYTE_LOOKUP_ALLOCATION;
    FT_RENDER_DATA_5C53C4 = FT_RENDERER_STATE_568C34;
    return result;
}
#undef FT_ARENA_ALLOCATED_BYTE_COUNT
#undef FT_MAIN_MEMORY_ARENA
#undef FT_BYTE_LOOKUP_ALLOCATION
#undef FT_RENDERER_STATE_568C34
#undef FT_RENDER_DATA_5C53C4

#define FT_BYTES(address) ((unsigned char *)(uintptr_t)(address))
#define FT_LONG_AT(base,offset) (*(long *)(void *)(FT_BYTES(base)+(offset)))
#define FT_DOUBLE_AT(base,offset) (*(double *)(void *)(FT_BYTES(base)+(offset)))
#define FT_FLOAT_AT(base,offset) (*(float *)(void *)(FT_BYTES(base)+(offset)))
#define FT_ADDRESS(base,offset) ((FtAddress32)(uintptr_t)(FT_BYTES(base)+(offset)))
#define FT_TRANSFORM(base,offset) ((FtAnimatedObjectTransform *)(void *)(FT_BYTES(base)+(offset)))
#define FT_PLACEMENT_COUNT FT_LONG_AT(g_sim_animated_object_count_pointer,0)
#define FT_PLACEMENT(offset,field) FT_LONG_AT(g_sim_animated_object_count_pointer,(offset)+(field))
#define FT_PALETTE_MODE g_race_is_mip_mapping_enabled
#define FT_CATEGORY_BASE FT_LONG_AT(g_FtObservedAbsoluteData_0054F904,0)
#define FT_CATEGORY_COUNT g_FtWorldRecordCountByOffset54F954
#define FT_SECONDARY_COUNT (*(long *)(g_track_region_name + 0x38))
#define FT_HELPER_COUNT g_FtObservedAbsoluteData_0054F9B8
#define FT_SOUND_BASE FT_LONG_AT(g_FtObservedAbsoluteData_00553070,8)
#define FT_KIND_BASE FT_LONG_AT(g_FtObservedAbsoluteData_00563C64,4)
#define FT_HELPER_BASE g_FtObservedAbsoluteData_00553460
#define FT_SECONDARY_BASE FT_LONG_AT(g_FtObservedAbsoluteData_00525E68,4)
#define FT_COMPONENT_TRANSFORMS FT_LONG_AT(g_FtObservedAbsoluteData_00553780,4)
#define FT_NAME_TRANSFORMS FT_LONG_AT(g_FtObservedAbsoluteData_00553780,8)
#define FT_WHEEL_TRANSFORMS FT_LONG_AT(((unsigned char *)(g_track_region_name + 0x7c)),0)
#define FT_SPECIAL_TRANSFORMS FT_LONG_AT(((unsigned char *)(g_track_region_name + 0x30)),0)
#define FT_CATEGORY_ENABLED FT_LONG_AT(g_FtObservedAbsoluteData_00553084,0)
#define FT_ANGLE_SCALE 572.957795130822


/* Origine : 0x0041B460 CreateWorldObjects. */
/* Creates placement objects, category/sound records and car scene helpers.
 * Parameters: none. Returns: nothing; caller00418BD0 ignores EAX. */
void ft_sim_create_world_objects(void)
{
    int phase;
    long zero, one, two;
    long transform_offset, component_offset, placement_offset, loop_offset;
    long object_index;
    /* The original reuses one slot: special placement index, then name tile offset. */
    int auxiliary_offset;
    long lookup_offset, placement_type, category_offset;
    long helper_offset, kind_index, sound_offset;
    long participant_offset, wheel_offset, car_offset;
    unsigned char *bounds_cursor, *wheel_bounds_cursor, *special_bounds_cursor;
    long remaining, text_y;
    unsigned char *descriptor;
    long *renderer_words;
    FtAddress32 temporary_palette, aligned_palette;
    char path[52];

    auxiliary_offset = -1;
    phase = 0;
    ft_scene_initialize_world_memory_pools();
    FT_LONG_AT(g_world_renderer_state,0x58) = FT_LONG_AT(g_FtObservedAbsoluteData_00525E68,0);
    /* Capture once: the original keeps this base across both word stores. */
    renderer_words = (long *)(void *)FT_BYTES(g_world_renderer_state);
    if (g_sim_opponent_configuration_index < 3) {
        *(double *)(void *)(renderer_words + 12) = 1.0;
    } else {
        *(double *)(void *)(renderer_words + 12) = -1.0;
    }
    loop_offset = 0;
    do {
        FT_LONG_AT(g_world_dword_pool1000,loop_offset) = FT_LONG_AT(g_FtObservedAbsoluteData_005530F0,loop_offset);
        loop_offset += 4;
    } while (loop_offset < 36);
    temporary_palette = (FtAddress32)(uintptr_t)calloc(131072,1);
    aligned_palette = (temporary_palette + 65535) & 0xffff0000UL;
    if (FT_PALETTE_MODE == 0) {
        loop_offset = 0;
        do {
            ft_scene_build_texture_mipmaps((FtAddress32 *)(void *)FT_BYTES(loop_offset + g_world_dword_pool1000),500,0,0,64,64,100,FT_BYTES(aligned_palette),FT_BYTES(g_level_color_file_buffer)+8);
            loop_offset += 4;
        } while (loop_offset < 36);
    } else if (FT_PALETTE_MODE == 1) {
        ft_scene_load_or_build_palette_conversion_table(FT_BYTES(aligned_palette),FT_BYTES(g_level_color_file_buffer)+8);
        ft_scene_build_texture_mipmaps((FtAddress32 *)(void *)FT_BYTES(g_world_dword_pool1000),800,0,3,64,64,FT_LONG_AT(g_FtObservedAbsoluteData_0054F974,0)/256,FT_BYTES(aligned_palette),FT_BYTES(g_level_color_file_buffer)+8);
        loop_offset = 4;
        do {
            ft_scene_build_texture_mipmaps((FtAddress32 *)(void *)FT_BYTES(g_world_dword_pool1000+loop_offset),500,0,0,64,64,100,FT_BYTES(aligned_palette),FT_BYTES(g_level_color_file_buffer)+8);
            loop_offset += 4;
        } while (loop_offset < 36);
    }
    free(FT_BYTES(temporary_palette));
    one = 1;
    zero = 0;
    g_race_render_configuration_index_table[0] = one;
    g_race_render_configuration_index_table[1] = phase;
    g_race_render_configuration_index_table[2] = phase;
    g_race_render_configuration_index_table[3] = phase;
    g_race_render_configuration_index_table[4] = phase;
    two = 2;
    g_race_render_configuration_index_table[5] = phase;
    g_race_render_configuration_index_table[6] = phase;
    g_race_render_configuration_index_table[7] = phase;
    g_race_render_configuration_index_table[8] = two;
    g_race_render_configuration_index_table[9] = one;
    g_race_render_configuration_index_table[10] = one;
    g_race_render_configuration_index_table[11] = one;
    g_race_render_configuration_index_table[12] = one;
    g_race_render_configuration_index_table[13] = one;
    g_race_render_configuration_index_table[14] = one;
    g_race_render_configuration_index_table[15] = phase;
    g_race_render_configuration_index_table[16] = two;
    g_race_render_configuration_index_table[17] = one;
    g_race_render_configuration_index_table[18] = one;
    g_race_render_configuration_index_table[19] = one;
    g_race_render_configuration_index_table[20] = one;
    g_race_render_configuration_index_table[21] = one;
    g_race_render_configuration_index_table[22] = one;
    g_race_render_configuration_index_table[23] = phase;

    g_race_render_configuration_index = g_race_render_configuration_index_table[g_FtRaceModeByOffset55306C + (g_race_render_configuration_group + g_graphics_mode_selection * 4) * 2];
    g_race_display_mode_code = 6;
    if (g_graphics_mode_selection != 0) g_race_display_mode_code = 7;
    if (ft_scene_initialize_world_spatial_index(51200,51200,1500) == -1) ft_app_fatal_out_of_memory();
    g_sim_animated_object_transforms = ft_platform_allocate_from_memory_arena(g_FtMainMemoryArenaByOffset55307C,FT_PLACEMENT_COUNT * 32);
    g_FtArenaAllocatedByteCountByOffset494960 = g_FtArenaAllocatedByteCountByOffset494960 + (FT_PLACEMENT_COUNT * 32);
    if (g_sim_animated_object_transforms == 0) ft_app_fatal_out_of_memory();
    FT_CATEGORY_COUNT = 0;
    g_FtWorldRecordCountByOffset563CF0 = 0;
    g_FtWorldRecordCountByOffset563D78 = 0;
    FT_SECONDARY_COUNT = 0;
    FT_HELPER_COUNT = 0;

    object_index = 0;
    if (FT_PLACEMENT_COUNT > 0) {
        transform_offset = 0;
        component_offset = 0;
        placement_offset = 0;
        do {
            placement_type = FT_PLACEMENT(placement_offset,8);
            if (placement_type < 100) {
                if (ft_scene_allocate_world_spatial_object(g_sim_animated_object_transforms+transform_offset,g_level_mesh_data+FT_PLACEMENT(placement_offset,4)*4,0,placement_type,FT_LONG_AT(FT_COMPONENT_TRANSFORMS,component_offset),-1,FT_LONG_AT(g_world_object_component_table,component_offset)) == -1) {
                    ft_diag_debug_log("Error while creating the world");
                    exit(1);
                }
                FT_TRANSFORM(g_sim_animated_object_transforms,transform_offset)->position_x = FT_PLACEMENT(placement_offset,12) + 25600;
                FT_TRANSFORM(g_sim_animated_object_transforms,transform_offset)->position_y = FT_PLACEMENT(placement_offset,16);
                FT_TRANSFORM(g_sim_animated_object_transforms,transform_offset)->position_z = FT_PLACEMENT(placement_offset,20) + 25600;
                FT_TRANSFORM(g_sim_animated_object_transforms,transform_offset)->angle_x = 0;
                FT_TRANSFORM(g_sim_animated_object_transforms,transform_offset)->angle_y = 0;
                FT_TRANSFORM(g_sim_animated_object_transforms,transform_offset)->angle_z = 0;
                ft_scene_insert_world_spatial_object((void *)(g_sim_animated_object_transforms+transform_offset));
            }
            transform_offset += 32;
            component_offset += 12;
            placement_offset += 20;
            ++object_index;
        } while (FT_PLACEMENT_COUNT > object_index);
    }
    sprintf(path,"LEVELS\\%s%s.SRF",g_track_directory_prefix,g_track_region_name);
    object_index = 0;
    if (FT_PLACEMENT_COUNT > 0) {
        transform_offset = 0;
        component_offset = 0;
        placement_offset = 0;
        lookup_offset = 0;
        do {
            placement_type = FT_PLACEMENT(placement_offset,8);
            if (placement_type < 100) goto next_placement;
            if (placement_type >= 300 && placement_type < 350 && FT_CATEGORY_ENABLED == 0) goto next_placement;
            if (placement_type >= 150 && placement_type <= 199 && FT_CATEGORY_ENABLED == 0) goto next_placement;
            if (placement_type == 357 && FT_CATEGORY_ENABLED == 0) goto next_placement;
            if ((placement_type == 350 || placement_type == 351) && FT_LONG_AT(g_sim_animation_sequence_table,lookup_offset) != -1 && FT_CATEGORY_ENABLED == 0) goto next_placement;
                if (ft_scene_allocate_world_spatial_object(g_sim_animated_object_transforms+transform_offset,g_level_mesh_data+FT_PLACEMENT(placement_offset,4)*4,0,placement_type,FT_LONG_AT(FT_COMPONENT_TRANSFORMS,component_offset),-1,FT_LONG_AT(g_world_object_component_table,component_offset)) == -1) {
                    ft_diag_debug_log("Error while creating the world");
                    exit(1);
                }
                FT_TRANSFORM(g_sim_animated_object_transforms,transform_offset)->position_x = FT_PLACEMENT(placement_offset,12) + 25600;
                FT_TRANSFORM(g_sim_animated_object_transforms,transform_offset)->position_y = FT_PLACEMENT(placement_offset,16);
                FT_TRANSFORM(g_sim_animated_object_transforms,transform_offset)->position_z = FT_PLACEMENT(placement_offset,20) + 25600;
                FT_TRANSFORM(g_sim_animated_object_transforms,transform_offset)->angle_x = 0;
                FT_TRANSFORM(g_sim_animated_object_transforms,transform_offset)->angle_y = 0;
                FT_TRANSFORM(g_sim_animated_object_transforms,transform_offset)->angle_z = 0;
                ft_scene_insert_world_spatial_object((void *)(g_sim_animated_object_transforms+transform_offset));
            /* The original rereads the record type after each counter update
             * (counters may alias the record), through one cached address. */
            if (FT_PLACEMENT(placement_offset,8) >= 150 && FT_PLACEMENT(placement_offset,8) < 200) ++FT_CATEGORY_COUNT;
            if (400 <= FT_PLACEMENT(placement_offset,8) && FT_PLACEMENT(placement_offset,8) < 500) {
                if (FT_PLACEMENT(placement_offset,8) != 406 || g_app_selected_track_index != 1 || FT_CATEGORY_ENABLED != 0) ++g_FtWorldRecordCountByOffset563CF0;
            }
            if ((FT_PLACEMENT(placement_offset,8) >= 350 && FT_PLACEMENT(placement_offset,8) < 360) || FT_PLACEMENT(placement_offset,8) == 304) {
                if (FT_PLACEMENT(placement_offset,8) != 357 || FT_CATEGORY_ENABLED != 0) {
                    ++g_FtWorldRecordCountByOffset563D78;
                    if (FT_PLACEMENT(placement_offset,8) == 357 && auxiliary_offset == -1) {
                        ++g_FtWorldRecordCountByOffset563CF0;
                        auxiliary_offset = object_index;
                    }
                }
            }
            if (300 <= FT_PLACEMENT(placement_offset,8) && FT_PLACEMENT(placement_offset,8) < 350) {
                if (FT_PLACEMENT(placement_offset,8) != 302 || g_app_selected_track_index != 1 || FT_CATEGORY_ENABLED != 0) ++FT_SECONDARY_COUNT;
            }
            if (FT_PLACEMENT(placement_offset,8) == 354) ++FT_HELPER_COUNT;
next_placement:
            transform_offset += 32;
            component_offset += 12;
            placement_offset += 20;
            lookup_offset += 4;
            object_index += 1;
        } while (FT_PLACEMENT_COUNT > object_index);
    }

    if (FT_CATEGORY_COUNT > 0) {
        FT_CATEGORY_BASE = ft_platform_allocate_from_memory_arena(g_FtMainMemoryArenaByOffset55307C,FT_CATEGORY_COUNT*152);
        g_FtArenaAllocatedByteCountByOffset494960 += FT_CATEGORY_COUNT*152;
        if (FT_CATEGORY_BASE == 0) ft_app_fatal_out_of_memory();
        object_index = 0;
        if (FT_PLACEMENT_COUNT > 0) {
            category_offset = 0;
            placement_offset = 0;
            do {
                placement_type = FT_PLACEMENT(placement_offset,8);
                if (placement_type >= 150 && placement_type < 200) {
                    FT_LONG_AT(FT_CATEGORY_BASE,category_offset+4) = object_index;
                    category_offset += 152;
                }
                placement_offset += 20;
                ++object_index;
            } while (FT_PLACEMENT_COUNT > object_index);
        }
        category_offset = 0;
        zero = 0;
        for (object_index = 0; object_index < FT_CATEGORY_COUNT; ++object_index) {
            placement_offset = FT_LONG_AT(FT_CATEGORY_BASE+category_offset,4)*20;
            FT_LONG_AT(FT_CATEGORY_BASE+category_offset,0) = FT_PLACEMENT(placement_offset,8)-150;
            FT_DOUBLE_AT(FT_CATEGORY_BASE,category_offset+0x0c) = (double)(FT_PLACEMENT(placement_offset,12)+25600);
            FT_DOUBLE_AT(FT_CATEGORY_BASE,category_offset+0x14) = (double)FT_PLACEMENT(placement_offset,16);
            FT_DOUBLE_AT(FT_CATEGORY_BASE,category_offset+0x1c) = (double)(FT_PLACEMENT(placement_offset,20)+25600);
            /* Twelve cleared doubles: MSVC stores each 0.0 as two dwords
             * (one base reload per pair) and still emits the 0.0 literal. */
            FT_DOUBLE_AT(FT_CATEGORY_BASE,category_offset+0x24) = 0.0;
            FT_DOUBLE_AT(FT_CATEGORY_BASE,category_offset+0x2c) = 0.0;
            FT_DOUBLE_AT(FT_CATEGORY_BASE,category_offset+0x34) = 0.0;
            FT_DOUBLE_AT(FT_CATEGORY_BASE,category_offset+0x3c) = 0.0;
            FT_DOUBLE_AT(FT_CATEGORY_BASE,category_offset+0x44) = 0.0;
            FT_DOUBLE_AT(FT_CATEGORY_BASE,category_offset+0x4c) = 0.0;
            FT_DOUBLE_AT(FT_CATEGORY_BASE,category_offset+0x54) = 0.0;
            FT_DOUBLE_AT(FT_CATEGORY_BASE,category_offset+0x5c) = 0.0;
            FT_DOUBLE_AT(FT_CATEGORY_BASE,category_offset+0x64) = 0.0;
            FT_DOUBLE_AT(FT_CATEGORY_BASE,category_offset+0x6c) = 0.0;
            FT_DOUBLE_AT(FT_CATEGORY_BASE,category_offset+0x74) = 0.0;
            FT_DOUBLE_AT(FT_CATEGORY_BASE,category_offset+0x7c) = 0.0;
            FT_LONG_AT(FT_CATEGORY_BASE,category_offset+8) = zero;
            placement_type = FT_PLACEMENT(placement_offset,8);
            if (placement_type == 150) {
                FT_FLOAT_AT(FT_CATEGORY_BASE,category_offset+0x84) = 0.3f;
                FT_FLOAT_AT(FT_CATEGORY_BASE,category_offset+0x88) = 100.0f;
                FT_FLOAT_AT(FT_CATEGORY_BASE,category_offset+0x90) = (float)phase;
                phase += 4;
                FT_LONG_AT(FT_CATEGORY_BASE,category_offset+0x94) = 30;
                if (FT_LONG_AT(FT_CATEGORY_BASE,category_offset+0x94) <= phase) phase = 0;
            } else if (placement_type == 152) {
                FT_FLOAT_AT(FT_CATEGORY_BASE,category_offset+0x84) = 25.0f;
                FT_FLOAT_AT(FT_CATEGORY_BASE,category_offset+0x88) = 8000.0f;
            } else if (placement_type == 153) {
                FT_FLOAT_AT(FT_CATEGORY_BASE,category_offset+0x84) = 2.0f;
                FT_FLOAT_AT(FT_CATEGORY_BASE,category_offset+0x88) = 1500.0f;
            } else if (placement_type == 154) {
                FT_FLOAT_AT(FT_CATEGORY_BASE,category_offset+0x84) = 0.3f;
                FT_FLOAT_AT(FT_CATEGORY_BASE,category_offset+0x88) = 100.0f;
                FT_FLOAT_AT(FT_CATEGORY_BASE,category_offset+0x90) = (float)phase;
                phase += 4;
                FT_LONG_AT(FT_CATEGORY_BASE,category_offset+0x94) = 30;
                if (FT_LONG_AT(FT_CATEGORY_BASE,category_offset+0x94) <= phase) phase = 0;
            } else {
                ft_diag_debug_log("Ingen info om kollisions objektet!!\n");
                exit(zero);
            }
            category_offset += 152;
        }
    }
    if (0 < g_FtWorldRecordCountByOffset563CF0) {
        FT_SOUND_BASE = ft_platform_allocate_from_memory_arena(g_FtMainMemoryArenaByOffset55307C,g_FtWorldRecordCountByOffset563CF0*8);
        g_FtArenaAllocatedByteCountByOffset494960 += g_FtWorldRecordCountByOffset563CF0*8;
        if (FT_SOUND_BASE == 0) ft_app_fatal_out_of_memory();
        zero = 0;
        object_index = 0;
        if (FT_PLACEMENT_COUNT > object_index) {
            sound_offset = 0;
            placement_offset = 0;
            do {
                placement_type = FT_PLACEMENT(placement_offset,8);
                if ((placement_type >= 400 && placement_type < 499) || object_index == auxiliary_offset) {
                    if (placement_type != 406 || g_app_selected_track_index != 1 || FT_CATEGORY_ENABLED != 0 || object_index == auxiliary_offset) {
                        FT_LONG_AT(FT_SOUND_BASE,sound_offset) = object_index;
                        /* Two calls: MSVC shares their argument pushes and the
                         * kind argument is pushed inside each arm. */
                        if (object_index != auxiliary_offset) {
                            FT_LONG_AT(FT_SOUND_BASE,sound_offset+4) = ft_sound_start_positional_sound(1,0,FT_PLACEMENT(placement_offset,8)-400,-1,0,11000,0,0.0f,0.0f);
                        } else {
                            FT_LONG_AT(FT_SOUND_BASE,sound_offset+4) = ft_sound_start_positional_sound(1,0,0,-1,0,11000,0,0.0f,0.0f);
                        }
                        sound_offset += 8;
                    }
                }
                placement_offset += 20;
                ++object_index;
            } while (FT_PLACEMENT_COUNT > object_index);
        }
    }
    if (g_FtWorldRecordCountByOffset563D78 > 0) {
        FT_KIND_BASE = ft_platform_allocate_from_memory_arena(g_FtMainMemoryArenaByOffset55307C,g_FtWorldRecordCountByOffset563D78*12);
        g_FtArenaAllocatedByteCountByOffset494960 += g_FtWorldRecordCountByOffset563D78*12;
        if (FT_KIND_BASE == 0) ft_app_fatal_out_of_memory();
        if (FT_HELPER_COUNT > 0) {
            FT_HELPER_BASE = ft_platform_allocate_from_memory_arena(g_FtMainMemoryArenaByOffset55307C,FT_HELPER_COUNT*32);
            g_FtArenaAllocatedByteCountByOffset494960 += FT_HELPER_COUNT*32;
            if (FT_HELPER_BASE == 0) ft_app_fatal_out_of_memory();
        }
        kind_index = 0;
        object_index = 0;
        if (FT_PLACEMENT_COUNT > object_index) {
            helper_offset = 0;
            placement_offset = 0;
            lookup_offset = 0;
            do {
                placement_type = FT_PLACEMENT(placement_offset,8);
                if (placement_type < 350 || placement_type >= 360) goto other_kind;
                if (placement_type == 357 && FT_CATEGORY_ENABLED == 0) goto other_kind;
                if ((placement_type == 350 || placement_type == 351) && FT_LONG_AT(g_sim_animation_sequence_table,lookup_offset) != -1 && FT_CATEGORY_ENABLED == 0) goto other_kind;
                FT_LONG_AT(FT_KIND_BASE,kind_index*12) = object_index;
                FT_LONG_AT(FT_KIND_BASE,kind_index*12+4) = FT_PLACEMENT(placement_offset,8)-350;
                if (FT_LONG_AT(FT_KIND_BASE,kind_index*12+4) == 4 && 0 < FT_HELPER_COUNT) {
                    if (ft_scene_allocate_world_spatial_object(FT_HELPER_BASE+helper_offset,FT_ADDRESS(g_FtObservedInitializedBlock_00498388,0xa0),3,200,0,-1,0) == -1) {
                        ft_diag_debug_log("Error while creating lens flaires");
                        exit(1);
                    }
                    FT_TRANSFORM(FT_HELPER_BASE,helper_offset)->position_x = FT_PLACEMENT(placement_offset,12) + 25600;
                    FT_TRANSFORM(FT_HELPER_BASE,helper_offset)->position_y = FT_PLACEMENT(placement_offset,16) + 80;
                    FT_TRANSFORM(FT_HELPER_BASE,helper_offset)->position_z = FT_PLACEMENT(placement_offset,20) + 25600;
                    FT_TRANSFORM(FT_HELPER_BASE,helper_offset)->angle_x = 0;
                    FT_TRANSFORM(FT_HELPER_BASE,helper_offset)->angle_y = 0;
                    FT_TRANSFORM(FT_HELPER_BASE,helper_offset)->angle_z = 0;
                    ft_scene_insert_world_spatial_object((void *)(FT_HELPER_BASE+helper_offset));
                    helper_offset += 32;
                }
                ++kind_index;
other_kind:
                if (FT_PLACEMENT(placement_offset,8) == 304 && 1 == FT_CATEGORY_ENABLED) {
                    FT_LONG_AT(FT_KIND_BASE,kind_index*12) = object_index;
                    FT_LONG_AT(FT_KIND_BASE,kind_index*12+4) = FT_PLACEMENT(placement_offset,8)-350;
                    kind_index += 1;
                }
                lookup_offset += 4;
                placement_offset += 20;
                object_index += 1;
            } while (object_index < FT_PLACEMENT_COUNT);
        }
    }
    if (FT_SECONDARY_COUNT > 0) {
        FT_SECONDARY_BASE = ft_platform_allocate_from_memory_arena(g_FtMainMemoryArenaByOffset55307C,FT_SECONDARY_COUNT*16);
        g_FtArenaAllocatedByteCountByOffset494960 += FT_SECONDARY_COUNT*16;
        if (FT_SECONDARY_BASE == 0) ft_app_fatal_out_of_memory();
        object_index = 0;
        zero = 0;
        phase = 0;
        if (FT_PLACEMENT_COUNT > phase) {
            category_offset = 0;
            placement_offset = 0;
            do {
                placement_type = FT_PLACEMENT(placement_offset,8);
                if (placement_type >= 300 && placement_type < 350) {
                    if (placement_type != 302 || g_app_selected_track_index != 1 || FT_CATEGORY_ENABLED != 0) {
                        FT_LONG_AT(FT_SECONDARY_BASE,category_offset) = object_index;
                        FT_LONG_AT(FT_SECONDARY_BASE,category_offset+4) = FT_PLACEMENT(placement_offset,8);
                        if (FT_PLACEMENT(placement_offset,8) != 305) {
                            FT_LONG_AT(FT_SECONDARY_BASE,category_offset+8) = zero;
                        } else {
                            FT_LONG_AT(FT_SECONDARY_BASE,category_offset+8) = phase;
                            phase += 8;
                            if (phase > 32) phase = 0;
                        }
                        FT_LONG_AT(FT_SECONDARY_BASE,category_offset+12) = zero;
                        category_offset += 16;
                    }
                }
                placement_offset += 20;
                ++object_index;
            } while (FT_PLACEMENT_COUNT > object_index);
        }
    }
    g_car_world_object_base = ft_platform_allocate_from_memory_arena(g_FtMainMemoryArenaByOffset55307C,g_sim_active_car_count*32);
    g_FtArenaAllocatedByteCountByOffset494960 += g_sim_active_car_count*32;
    if (g_car_world_object_base == 0) ft_app_fatal_out_of_memory();
    FT_NAME_TRANSFORMS = ft_platform_allocate_from_memory_arena(g_FtMainMemoryArenaByOffset55307C,(g_sim_active_car_count+2)*32);
    /* Original accounting omits the two extra arrow records. */
    g_FtArenaAllocatedByteCountByOffset494960 = g_FtArenaAllocatedByteCountByOffset494960 + (g_sim_active_car_count*32);
    if (FT_NAME_TRANSFORMS == 0) ft_app_fatal_out_of_memory();
    FT_WHEEL_TRANSFORMS = ft_platform_allocate_from_memory_arena(g_FtMainMemoryArenaByOffset55307C,g_sim_active_car_count*128);
    g_FtArenaAllocatedByteCountByOffset494960 += g_sim_active_car_count*128;
    if (FT_WHEEL_TRANSFORMS == 0) ft_app_fatal_out_of_memory();
    FT_SPECIAL_TRANSFORMS = ft_platform_allocate_from_memory_arena(g_FtMainMemoryArenaByOffset55307C,g_sim_active_car_count*32);
    g_FtArenaAllocatedByteCountByOffset494960 += g_sim_active_car_count*32;
    if (FT_SPECIAL_TRANSFORMS == 0) ft_app_fatal_out_of_memory();
    g_FtCarObjectTransformRecordBaseByOffset552F20 = ft_platform_allocate_from_memory_arena(g_FtMainMemoryArenaByOffset55307C,g_sim_active_car_count*32);
    g_FtArenaAllocatedByteCountByOffset494960 = g_FtArenaAllocatedByteCountByOffset494960 + (g_sim_active_car_count*32);
    if (g_FtCarObjectTransformRecordBaseByOffset552F20 == 0) ft_app_fatal_out_of_memory();
    object_index = 0;
    if (g_sim_active_car_count > 0) {
        descriptor = g_FtObservedAbsoluteData_005C2710;
        wheel_offset = 0;
        auxiliary_offset = 0;
        car_offset = 0;
        participant_offset = 0;
        bounds_cursor = g_FtObservedAbsoluteData_0058C4E0;
        special_bounds_cursor = g_FtObservedAbsoluteData_00527F80;
        transform_offset = 0;
        wheel_bounds_cursor = g_FtObservedAbsoluteData_005537D0;
        do {
            FT_TRANSFORM(g_car_world_object_base,transform_offset)->position_x = (long)FT_DOUBLE_AT(g_car_state_base,car_offset+0x0);
            FT_TRANSFORM(g_car_world_object_base,transform_offset)->position_y = (long)FT_DOUBLE_AT(g_car_state_base,car_offset+0x8);
            FT_TRANSFORM(g_car_world_object_base,transform_offset)->position_z = (long)FT_DOUBLE_AT(g_car_state_base,car_offset+0x10);
            FT_TRANSFORM(g_car_world_object_base,transform_offset)->angle_x = (long)(FT_DOUBLE_AT(g_car_state_base,car_offset+0x108)*FT_ANGLE_SCALE);
            FT_TRANSFORM(g_car_world_object_base,transform_offset)->angle_y = (long)(FT_DOUBLE_AT(g_car_state_base,car_offset+0xf8)*FT_ANGLE_SCALE);
            FT_TRANSFORM(g_car_world_object_base,transform_offset)->angle_z = (long)(FT_DOUBLE_AT(g_car_state_base,car_offset+0x110)*FT_ANGLE_SCALE);
            if (ft_scene_allocate_world_spatial_object(g_car_world_object_base+transform_offset,((FtAddress32 *)&g_car_mesh_asset_table_anchor)[FT_LONG_AT(g_race_participant_base,participant_offset)],1,(short)(object_index+100),0,-1,0) != 0) {
                ft_diag_debug_log("Error while creating car\n");
                exit(1);
            }
            if (g_keyboard_cheat_toggle_flags[4] == 0) ft_scene_insert_world_spatial_object((void *)(g_car_world_object_base+transform_offset));
            remaining = 4;
            do {
                FT_TRANSFORM(FT_WHEEL_TRANSFORMS,wheel_offset)->position_x = (long)FT_DOUBLE_AT(g_car_state_base,car_offset+0x0);
                FT_TRANSFORM(FT_WHEEL_TRANSFORMS,wheel_offset)->position_y = (long)FT_DOUBLE_AT(g_car_state_base,car_offset+0x8);
                FT_TRANSFORM(FT_WHEEL_TRANSFORMS,wheel_offset)->position_z = (long)FT_DOUBLE_AT(g_car_state_base,car_offset+0x10);
                FT_TRANSFORM(FT_WHEEL_TRANSFORMS,wheel_offset)->angle_x = (long)(FT_DOUBLE_AT(g_car_state_base,car_offset+0x108)*FT_ANGLE_SCALE);
                FT_TRANSFORM(FT_WHEEL_TRANSFORMS,wheel_offset)->angle_y = (long)(FT_DOUBLE_AT(g_car_state_base,car_offset+0xf8)*FT_ANGLE_SCALE);
                FT_TRANSFORM(FT_WHEEL_TRANSFORMS,wheel_offset)->angle_z = (long)(FT_DOUBLE_AT(g_car_state_base,car_offset+0x110)*FT_ANGLE_SCALE);
                if (ft_scene_allocate_world_spatial_object(FT_WHEEL_TRANSFORMS+wheel_offset,(FtAddress32)(uintptr_t)wheel_bounds_cursor,1,210,0,-1,0) != 0) {
                    ft_diag_debug_log("Error while creating wheel\n");
                    exit(1);
                }
                ft_scene_insert_world_spatial_object((void *)(FT_WHEEL_TRANSFORMS+wheel_offset));
                wheel_offset += 32;
                wheel_bounds_cursor += 2080;
                remaining -= 1;
            } while (remaining != 0);
            if (FT_LONG_AT(g_race_participant_base,participant_offset) == 7 && g_keyboard_cheat_toggle_flags[4] == 0) {
                FT_TRANSFORM(FT_SPECIAL_TRANSFORMS,transform_offset)->position_x = (long)FT_DOUBLE_AT(g_car_state_base,car_offset+0x0);
                FT_TRANSFORM(FT_SPECIAL_TRANSFORMS,transform_offset)->position_y = (long)FT_DOUBLE_AT(g_car_state_base,car_offset+0x8);
                FT_TRANSFORM(FT_SPECIAL_TRANSFORMS,transform_offset)->position_z = (long)FT_DOUBLE_AT(g_car_state_base,car_offset+0x10);
                FT_TRANSFORM(FT_SPECIAL_TRANSFORMS,transform_offset)->angle_x = (long)(FT_DOUBLE_AT(g_car_state_base,car_offset+0x108)*FT_ANGLE_SCALE);
                FT_TRANSFORM(FT_SPECIAL_TRANSFORMS,transform_offset)->angle_y = (long)(FT_DOUBLE_AT(g_car_state_base,car_offset+0xf8)*FT_ANGLE_SCALE);
                FT_TRANSFORM(FT_SPECIAL_TRANSFORMS,transform_offset)->angle_z = (long)(FT_DOUBLE_AT(g_car_state_base,car_offset+0x110)*FT_ANGLE_SCALE);
                if (ft_scene_allocate_world_spatial_object(FT_SPECIAL_TRANSFORMS+transform_offset,(FtAddress32)(uintptr_t)special_bounds_cursor,2,200,0,-1,0) != 0) {
                    ft_diag_debug_log("Error while creating car\n");
                    exit(1);
                }
                ft_scene_insert_world_spatial_object((void *)(FT_SPECIAL_TRANSFORMS+transform_offset));
            }
            FT_TRANSFORM(g_FtCarObjectTransformRecordBaseByOffset552F20,transform_offset)->position_x = (long)FT_DOUBLE_AT(g_car_state_base,car_offset+0x0);
            FT_TRANSFORM(g_FtCarObjectTransformRecordBaseByOffset552F20,transform_offset)->position_y = (long)FT_DOUBLE_AT(g_car_state_base,car_offset+0x8);
            FT_TRANSFORM(g_FtCarObjectTransformRecordBaseByOffset552F20,transform_offset)->position_z = (long)FT_DOUBLE_AT(g_car_state_base,car_offset+0x10);
            FT_TRANSFORM(g_FtCarObjectTransformRecordBaseByOffset552F20,transform_offset)->angle_x = (long)(FT_DOUBLE_AT(g_car_state_base,0x108 + car_offset)*FT_ANGLE_SCALE);
            FT_TRANSFORM(g_FtCarObjectTransformRecordBaseByOffset552F20,transform_offset)->angle_y = (long)(FT_DOUBLE_AT(g_car_state_base,car_offset+0xf8)*FT_ANGLE_SCALE);
            FT_TRANSFORM(g_FtCarObjectTransformRecordBaseByOffset552F20,transform_offset)->angle_z = (long)(FT_DOUBLE_AT(g_car_state_base,car_offset+0x110)*FT_ANGLE_SCALE);
            if (ft_scene_allocate_world_spatial_object(g_FtCarObjectTransformRecordBaseByOffset552F20+transform_offset,(FtAddress32)(uintptr_t)bounds_cursor,0,200,0,-1,0) != 0) {
                ft_diag_debug_log("Error while creating shadow\n");
                exit(1);
            }
            if (g_keyboard_cheat_toggle_flags[4] == 0) ft_scene_insert_world_spatial_object((void *)(g_FtCarObjectTransformRecordBaseByOffset552F20+transform_offset));
            if (FT_LONG_AT(g_race_participant_base,4 + participant_offset) == 2 && 0 != transform_offset) {
                FT_TRANSFORM(FT_NAME_TRANSFORMS,transform_offset)->position_x = (long)FT_DOUBLE_AT(g_car_state_base,car_offset+0x0);
                FT_TRANSFORM(FT_NAME_TRANSFORMS,transform_offset)->position_y = (long)FT_DOUBLE_AT(g_car_state_base,car_offset+0x8);
                FT_TRANSFORM(FT_NAME_TRANSFORMS,transform_offset)->position_z = (long)FT_DOUBLE_AT(g_car_state_base,car_offset+0x10);
                FT_TRANSFORM(FT_NAME_TRANSFORMS,transform_offset)->angle_x = 0;
                FT_TRANSFORM(FT_NAME_TRANSFORMS,transform_offset)->angle_y = 0;
                FT_TRANSFORM(FT_NAME_TRANSFORMS,transform_offset)->angle_z = 0;
                FT_LONG_AT(descriptor,0x0) = 1;
                FT_LONG_AT(descriptor,0x4) = 1;
                FT_LONG_AT(descriptor,0x8) = 0;
                FT_LONG_AT(descriptor,0xc) = -100;
                FT_LONG_AT(descriptor,0x10) = 0;
                FT_LONG_AT(descriptor,0x14) = 8;
                FT_LONG_AT(descriptor,0x18) = 0;
                FT_LONG_AT(descriptor,0x1c) = auxiliary_offset;
                FT_LONG_AT(descriptor,0x20) = 0;
                FT_LONG_AT(descriptor,0x24) = auxiliary_offset+5888;
                FT_LONG_AT(descriptor,0x28) = 2304;
                FT_LONG_AT(descriptor,0x2c) = 0;
                FT_LONG_AT(descriptor,0x30) = 98304;
                FT_LONG_AT(descriptor,0x34) = 91750;
                if (ft_scene_allocate_world_spatial_object(FT_NAME_TRANSFORMS+transform_offset,(FtAddress32)(uintptr_t)descriptor,8,200,0,100,0) != 0) {
                    ft_diag_debug_log("Error while creating car name obj\n");
                    exit(1);
                }
                ft_scene_insert_world_spatial_object((void *)(FT_NAME_TRANSFORMS+transform_offset));
            }
            descriptor += 60;
            auxiliary_offset += 6144;
            bounds_cursor += 120;
            special_bounds_cursor += 200;
            participant_offset += 76;
            car_offset += 18508;
            transform_offset += 32;
            ++object_index;
        } while (object_index < g_sim_active_car_count);
    }
    one = 1;
    zero = 0;
    ((long *)(g_track_region_name + 0x40))[0] = one;
    ((long *)(g_track_region_name + 0x40))[1] = one;
    ((long *)(g_track_region_name + 0x40))[2] = zero;
    ((long *)(g_track_region_name + 0x40))[4] = zero;
    ((long *)(g_track_region_name + 0x40))[3] = -100;
    ((long *)(g_track_region_name + 0x40))[5] = 8;
    ((long *)(g_track_region_name + 0x40))[7] = 7936;
    ((long *)(g_track_region_name + 0x40))[8] = 29952;
    ((long *)(g_track_region_name + 0x40))[9] = 18944;
    ((long *)(g_track_region_name + 0x40))[10] = 39168;
    /* Written after 0x28: this order gives the original store schedule. */
    ((long *)(g_track_region_name + 0x40))[6] = zero;
    ((long *)(g_track_region_name + 0x40))[11] = zero;
    ((long *)(g_track_region_name + 0x40))[12] = 49152;
    ((long *)(g_track_region_name + 0x40))[13] = 45875;
    FT_TRANSFORM(FT_NAME_TRANSFORMS,g_sim_active_car_count*32)->position_x = (long)FT_DOUBLE_AT(g_car_state_base,0+0x0);
    FT_TRANSFORM(FT_NAME_TRANSFORMS,g_sim_active_car_count*32)->position_y = (long)FT_DOUBLE_AT(g_car_state_base,0+0x8);
    FT_TRANSFORM(FT_NAME_TRANSFORMS,g_sim_active_car_count*32)->position_z = (long)FT_DOUBLE_AT(g_car_state_base,0+0x10);
    FT_TRANSFORM(FT_NAME_TRANSFORMS,g_sim_active_car_count*32)->angle_x = 0;
    FT_TRANSFORM(FT_NAME_TRANSFORMS,g_sim_active_car_count*32)->angle_y = 0;
    FT_TRANSFORM(FT_NAME_TRANSFORMS,g_sim_active_car_count*32)->angle_z = 0;
    if (ft_scene_allocate_world_spatial_object(FT_NAME_TRANSFORMS+g_sim_active_car_count*32,(FtAddress32)(uintptr_t)((long *)(g_track_region_name + 0x40)),2,200,0,100,0) != 0) {
        ft_diag_debug_log("Error while creating car arrow obj\n");
        exit(1);
    }
    if (g_FtRaceModeByOffset55306C == 1) {
        FT_TRANSFORM(FT_NAME_TRANSFORMS,(g_sim_active_car_count+1)*32)->position_x = (long)FT_DOUBLE_AT(g_car_state_base,18508+0x0);
        FT_TRANSFORM(FT_NAME_TRANSFORMS,(g_sim_active_car_count+1)*32)->position_y = (long)FT_DOUBLE_AT(g_car_state_base,18508+0x8);
        FT_TRANSFORM(FT_NAME_TRANSFORMS,(g_sim_active_car_count+1)*32)->position_z = (long)FT_DOUBLE_AT(g_car_state_base,18508+0x10);
        FT_TRANSFORM(FT_NAME_TRANSFORMS,(g_sim_active_car_count+1)*32)->angle_x = 0;
        FT_TRANSFORM(FT_NAME_TRANSFORMS,(g_sim_active_car_count+1)*32)->angle_y = 0;
        FT_TRANSFORM(FT_NAME_TRANSFORMS,(g_sim_active_car_count+1)*32)->angle_z = 0;
        if (ft_scene_allocate_world_spatial_object((FtAddress32)(uintptr_t)FT_TRANSFORM(FT_NAME_TRANSFORMS,(g_sim_active_car_count+1)*32),(FtAddress32)(uintptr_t)((long *)(g_track_region_name + 0x40)),2,200,0,100,0) != 0) {
            ft_diag_debug_log("Error while creating car arrow obj\n");
            exit(1);
        }
    }
    if (g_FtRaceModeByOffset552F10 != 2) {
        ft_render_configure_software_render_target(FT_LONG_AT(g_FtObservedAbsoluteData_005530F0,32),256,256,10,8);
        g_FtActiveColorLookupTableByOffset5C80A8 = g_FtColorLookupTableByOffset525E64;
        FT_LONG_AT(&(*(unsigned long *)((unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0 + 0x4)),g_app_system_font_handles[6]*1600) = 1;
        object_index = 0;
        participant_offset = 0;
        if (g_sim_active_car_count > object_index) {
            text_y = 12;
            do {
                ft_render_lft_text((const char *)(void *)(FT_BYTES(g_race_participant_base)+participant_offset+60),g_app_system_font_handles[6],text_y,0);
                participant_offset += 76;
                object_index++;
                text_y += 24;
            } while (g_sim_active_car_count > object_index);
        }
        FT_LONG_AT(&(*(unsigned long *)((unsigned char *)g_FtLftFontSlotLoadedByOffset5C80B0 + 0x4)),g_app_system_font_handles[6]*1600) = 0;
        g_FtActiveColorLookupTableByOffset5C80A8 = g_FtRendererStateByOffset568C34;
        ft_render_configure_software_render_target(g_frame_buffer,g_frame_width,g_frame_width,g_frame_height,8);
    }
    g_FtObservedAbsoluteData_00563DA0 = 0;
    if (g_app_selected_track_index == 2) FT_LONG_AT(g_world_renderer_state,0xa4) = 25;
    else FT_LONG_AT(g_world_renderer_state,0xa4) = 0;
}
#undef FT_BYTES
#undef FT_LONG_AT
#undef FT_DOUBLE_AT
#undef FT_FLOAT_AT
#undef FT_ADDRESS
#undef FT_TRANSFORM
#undef FT_PLACEMENT_COUNT
#undef FT_PLACEMENT
#undef FT_PALETTE_MODE
#undef FT_CATEGORY_BASE
#undef FT_CATEGORY_COUNT
#undef FT_SECONDARY_COUNT
#undef FT_HELPER_COUNT
#undef FT_SOUND_BASE
#undef FT_KIND_BASE
#undef FT_HELPER_BASE
#undef FT_SECONDARY_BASE
#undef FT_COMPONENT_TRANSFORMS
#undef FT_NAME_TRANSFORMS
#undef FT_WHEEL_TRANSFORMS
#undef FT_SPECIAL_TRANSFORMS
#undef FT_CATEGORY_ENABLED
#undef FT_ANGLE_SCALE
