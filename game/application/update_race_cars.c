#define FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
/* ft_app_update_race_cars (0x00422680). Original file: pool 0x00479A50-0x00479B17;
 * ft_app_emit_car_recovery_sound_and_particles repeats 5 (0x00479AE0 here, 0x00479B58
 * there), and ft_app_handle_race_elimination, which repeats its unreferenced 0.0 and
 * 1.0 (0x00479B18, 0x00479B28), was a file of its own.
 */
#include "game/application/update_race_cars.h"
#include "game/data/global_data_links.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/update_script_player_animation.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/process_main_menu_input_and_state.h"
#include "game/application/race_session_loading.h"
#include "game/application/session_asset_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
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

#define FT_CAR_STRIDE 0x484c
#define FT_BODY_STRIDE 0x1d0
#define FT_PARTICIPANT_STRIDE 0x4c
#define FT_SOUND_ARG_LIMIT 0x10000
#define FT_CAR_BASE ((unsigned char *)(uintptr_t)g_car_state_base)
#define FT_BODY_BASE ((unsigned char *)(uintptr_t)g_car_motion_base)
#define FT_PARTICIPANT_BASE ((unsigned char *)(uintptr_t)g_race_participant_base)
#define FT_L(ptr, off) (*(int32_t *)(void *)((ptr) + (off)))
#define FT_D(ptr, off) (*(double *)(void *)((ptr) + (off)))

/* Origine : 0x00422680 UpdateRaceCars. */
/*
 * Updates all race cars while the fixed-step accumulator is above threshold.
 *
 * Parameters:
 *   delta: frame delta to accumulate.
 * Returns: nothing.
 */
void ft_app_update_race_cars(double delta)
{
    /* Local order and adjacent read-only captures retain closer MSVC scheduling. */
    unsigned char *car;
    int32_t other_body_offset;
    int car_offset;
    int32_t transient_value;
    double front_x;
    int body_offset;
    int other_index;
    double front_z;
    int table_index;
    unsigned char *body;
    unsigned char *other_car;
    double rear_x;
    int32_t participant_type;
    int32_t car_index;
    int32_t other_car_offset;
    int32_t participant_offset;
    double rear_z;
    int sound_value;
    int other_participant_offset;
    double collision_scale;
    int32_t auxiliary_offset;

    delta += g_race_car_update_accumulator;
    g_race_car_update_accumulator = delta;
    while (g_race_car_update_accumulator > 0.5) {
        car_index = 0;
        /* The offsets become live only after the positive-count guard. */
        if (g_sim_active_car_count > 0) {
            car_offset = 0;
            participant_offset = 0;
            body_offset = 0;
            do {
                car = FT_CAR_BASE + car_offset;
                FT_D(car, 0x5cc) = FT_D(car, 0x118) *
                    0.004545454545454545 + 1.0;

                car = FT_CAR_BASE + car_offset;
                if (FT_L(car, 0x354) == 0 && FT_L(car, 0x358) == 0 &&
                        FT_L(car, 0x35c) == 0 && FT_L(car, 0x350) == 0) {
                    participant_type = FT_L(FT_PARTICIPANT_BASE, participant_offset + 4);
                    if ((participant_type == 2 && car_offset != 0) ||
                            (participant_type == 1 && g_race_network_mode == 4)) {
                        ft_sim_change_car_mesh_for_state(car_index, FT_L(car, 0x4844));
                    } else {
                        ft_sim_update_car_race_state(car_index);
                    }

                    car = FT_CAR_BASE + car_offset;
                    if (FT_L(car, 0x278) > 0) {
                        if (FT_L(car, 0x278) == 1) {
                            sound_value = (int32_t)(fabs(FT_D(car, 0x20) * 8192.0) + 4096.0);
                            if (sound_value > FT_SOUND_ARG_LIMIT) sound_value = FT_SOUND_ARG_LIMIT;
                            ft_sound_start_positional_sound(0, 2, 9, 0, sound_value, 0x55f0, 0, (float)(int32_t)FT_D(car, 0), (float)(int32_t)FT_D(car, 0x10));
                        }
                        car = FT_CAR_BASE + car_offset;
                        FT_L(car, 0x278)++;
                        car = FT_CAR_BASE + car_offset;
                        if (FT_L(car, 0x278) > 4) {
                            FT_L(car, 0x278) = 0;
                        }
                    }

                    car = FT_CAR_BASE + car_offset;
                    body = FT_BODY_BASE + body_offset;
                    FT_L(body, 0xb8) = FT_L(car, 0x114);
                    FT_L(body, 0xb4) = FT_L(car, 0x110);
                    body = FT_BODY_BASE + body_offset;
                    car = FT_CAR_BASE + car_offset;
                    FT_L(body, 0xc0) = FT_L(car, 0x10c);
                    FT_L(body, 0xbc) = FT_L(car, 0x108);

                    car = FT_CAR_BASE + car_offset;
                    if (FT_D(car, 0x148) > 0.4) {
                        collision_scale = 1.0;
                    } else {
                        collision_scale = 4.0;
                    }
                    participant_type = FT_L(FT_PARTICIPANT_BASE, participant_offset + 4);

                    if ((participant_type == 2 && car_offset != 0) ||
                            (participant_type == 1 && g_race_network_mode == 4)) {
                        if (FT_L(car, 0x528) == 0) {
                            ft_sim_integrate_car_planar_position(car_index);
                            ft_sim_update_car_vertical_transition(car_index);
                        }
                    } else {
                        ft_sim_update_car_planar_motion((FtSimCarBody *)body, FT_L(car, 0x270), collision_scale);
                        ft_app_emit_car_recovery_sound_and_particles(car_index);
                        if (g_race_network_mode != 2) {
                            ft_sim_update_car_planar_response(car_index);
                        }
                    }

                    car = FT_CAR_BASE + car_offset;
                    if (FT_D(car, 0x120) + 30.0 < FT_D(car, 8)) {
                        FT_L(car, 0x270) = 1;
                    }
                    ft_sim_transform_car_planar_points((FtSimCarBody *)(FT_BODY_BASE + body_offset), FT_D(FT_CAR_BASE + car_offset, 0x5cc));
                }

                body_offset += FT_BODY_STRIDE;
                participant_offset += FT_PARTICIPANT_STRIDE;
                car_offset += FT_CAR_STRIDE;
                car_index++;
            } while (g_sim_active_car_count > car_index);
        }

        ft_app_update_race_participant_rankings();
        if (g_race_game_mode == 3) {
            ft_app_handle_race_elimination();
        }

        car_offset = 0;
        car_index = 0;
        while (car_index < g_sim_active_car_count) {
            FT_L(FT_CAR_BASE + car_offset, 0x4848) = 0;
            car_offset += FT_CAR_STRIDE;
            car_index++;
        }

        car_index = 0;
        body_offset = 0;
        car_offset = 0;
        participant_offset = 0;
        while (car_index < g_sim_active_car_count - 1) {
            other_index = car_index + 1;
            /* Derive the three inner cursors from the accepted ordinal;
             * this keeps their spills inside the original 36-byte frame. */
            if (g_sim_active_car_count > other_index) {
                other_body_offset = other_index * FT_BODY_STRIDE;
                other_participant_offset = other_index * FT_PARTICIPANT_STRIDE;
                other_car_offset = other_index * FT_CAR_STRIDE;
                do {
                    car = FT_CAR_BASE;
                    if (fabs(FT_D(car, car_offset) - FT_D(car, other_car_offset)) < 200.0) {
                        /* Original reload after the X gate: do not retain the
                         * first base or its X separation across this read. */
                        other_car = FT_CAR_BASE + other_car_offset;
                        car = (unsigned char *)(uintptr_t)g_car_state_base + car_offset;
                        collision_scale = fabs(FT_D(car, 0x10) - FT_D(other_car, 0x10));
                        if (collision_scale < 200.0 &&
                            FT_L(car, 0x354) == 0 && FT_L(car, 0x358) == 0 &&
                            FT_L(car, 0x35c) == 0 && FT_L(other_car, 0x354) == 0 &&
                            FT_L(other_car, 0x358) == 0 && FT_L(other_car, 0x35c) == 0 &&
                            FT_L(car, 0x350) == 0 && FT_L(other_car, 0x350) == 0 &&
                            FT_L(car, 0x558) == 0 && FT_L(other_car, 0x558) == 0 &&
                            fabs(FT_D(car, 8) - FT_D(other_car, 8)) < 70.0) {
                            if (fabs(FT_D(car, 0) - FT_D(other_car, 0)) < 25.0 &&
                                    collision_scale < 25.0) {
                                if (FT_D(car, 0x20) < FT_D(other_car, 0x20)) {
                                    FT_L(car, 0x558) = 1;
                                    car = FT_CAR_BASE + car_offset;
                                    FT_L(car, 0x55c) = 1;
                                    if (FT_L(FT_PARTICIPANT_BASE, participant_offset + 4) != 2 ||
                                            car_offset == 0) {
                                        car = FT_CAR_BASE + car_offset;
                                        FT_L(car, 0x560) = 1;
                                    }
                                    ft_sim_rebuild_car_mesh(car_index);
                                } else {
                                    FT_L(other_car, 0x558) = 1;
                                    other_car = FT_CAR_BASE + other_car_offset;
                                    FT_L(other_car, 0x55c) = 1;
                                    if (FT_L(FT_PARTICIPANT_BASE, other_participant_offset + 4) != 2 ||
                                            other_car_offset == 0) {
                                        other_car = FT_CAR_BASE + other_car_offset;
                                        FT_L(other_car, 0x560) = 1;
                                    }
                                    ft_sim_rebuild_car_mesh(other_index);
                                }
                            }
                            if (ft_app_resolve_car_pair_contact((FtCarContactBody *)(FT_BODY_BASE + body_offset),
                                              (FtCarContactBody *)(FT_BODY_BASE + other_body_offset)) == 1) {
                                if ((FT_D(FT_BODY_BASE, body_offset + 0x1b8) +
                                        FT_D(FT_BODY_BASE, other_body_offset + 0x1b8)) *
                                        0.5 > 15.0) {
                                    ft_sim_emit_car_impact_sound_and_particles(car_index, other_index);
                                }
                                sound_value = (int32_t)fabs((FT_D(FT_BODY_BASE, body_offset + 0x1b8) +
                                     FT_D(FT_BODY_BASE, other_body_offset + 0x1b8)) * 400.0);
                                if (sound_value > FT_SOUND_ARG_LIMIT) sound_value = FT_SOUND_ARG_LIMIT;
                                car = FT_CAR_BASE + car_offset;
                                ft_sound_start_positional_sound(0, 2, 3, 0, sound_value, 0x55f0, 0, (float)(int32_t)FT_D(car, 0), (float)(int32_t)FT_D(car, 0x10));
                            }
                        }
                    }
                    other_body_offset += FT_BODY_STRIDE;
                    other_participant_offset += FT_PARTICIPANT_STRIDE;
                    other_car_offset += FT_CAR_STRIDE;
                    other_index++;
                } while (g_sim_active_car_count > other_index);
            }
            participant_offset += FT_PARTICIPANT_STRIDE;
            body_offset += FT_BODY_STRIDE;
            car_offset += FT_CAR_STRIDE;
            car_index++;
        }

        body_offset = 0;
        car_offset = 0;
        auxiliary_offset = 0;
        car_index = 0;
        participant_offset = 0;
        while (car_index < g_sim_active_car_count) {
            car = FT_CAR_BASE + car_offset;
            if (FT_L(car, 0x57c) == 1) {
                if (FT_L(car, 0x354) == 0 && FT_L(car, 0x358) == 0 &&
                        FT_L(car, 0x35c) == 0 && FT_L(car, 0x350) == 0 &&
                        (FT_L(FT_PARTICIPANT_BASE, participant_offset + 4) != 2 || car_offset == 0) &&
                        (FT_L(FT_PARTICIPANT_BASE, participant_offset + 4) != 1 || g_race_network_mode != 4)) {
                    table_index = FT_L(car, 0x364);
                    if (table_index >= 0) {
                        table_index = FT_L(((unsigned char *)(uintptr_t)g_race_track_segments), table_index * 24);
                    } else {
                        table_index = FT_L(((unsigned char *)(uintptr_t)g_race_track_segments), (abs(table_index) * 24) + 0x0c);
                    }
                    if (g_dynamic_world_object_distance_gate_value < 120.0) {
                        g_render_world_object_filter = FT_L(((unsigned char *)(uintptr_t)g_world_object_component_table), table_index * 12);
                    } else {
                        g_render_world_object_filter = 0;
                    }
                    /* Vue de la voiture : 500 au-dessus d'elle, angle de 85 degrés, sans roulis. */
                    car = FT_CAR_BASE + car_offset;
                    g_world_renderer_state->stage_enabled[FT_WORLD_STAGE_ORIENTATION] = 0;
                    g_world_renderer_state->position[0] = FT_D(car, 0);
                    g_world_renderer_state->position[1] = FT_D(car, 8) + 500.0;
                    g_world_renderer_state->position[2] = FT_D(car, 0x10);
                    g_world_renderer_state->angles[0] = 850.0;
                    g_world_renderer_state->angles[1] = 0.0;
                    g_world_renderer_state->angles[2] = 0.0;
                    g_world_renderer_state->roll = 0;
                    g_world_renderer_state->scaled_width = FT_L(((unsigned char *)(uintptr_t)g_sim_car_camera_base), auxiliary_offset + 0x58);
                    g_world_renderer_state->scaled_height = FT_L(((unsigned char *)(uintptr_t)g_sim_car_camera_base), auxiliary_offset + 0x5c);
                    g_world_renderer_state->combined_dimension_scale = (int32_t)FT_D(((unsigned char *)(uintptr_t)g_sim_car_camera_base), auxiliary_offset + 0x60);
                    ft_scene_collect_nearby_world_spatial_objects();
                    car = FT_CAR_BASE + car_offset;
                    if (fabs(FT_D(car, 0) - FT_D(car, 0x4834)) > 150.0 ||
                            fabs(FT_D(car, 0x10) - FT_D(car, 0x483c)) > 150.0) {
                        transient_value = ft_sim_collect_nearby_track_collision_geometry(g_car_state_base[car_index].nearby_border_edges,
                                                        (int32_t)FT_D(car, 0),
                                                        (int32_t)FT_D(car, 8),
                                                        (int32_t)FT_D(car, 0x10),
                                                        FT_L(car, 0x274));
                        FT_L(car, 0x4830) = transient_value;
                        car = FT_CAR_BASE + car_offset;
                        FT_L(car, 0x4838) = FT_L(car, 4);
                        FT_L(car, 0x4834) = FT_L(car, 0);
                        car = FT_CAR_BASE + car_offset;
                        FT_L(car, 0x4840) = FT_L(car, 0x14);
                        FT_L(car, 0x483c) = FT_L(car, 0x10);
                    }
                    transient_value = FT_L(FT_CAR_BASE + car_offset, 0x4830);
                } else {
                    transient_value = 0;
                }
                car = FT_CAR_BASE + car_offset;
                if (FT_L(car, 0x35c) == 0) {
                    ft_app_resolve_car_barrier_contact((FtCarContactBody *)(FT_BODY_BASE + body_offset),
                                 (const FtCarBarrierSegment *)(car + 0x9b0),
                                 transient_value);
                }
                if (FT_D(FT_BODY_BASE, body_offset + 0x1b8) > 5.0) {
                    sound_value = (int32_t)((FT_D(FT_BODY_BASE, body_offset + 0x1b8) - 5.0) * 2500.0);
                    if (sound_value > FT_SOUND_ARG_LIMIT) sound_value = FT_SOUND_ARG_LIMIT;
                    car = FT_CAR_BASE + car_offset;
                    ft_sound_start_positional_sound(0, 2, 3, 0, sound_value, 0x55f0, 0, (float)(int32_t)FT_D(car, 0), (float)(int32_t)FT_D(car, 0x10));
                }
                body = FT_BODY_BASE + body_offset;
                FT_L(body, 0x1b8) = 0;
                FT_L(body, 0x1bc) = 0;
                FT_L(FT_CAR_BASE + car_offset, 0x57c) = 0;
            }
            body_offset += FT_BODY_STRIDE;
            auxiliary_offset += 200;
            participant_offset += FT_PARTICIPANT_STRIDE;
            car_offset += FT_CAR_STRIDE;
            car_index++;
        }

        car_index = 0;
        body_offset = 0;
        car_offset = 0;
        participant_offset = 0;
        while (car_index < g_sim_active_car_count) {
            car = FT_CAR_BASE + car_offset;
            body = FT_BODY_BASE + body_offset;
            if (FT_L(car, 0x354) == 0 && FT_L(car, 0x358) == 0 &&
                    FT_L(car, 0x35c) == 0 && FT_L(car, 0x350) == 0) {
                FT_D(car, 0xf8) = ft_math_wrap_radians(FT_D(body, 0x28));
                car = FT_CAR_BASE + car_offset;
                FT_L(car, 0x34) = FT_L(car, 0x1c);
                FT_L(car, 0x30) = FT_L(car, 0x18);
                car = FT_CAR_BASE + car_offset;
                FT_L(car, 0x44) = FT_L(car, 0x2c);
                FT_L(car, 0x40) = FT_L(car, 0x28);
                car = FT_CAR_BASE + car_offset;
                body = FT_BODY_BASE + body_offset;
                FT_D(car, 0x18) = FT_D(body, 0x68) * 21.76 - FT_D(car, 0);
                car = FT_CAR_BASE + car_offset;
                body = FT_BODY_BASE + body_offset;
                FT_D(car, 0x28) = FT_D(body, 0x70) * 21.76 - FT_D(car, 0x10);
                car = FT_CAR_BASE + car_offset;
                body = FT_BODY_BASE + body_offset;
                FT_D(car, 0) = FT_D(body, 0x68) * 21.76;
                car = FT_CAR_BASE + car_offset;
                body = FT_BODY_BASE + body_offset;
                FT_D(car, 0x10) = FT_D(body, 0x70) * 21.76;

                car = FT_CAR_BASE + car_offset;
                front_x = FT_D(car, 0) - cos(FT_D(car, 0xf8)) * (double)FT_L(car, 0x5b0);
                front_z = FT_D(car, 0x10) - sin(FT_D(car, 0xf8)) * (double)FT_L(car, 0x5b0);
                rear_x = cos(FT_D(car, 0xf8)) * (double)FT_L(car, 0x5ac) + FT_D(car, 0);
                rear_z = sin(FT_D(car, 0xf8)) * (double)FT_L(car, 0x5ac) + FT_D(car, 0x10);
                FT_D(car, 0x58) = front_x - FT_D(car, 0x48);
                car = FT_CAR_BASE + car_offset;
                FT_D(car, 0x60) = front_z - FT_D(car, 0x50);
                car = FT_CAR_BASE + car_offset;
                FT_D(car, 0x78) = rear_x - FT_D(car, 0x68);
                car = FT_CAR_BASE + car_offset;
                FT_D(car, 0x80) = rear_z - FT_D(car, 0x70);
                car = FT_CAR_BASE + car_offset;
                FT_D(car, 0x48) = front_x;
                car = FT_CAR_BASE + car_offset;
                FT_D(car, 0x50) = front_z;
                car = FT_CAR_BASE + car_offset;
                FT_D(car, 0x68) = rear_x;
                car = FT_CAR_BASE + car_offset;
                FT_D(car, 0x70) = rear_z;

                car = FT_CAR_BASE + car_offset;
                if (FT_L(car, 0x2f8) > 0) {
                    FT_L(car, 0x2f8)--;
                }
                car = FT_CAR_BASE + car_offset;
                if (FT_D(car, 0x28) == 0.0 && FT_D(car, 0x18) == 0.0) {
                    FT_D(car, 0x100) = 0.0;
                } else {
                    FT_D(car, 0x100) = atan2(FT_D(car, 0x28), FT_D(car, 0x18));
                }
                car = FT_CAR_BASE + car_offset;
                body = FT_BODY_BASE + body_offset;
                FT_D(car, 0x118) = fabs(FT_D(body, 0x98) * 3.6);
                car = FT_CAR_BASE + car_offset;
                if (FT_D(car, 0x60) == 0.0 && FT_D(car, 0x58) == 0.0) {
                    FT_D(car, 0x88) = 0.0;
                } else {
                    FT_D(car, 0x88) = atan2(FT_D(car, 0x60), FT_D(car, 0x58));
                }
                if (g_race_network_mode == 2 ||
                        (g_race_network_mode == 3 && FT_L(FT_PARTICIPANT_BASE, participant_offset + 4) == 1) ||
                        car_offset == 0) {
                    car = FT_CAR_BASE + car_offset;
                    FT_D(car, 0x90) = ft_math_wrap_to_period(FT_D(car, 0x88) - FT_D(car, 0xf8),
                                                   6.2831853071796);
                }
                car = FT_CAR_BASE + car_offset;
                if (FT_D(car, 0x80) == 0.0 && FT_D(car, 0x78) == 0.0) {
                    FT_D(car, 0x98) = 0.0;
                } else {
                    FT_D(car, 0x98) = atan2(FT_D(car, 0x80), FT_D(car, 0x78));
                }
                if (g_race_network_mode == 2 ||
                        (g_race_network_mode == 3 && FT_L(FT_PARTICIPANT_BASE, participant_offset + 4) == 1) ||
                        car_offset == 0) {
                    car = FT_CAR_BASE + car_offset;
                    body = FT_BODY_BASE + body_offset;
                    FT_D(car, 0xa0) = ft_math_wrap_to_period(FT_D(car, 0x98) -
                        (FT_D(body, 0xac) + FT_D(car, 0xf8)), 6.2831853071796);
                }

                if (g_race_is_second_half_step == 1 &&
                        (FT_L(FT_PARTICIPANT_BASE, participant_offset + 4) == 1 ||
                         FT_L(FT_CAR_BASE + car_offset, 0x604) == 1)) {
                    g_app_active_race_participant_index = car_index;
                    if (g_race_network_mode == 2 || g_race_network_mode == 3) {
                        if ((FT_L(FT_PARTICIPANT_BASE, participant_offset + 0x0c) == 1 &&
                                FT_L(FT_CAR_BASE + car_offset, 0x27c) != 0) ||
                                FT_L(FT_CAR_BASE + car_offset, 0x604) == 1) {
                            ft_sim_update_car_direction_state(car_index);
                        }
                        if (g_race_network_sync_car_index != car_index ||
                                (g_race_start_countdown_time >= 0.0 &&
                                 g_race_start_countdown_time <= 170.0)) {
                            ft_sim_update_active_car_simulation(0x1f02, 0, 0, 0);
                        } else {
                            ft_sim_update_car_track_interaction((char)car_index);
                        }
                    }
                }
            }
            body_offset += FT_BODY_STRIDE;
            participant_offset += FT_PARTICIPANT_STRIDE;
            car_offset += FT_CAR_STRIDE;
            car_index++;
        }

        if (g_race_is_second_half_step == 0) {
            g_race_network_sync_car_index++;
            if (g_race_network_sync_car_index >= g_sim_active_car_count) {
                g_race_network_sync_car_index = 0;
            }
        }
        if (g_race_game_mode == 2 &&
                g_race_start_countdown_time == (-1.0) &&
                g_ghost_recording_buffer_full == 0) {
            ft_app_record_active_car_ghost_frame();
        }
        g_race_car_update_accumulator -= 0.5;
        g_race_is_second_half_step ^= 1;
    }
}
