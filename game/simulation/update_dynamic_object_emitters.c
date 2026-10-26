/* ft_sim_update_dynamic_object_emitters (0x0042ACB0). Original file: pool
 * 0x00479F68-0x00479FD7; ft_sim_update_track_effect_emitters repeats 1.0 (0x00479FA0
 * here, 0x00479FD8 there).
 */
#include "game/simulation/update_dynamic_object_emitters.h"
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

/* Origine : 0x0042ACB0 UpdateDynamicObjectEmitters. */
/*
 * Updates timed dynamic object emitters and spawns dynamic world objects.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_sim_update_dynamic_object_emitters(void)
{
    /* Named-array stores preserve the original command scheduling;
     * the captured pointer is passed to the insertion calls. */
    /* Group the product to keep both original coefficient reads (no factoring). */
    int32_t position_z;
    int32_t initial_count;
    int32_t object_index;
    FtEmitterTransform *animated_object;
    int32_t emitter_type;
    int32_t position_y;
    /* Assigned by the observed post-random type tests before emission. */
    int32_t variant;
    int32_t entry_index;
    int32_t position_x;
    int32_t table_offset;
    initial_count = g_sim_world_object_kind_count;

    entry_index = 0;

    if (initial_count <= 0) {
        return;
    }

    table_offset = 0;
    do {
        /* Reload table owners around calls, as in the original. */
        object_index = FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->object_index;
        emitter_type = FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->type;

        if (emitter_type == 0 || emitter_type == 1) {
            if (g_race_has_smoke == 1) {
                if (emitter_type == 0x165) {
                    if (g_race_has_obstacles == 0) {
                        goto next_record;
                    }
                }
                FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter++;
                if ((double)FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter >
                        (double)ft_math_draw_random_unit() *
                        3.0 + 2.0) {
                    /* Keep the byte offset across random calls. The unsigned
                     * address additions retain the original SIB base/index order. */
                    object_index <<= 5;
                    animated_object = (FtEmitterTransform *)(void *)(
                        FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_BASE + (uint32_t)object_index);
                    /* Independent captures keep the measured MSVC 4.2 allocation. */
                    position_x = animated_object->x;
                    position_y = animated_object->y;
                    position_z = animated_object->z;
                    emitter_type = FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->type;
                    if (emitter_type == 0) {
                        variant = 0;
                    }
                    if (emitter_type == -46) {
                        variant = 0;
                        position_x = (int32_t)((double)ft_math_draw_random_unit() *
                            100.0 + (double)position_x +
                            250.0);
                        position_y = (int32_t)((double)ft_math_draw_random_unit() *
                            100.0 + (double)((FtEmitterTransform *)(void *)(
                                FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_BASE + (uint32_t)object_index))->y -
                            150.0);
                        position_z = (int32_t)((double)ft_math_draw_random_unit() *
                            100.0 + (double)((FtEmitterTransform *)(void *)(
                                FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_BASE + (uint32_t)object_index))->z +
                            250.0);
                    }
                    if (FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->type == 1) {
                        variant = 1;
                    }
                    /* Recomp (étape 3) : multiplications, les positions pouvant être négatives. */
                    g_sim_dynamic_effect_request.sprite.position_x = position_x * 1024;
                    g_sim_dynamic_effect_request.sprite.position_y = position_y * 1024;
                    g_sim_dynamic_effect_request.sprite.type = 1;
                    g_sim_dynamic_effect_request.sprite.position_z = position_z << 10;
                    g_sim_dynamic_effect_request.sprite.velocity_x = (int32_t)((double)(ft_math_draw_random_unit() -
                        0.5) *
                        1024.0);
                    g_sim_dynamic_effect_request.sprite.velocity_y = (int32_t)((double)((ft_math_draw_random_unit() *
                        2.0) + 2.0) *
                        1024.0);
                    g_sim_dynamic_effect_request.sprite.velocity_z = (int32_t)((double)(ft_math_draw_random_unit() -
                        0.5) *
                        1024.0);
                    g_sim_dynamic_effect_request.sprite.vertical_acceleration = 0;
                    g_sim_dynamic_effect_request.sprite.animation_position = 0;
                    g_sim_dynamic_effect_request.sprite.horizontal_damping = 0x400;
                    g_sim_dynamic_effect_request.sprite.animation_step = 0xa3;
                    g_sim_dynamic_effect_request.sprite.resource_index = variant + 4;
                    g_sim_dynamic_effect_request.sprite.size = (int32_t)((double)((ft_math_draw_random_unit() *
                        100.0) + 100.0) *
                        1024.0);
                    g_sim_dynamic_effect_request.sprite.size_step = (int32_t)((double)((ft_math_draw_random_unit() *
                        2.0) + 2.0) *
                        1024.0);
                    g_sim_dynamic_effect_request.sprite.vertex_x = 0;
                    g_sim_dynamic_effect_request.sprite.vertex_y = 0;
                    g_sim_dynamic_effect_request.sprite.vertex_z = 0;
                    g_sim_dynamic_effect_request.sprite.angle_x = 0;
                    g_sim_dynamic_effect_request.sprite.angle_y = 0;
                    g_sim_dynamic_effect_request.sprite.angle_z = 0;
                    g_sim_dynamic_effect_request.sprite.animation_frames = (const FtTransparentSpriteAnimationFrame *)(const void *)&g_sim_car_surface_effect_frames;
                    g_sim_dynamic_effect_request.sprite.lifetime = 50;
                    g_sim_dynamic_effect_request.sprite.age = 0;
                    ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
                    FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter = 0;
                    goto next_record;
                }
                goto next_record;
            }
        }
        if (emitter_type == 6 || emitter_type == -46) {
            if (g_race_has_smoke == 1 && g_race_has_obstacles == 1) {
                FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter++;
                if ((double)FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter >
                        (double)ft_math_draw_random_unit() *
                        3.0 + 2.0) {
                    /* Keep the ordinary index here: MSVC then consumes EBX
                     * for the transform address, preserving the original body. */
                    animated_object = FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_RECORD;
                    /* Convert the captured coordinates before command stores. */
                    position_x = animated_object->x << 10;
                    position_y = animated_object->y << 10;
                    position_z = animated_object->z << 10;
                    g_sim_dynamic_effect_request.sprite.type = 1;
                    g_sim_dynamic_effect_request.sprite.position_x = position_x;
                    g_sim_dynamic_effect_request.sprite.position_y = position_y;
                    g_sim_dynamic_effect_request.sprite.position_z = position_z;
                    g_sim_dynamic_effect_request.sprite.velocity_x = (int32_t)((double)(ft_math_draw_random_unit() -
                        0.5) *
                        1024.0);
                    g_sim_dynamic_effect_request.sprite.velocity_y = (int32_t)((double)(ft_math_draw_random_unit() *
                        2.0 +
                        1.0) *
                        1024.0);
                    g_sim_dynamic_effect_request.sprite.velocity_z = (int32_t)((double)(ft_math_draw_random_unit() -
                        0.5) *
                        1024.0);
                    g_sim_dynamic_effect_request.sprite.vertical_acceleration = 0;
                    g_sim_dynamic_effect_request.sprite.horizontal_damping = 0x400;
                    g_sim_dynamic_effect_request.sprite.resource_index = 4;
                    g_sim_dynamic_effect_request.sprite.animation_step = 0xa3;
                    g_sim_dynamic_effect_request.sprite.animation_position = 0;
                    g_sim_dynamic_effect_request.sprite.size = (int32_t)((double)((ft_math_draw_random_unit() *
                        100.0) + 100.0) *
                        1024.0);
                    g_sim_dynamic_effect_request.sprite.size_step = (int32_t)((double)((ft_math_draw_random_unit() *
                        2.0) + 2.0) *
                        1024.0);
                    g_sim_dynamic_effect_request.sprite.vertex_x = 0;
                    g_sim_dynamic_effect_request.sprite.vertex_y = 0;
                    g_sim_dynamic_effect_request.sprite.vertex_z = 0;
                    g_sim_dynamic_effect_request.sprite.angle_x = 0;
                    g_sim_dynamic_effect_request.sprite.angle_y = 0;
                    g_sim_dynamic_effect_request.sprite.angle_z = 0;
                    g_sim_dynamic_effect_request.sprite.animation_frames = (const FtTransparentSpriteAnimationFrame *)(const void *)g_app_active_car_particle_resource_grid;
                    g_sim_dynamic_effect_request.sprite.lifetime = 50;
                    g_sim_dynamic_effect_request.sprite.age = 0;
                    ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
                    FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter = 0;
                    goto next_record;
                }
                goto next_record;
            }
        }
        if (emitter_type != 2) {
            if (emitter_type == 3) {
                if (g_race_game_mode == 2) {
                    if (((int32_t *)(uintptr_t)g_sim_level_pos_entries)[object_index] != -1) {
                        goto type_8_or_9;
                    }
                }
                FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter++;
                if ((double)FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter >
                        (double)ft_math_draw_random_unit() *
                        4.0 + 3.0) {
                    animated_object = FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_RECORD;
                    /* Convert the captured coordinates before command stores. */
                    position_x = animated_object->x << 10;
                    position_y = animated_object->y << 10;
                    position_z = animated_object->z << 10;
                    g_sim_dynamic_effect_request.sprite.type = 1;
                    g_sim_dynamic_effect_request.sprite.position_x = position_x;
                    g_sim_dynamic_effect_request.sprite.position_y = position_y;
                    g_sim_dynamic_effect_request.sprite.position_z = position_z;
                    g_sim_dynamic_effect_request.sprite.velocity_x = (int32_t)((double)(ft_math_draw_random_unit() *
                        2.0) *
                        1024.0);
                    g_sim_dynamic_effect_request.sprite.velocity_y = (int32_t)((double)(ft_math_draw_random_unit() +
                        3.0) *
                        1024.0);
                    g_sim_dynamic_effect_request.sprite.velocity_z = (int32_t)((double)(ft_math_draw_random_unit() *
                        2.0 -
                        9.0) *
                        1024.0);
                    g_sim_dynamic_effect_request.sprite.horizontal_damping = 0x3f5;
                    g_sim_dynamic_effect_request.sprite.vertical_acceleration = -102;
                    g_sim_dynamic_effect_request.sprite.resource_index = 4;
                    g_sim_dynamic_effect_request.sprite.animation_position = 0xc00;
                    g_sim_dynamic_effect_request.sprite.animation_step = 0x33;
                    g_sim_dynamic_effect_request.sprite.size = (int32_t)((double)((ft_math_draw_random_unit() *
                        100.0) + 100.0) *
                        1024.0);
                    g_sim_dynamic_effect_request.sprite.size_step = (int32_t)((double)((ft_math_draw_random_unit() *
                        2.0) + 2.0) *
                        1024.0);
                    g_sim_dynamic_effect_request.sprite.vertex_x = 0;
                    g_sim_dynamic_effect_request.sprite.vertex_y = 0;
                    g_sim_dynamic_effect_request.sprite.vertex_z = 0;
                    g_sim_dynamic_effect_request.sprite.angle_x = 0;
                    g_sim_dynamic_effect_request.sprite.angle_y = 0;
                    g_sim_dynamic_effect_request.sprite.angle_z = 0;
                    g_sim_dynamic_effect_request.sprite.animation_frames = (const FtTransparentSpriteAnimationFrame *)(const void *)g_app_active_car_particle_resource_grid;
                    g_sim_dynamic_effect_request.sprite.lifetime = 100;
                    g_sim_dynamic_effect_request.sprite.age = 0;
                    ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
                    FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter = 0;
                    goto next_record;
                }
            } else {
type_8_or_9:
                if (emitter_type == 8) {
                    FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter++;
                    if ((double)FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter >
                            (double)(ft_math_draw_random_unit() *
                            10.0) + 10.0) {
                        animated_object = FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_RECORD;
                        position_x = animated_object->x;
                        position_y = animated_object->y;
                        position_z = animated_object->z;
                        g_sim_dynamic_effect_request.sprite.type = 1;
                        g_sim_dynamic_effect_request.sprite.position_x = (int32_t)(((double)ft_math_draw_random_unit() *
                            40.0 + (double)position_x) *
                            1024.0);
                        g_sim_dynamic_effect_request.sprite.position_y = (int32_t)(((double)ft_math_draw_random_unit() *
                            10.0 + (double)position_y) *
                            1024.0);
                        g_sim_dynamic_effect_request.sprite.position_z = (int32_t)(((double)ft_math_draw_random_unit() *
                            40.0 + (double)position_z) *
                            1024.0);
                        g_sim_dynamic_effect_request.sprite.velocity_x = 0;
                        g_sim_dynamic_effect_request.sprite.velocity_y = (int32_t)((double)(ft_math_draw_random_unit() +
                            2.0) *
                            1024.0);
                        g_sim_dynamic_effect_request.sprite.velocity_z = 0;
                        g_sim_dynamic_effect_request.sprite.vertical_acceleration = 0;
                        g_sim_dynamic_effect_request.sprite.animation_position = 0;
                        g_sim_dynamic_effect_request.sprite.horizontal_damping = 0x400;
                        g_sim_dynamic_effect_request.sprite.resource_index = 4;
                        g_sim_dynamic_effect_request.sprite.animation_step = 0x35;
                        g_sim_dynamic_effect_request.sprite.size = (int32_t)((double)((ft_math_draw_random_unit() *
                            150.0) + 150.0) *
                            1024.0);
                        g_sim_dynamic_effect_request.sprite.size_step = (int32_t)((double)(ft_math_draw_random_unit() +
                            2.0) *
                            1024.0);
                        g_sim_dynamic_effect_request.sprite.animation_frames = (const FtTransparentSpriteAnimationFrame *)(const void *)g_app_active_car_particle_resource_grid;
                        g_sim_dynamic_effect_request.sprite.vertex_x = 0;
                        g_sim_dynamic_effect_request.sprite.vertex_y = 0;
                        g_sim_dynamic_effect_request.sprite.vertex_z = 0;
                        g_sim_dynamic_effect_request.sprite.angle_x = 0;
                        g_sim_dynamic_effect_request.sprite.angle_y = 0;
                        g_sim_dynamic_effect_request.sprite.angle_z = 0;
                        g_sim_dynamic_effect_request.sprite.age = 0;
                        g_sim_dynamic_effect_request.sprite.lifetime = 150;
                        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
                        FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter = 0;
                    }
                } else if (emitter_type == 9) {
                    FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter++;
                    if ((double)FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter >
                            (double)(ft_math_draw_random_unit() *
                            15.0) + 15.0) {
                        animated_object = FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_TRANSFORM_RECORD;
                        position_x = animated_object->x;
                        position_y = animated_object->y;
                        position_z = animated_object->z;
                        g_sim_dynamic_effect_request.sprite.type = 1;
                        g_sim_dynamic_effect_request.sprite.position_x = (int32_t)(((double)ft_math_draw_random_unit() *
                            150.0 + (double)position_x -
                            75.0) *
                            1024.0);
                        g_sim_dynamic_effect_request.sprite.position_y = (int32_t)(((double)ft_math_draw_random_unit() *
                            10.0 + (double)position_y) *
                            1024.0);
                        g_sim_dynamic_effect_request.sprite.position_z = (int32_t)((((double)ft_math_draw_random_unit() *
                            150.0 + (double)position_z) -
                            75.0) * 1024.0);
                        g_sim_dynamic_effect_request.sprite.velocity_x = 0;
                        g_sim_dynamic_effect_request.sprite.velocity_y = (int32_t)((double)(ft_math_draw_random_unit() +
                            1.0) *
                            1024.0);
                        g_sim_dynamic_effect_request.sprite.velocity_z = 0;
                        g_sim_dynamic_effect_request.sprite.vertical_acceleration = 0;
                        g_sim_dynamic_effect_request.sprite.animation_position = 0;
                        g_sim_dynamic_effect_request.sprite.horizontal_damping = 0x400;
                        g_sim_dynamic_effect_request.sprite.resource_index = 5;
                        g_sim_dynamic_effect_request.sprite.animation_step = 40;
                        g_sim_dynamic_effect_request.sprite.size = (int32_t)((double)((ft_math_draw_random_unit() *
                            150.0) + 150.0) *
                            1024.0);
                        g_sim_dynamic_effect_request.sprite.size_step = (int32_t)((double)(ft_math_draw_random_unit() +
                            2.0) *
                            1024.0);
                        g_sim_dynamic_effect_request.sprite.animation_frames = (const FtTransparentSpriteAnimationFrame *)(const void *)&g_sim_car_surface_effect_frames;
                        g_sim_dynamic_effect_request.sprite.vertex_x = 0;
                        g_sim_dynamic_effect_request.sprite.vertex_y = 0;
                        g_sim_dynamic_effect_request.sprite.vertex_z = 0;
                        g_sim_dynamic_effect_request.sprite.angle_x = 0;
                        g_sim_dynamic_effect_request.sprite.angle_y = 0;
                        g_sim_dynamic_effect_request.sprite.angle_z = 0;
                        g_sim_dynamic_effect_request.sprite.age = 0;
                        g_sim_dynamic_effect_request.sprite.lifetime = 150;
                        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
                        FT_UPDATE_DYNAMIC_OBJECT_EMITTERS_EMITTER_RECORD->counter = 0;
                    }
                }
            }
        }

next_record:
        table_offset += sizeof(FtDynamicEmitterRecord);
        entry_index++;
    } while (entry_index < g_sim_world_object_kind_count);
}
