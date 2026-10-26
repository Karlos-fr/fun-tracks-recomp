/* Initial car physics and race renderer resources (0x0041E730-0x0041F38D). Original file proven by its constant pool 0x00479950-0x00479987: its 0.0 (0x00479970) is a second copy after the one of the preceding file (0x004798A0). */
#include "game/simulation/car_physics_initialization.h"
#include "game/renderer/race_panel_sprites.h"
#include "game/data/global_data_links.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/system_graphics_loading.h"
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

/* Origine : 0x00553288 g_FtDynamicWorldReferencePosition0. */
double g_dynamic_world_reference_position0;
/* Origine : 0x005532B8 g_FtDynamicWorldReferencePosition1. */
double g_dynamic_world_reference_position1;
/* Origine : 0x005532C0 g_FtDynamicWorldReferencePosition2. */
double g_dynamic_world_reference_position2;
/* Origine : 0x005A20C8 g_FtCarPhysicsAccumulator0. */
double g_car_physics_accumulator0;
/* Origine : 0x005A20D8 g_FtCarPhysicsAccumulator1. */
double g_car_physics_accumulator1;
/* Origine : 0x005A20E8 g_FtCarPhysicsAccumulator2. */
double g_car_physics_accumulator2;

#define FT_INITIAL_HEIGHT_OFFSET 1400.0
#define FT_PROJECTION_SCALE -0.5
#define FT_ARENA_ALLOCATED_BYTES g_game_arena_allocated_byte_count
#define FT_MAIN_MEMORY_ARENA g_race_memory_arena
#define FT_ACTIVE_CAR_COUNT g_sim_active_car_count
#define FT_CAR_AUXILIARY_BASE g_sim_car_camera_base
#define FT_CAR_STATE_BASE g_car_state_base
#define FT_WORLD_REFERENCE_0 g_dynamic_world_reference_position0
#define FT_WORLD_REFERENCE_1 g_dynamic_world_reference_position1
#define FT_WORLD_REFERENCE_2 g_dynamic_world_reference_position2
#define FT_PHYSICS_ACCUMULATOR_0 g_car_physics_accumulator0
#define FT_PHYSICS_ACCUMULATOR_1 g_car_physics_accumulator1
#define FT_PHYSICS_ACCUMULATOR_2 g_car_physics_accumulator2
#define FT_DISTANCE_GATE_FLAG g_dynamic_world_object_distance_gate_flag
#define FT_AUXILIARY_AT(byte_offset) \
    (*(FtSimCarCamera *)((uint8_t *)(uintptr_t) \
        ((uint8_t *)FT_CAR_AUXILIARY_BASE) + (byte_offset)))
#define FT_CAR_AT(byte_offset) \
    (*(FtSimCar *)((uint8_t *)(uintptr_t) \
        ((uint8_t *)FT_CAR_STATE_BASE) + (byte_offset)))

/* Origine : 0x0041E730 InitializeCarPhysicsByOffset41E730. */
void ft_sim_initialize_car_cameras(void)
{
    int32_t auxiliary_offset;
    int32_t car_state_offset;
    int32_t car_index;

    /* W12 PHASE: allocate one auxiliary physics record per active car. */
    FT_CAR_AUXILIARY_BASE = ft_platform_allocate_from_memory_arena(
        FT_MAIN_MEMORY_ARENA,
        (uint32_t)FT_ACTIVE_CAR_COUNT * FT_CAR_AUXILIARY_STATE_SIZE);
    FT_ARENA_ALLOCATED_BYTES +=
        (uint32_t)FT_ACTIVE_CAR_COUNT * FT_CAR_AUXILIARY_STATE_SIZE;
    if (FT_CAR_AUXILIARY_BASE == 0u) {
        ft_app_fatal_out_of_memory();
    }

    /* W12 PHASE: initialize each record from the corresponding car state. */
    car_index = 0;
    if (FT_ACTIVE_CAR_COUNT > 0) {
        car_state_offset = 0;
        auxiliary_offset = 0;
        do {
            FT_AUXILIARY_AT(auxiliary_offset).height_above_car = 400;
            FT_AUXILIARY_AT(auxiliary_offset).distance = 400;
            FT_AUXILIARY_AT(auxiliary_offset).base_pitch_tenth_deg = 420.0;
            FT_AUXILIARY_AT(auxiliary_offset).pitch_tenth_deg = 450.0;
            FT_AUXILIARY_AT(auxiliary_offset).height =
                FT_CAR_AT(car_state_offset).position_y +
                FT_INITIAL_HEIGHT_OFFSET;
            FT_AUXILIARY_AT(auxiliary_offset).yaw_rad =
                FT_CAR_AT(car_state_offset).heading_rad;
            FT_AUXILIARY_AT(auxiliary_offset).projection_scale_x = 200;
            FT_AUXILIARY_AT(auxiliary_offset).projection_scale_y = 164;
            FT_AUXILIARY_AT(auxiliary_offset).depth_bias = 25.0;
            FT_AUXILIARY_AT(auxiliary_offset).extra_height = 0.0;
            FT_AUXILIARY_AT(auxiliary_offset).terrain_height_offset = 0.0;

            FT_AUXILIARY_AT(auxiliary_offset).chase_x =
                (double)FT_AUXILIARY_AT(auxiliary_offset)
                    .distance *
                    cos(FT_AUXILIARY_AT(auxiliary_offset).yaw_rad) *
                    FT_PROJECTION_SCALE +
                FT_CAR_AT(car_state_offset).position_x;
            FT_AUXILIARY_AT(auxiliary_offset).chase_y =
                FT_CAR_AT(car_state_offset).position_y;
            FT_AUXILIARY_AT(auxiliary_offset).chase_z =
                (double)FT_AUXILIARY_AT(auxiliary_offset)
                    .distance *
                    sin(FT_AUXILIARY_AT(auxiliary_offset).yaw_rad) *
                    FT_PROJECTION_SCALE +
                FT_CAR_AT(car_state_offset).position_z;
            FT_AUXILIARY_AT(auxiliary_offset).target_yaw_rad =
                FT_CAR_AT(car_state_offset).heading_rad;
            FT_AUXILIARY_AT(auxiliary_offset).target_pitch_rad =
                FT_CAR_AT(car_state_offset).pitch_rad;

            car_state_offset += FT_CAR_STATE_SIZE;
            auxiliary_offset += FT_CAR_AUXILIARY_STATE_SIZE;
            ++car_index;
        } while (FT_ACTIVE_CAR_COUNT > car_index);
    }

    /* W12 PHASE: reset the shared reference and accumulator state. */
    FT_WORLD_REFERENCE_2 = 25600.0;
    FT_WORLD_REFERENCE_1 = 0.0;
    FT_WORLD_REFERENCE_0 = 25600.0;
    FT_PHYSICS_ACCUMULATOR_0 = 0.0;
    FT_PHYSICS_ACCUMULATOR_2 = 0.0;
    FT_PHYSICS_ACCUMULATOR_1 = 0.0;
    FT_DISTANCE_GATE_FLAG = 0;
}
#undef FT_INITIAL_HEIGHT_OFFSET
#undef FT_PROJECTION_SCALE
#undef FT_ARENA_ALLOCATED_BYTES
#undef FT_MAIN_MEMORY_ARENA
#undef FT_ACTIVE_CAR_COUNT
#undef FT_CAR_AUXILIARY_BASE
#undef FT_CAR_STATE_BASE
#undef FT_WORLD_REFERENCE_0
#undef FT_WORLD_REFERENCE_1
#undef FT_WORLD_REFERENCE_2
#undef FT_PHYSICS_ACCUMULATOR_0
#undef FT_PHYSICS_ACCUMULATOR_1
#undef FT_PHYSICS_ACCUMULATOR_2
#undef FT_DISTANCE_GATE_FLAG
#undef FT_AUXILIARY_AT
#undef FT_CAR_AT

/* Origine : 0x0041E980 InitializeRaceRendererResources. */
/* Crée les images du tableau de bord, des voyants, des voitures, des pilotes et des coupes. */
void ft_sim_initialize_race_renderer_resources(void)
{
    int32_t index;
    int32_t row;
    int32_t column;

    /* Bizarrerie d'origine : les images sont choisies avant que la configuration soit recalculée. */
    ft_gfx_select_race_panel_pictures();
    ft_app_select_race_render_configuration();
    ft_gfx_build_race_panel_sprites(0);

    /* Six voyants (29 × 24), l'un sous l'autre dans les graphismes du système. */
    for (index = 0; index < 6; ++index) {
        g_race_resource_handles[69 + index] =
            ft_gfx_make_picture_sprite(g_app_system_graphics_data, 256, 227, 80 + 24 * index, 29, 24, 0, 0, 0);
    }
    /* Voitures (51 × 44) : trois rangées de quatre. */
    for (row = 0; row < 3; ++row) {
        for (column = 0; column < 4; ++column) {
            g_race_resource_handles[75 + row * 4 + column] =
                ft_gfx_make_picture_sprite(g_app_system_graphics_data, 256, 51 * column, 44 * row, 51, 44, 0, 0, 0);
        }
    }
    /* Pastilles des participants (12 × 17) : trois colonnes de quatre. */
    for (column = 0; column < 3; ++column) {
        for (row = 0; row < 4; ++row) {
            g_race_resource_handles[97 + column * 4 + row] =
                ft_gfx_make_picture_sprite(g_app_n_pan_gfx_pic_data, 227, 9 + 12 * column, 139 + 17 * row, 12, 17, 0, 0, 0);
        }
    }
    /* Visages des pilotes (24 × 23) : deux rangées de cinq. */
    for (row = 0; row < 2; ++row) {
        for (column = 0; column < 5; ++column) {
            g_race_resource_handles[87 + row * 5 + column] =
                ft_gfx_make_picture_sprite(g_app_n_pan_gfx_pic_data, 227, 83 + 24 * column, 23 * row, 24, 23, 0, 0, 0);
        }
    }
    g_race_resource_handles[131] = ft_gfx_make_picture_sprite(g_app_n_pan_gfx_pic_data, 227, 0, 139, 7, 120, 0, 0, 0);
    g_race_resource_handles[132] = ft_gfx_make_picture_sprite(g_app_h_pan2_pic_data, 256, 225, 0, 7, 300, 0, 0, 0);
    g_race_resource_handles[133] = ft_gfx_make_picture_sprite(g_app_n_pan_gfx_pic_data, 227, 9, 207, 17, 12, 0, 0, 0);
    g_race_resource_handles[109] = ft_gfx_make_picture_sprite(g_app_system_graphics_data, 256, 0, 190, 153, 50, 0, 0, 0);
    g_race_resource_handles[130] = ft_gfx_make_picture_sprite(g_app_system_graphics_data, 256, 204, 0, 28, 25, 0, 0, 0);
    /* Trois images de 89 × 84 centrées (origine 44, 42). */
    g_race_resource_handles[110] =
        ft_gfx_make_picture_sprite(g_app_system_graphics2_data, 242, 153, 0, 89, 84, 44 * 256, 42 * 256, 0);
    g_race_resource_handles[111] =
        ft_gfx_make_picture_sprite(g_app_system_graphics2_data, 242, 0, 88, 89, 84, 44 * 256, 42 * 256, 0);
    g_race_resource_handles[112] =
        ft_gfx_make_picture_sprite(g_app_system_graphics2_data, 242, 89, 88, 89, 84, 44 * 256, 42 * 256, 0);
    /* Coupes : quatre séries de trois, centrées. */
    for (index = 0; index < 3; ++index) {
        g_race_resource_handles[118 + index] =
            ft_gfx_make_picture_sprite(g_app_pokal_pic_data, 207, 61 * index, 0, 61, 103, 30 * 256, 51 * 256, 0);
    }
    for (index = 0; index < 3; ++index) {
        g_race_resource_handles[121 + index] =
            ft_gfx_make_picture_sprite(g_app_pokal_pic_data, 207, 61 * index, 103, 61, 94, 30 * 256, 47 * 256, 0);
    }
    /* Bizarrerie d'origine : la dernière image de la série précédente est créée une fois de plus, dans
     * une poignée aussitôt remplacée. */
    g_race_resource_handles[124] =
        ft_gfx_make_picture_sprite(g_app_pokal_pic_data, 207, 122, 103, 61, 94, 30 * 256, 47 * 256, 0);
    for (index = 0; index < 3; ++index) {
        g_race_resource_handles[124 + index] =
            ft_gfx_make_picture_sprite(g_app_pokal_pic_data, 207, 69 * index, 197, 69, 136, 34 * 256, 68 * 256, 0);
    }
    for (index = 0; index < 3; ++index) {
        g_race_resource_handles[127 + index] =
            ft_gfx_make_picture_sprite(g_app_pokal_pic_data, 207, 61 * index, 333, 61, 93, 30 * 256, 46 * 256, 0);
    }
}

