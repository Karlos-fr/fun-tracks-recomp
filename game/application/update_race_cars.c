/**
 * @file update_race_cars.c
 * @brief Avance des voitures de la course (0x00422680).
 *
 * Fichier d'origine : réserve 0x00479A50-0x00479B17 ; ft_app_emit_car_recovery_sound_and_particles
 * répète 5, et ft_app_handle_race_elimination, qui répète 0,0 et 1,0, était dans son propre fichier.
 */
#include "game/application/update_race_cars.h"
#include "platform/ft_math.h"
#include "game/data/global_data_links.h"
#include "game/application/update_script_player_object_transforms.h"
#include "game/application/update_script_player_animation.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/application/race_session_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/active_car_ghost_recording.h"
#include "game/simulation/dynamic_world_object_insert.h"
#include "game/simulation/race_timing_reset.h"
#include "game/simulation/race_world_initialization.h"
#include "game/ui/pause_menu_overlay.h"

#define FT_CAR_STRIDE (int32_t)sizeof(FtSimCar)
#define FT_BODY_STRIDE 0x1d0
#define FT_PARTICIPANT_STRIDE 0x4c
#define FT_SOUND_ARG_LIMIT 0x10000
#define FT_CAR_BASE ((unsigned char *)(uintptr_t)g_car_state_base)
#define FT_BODY_BASE ((unsigned char *)(uintptr_t)g_car_motion_base)
#define FT_PARTICIPANT_BASE ((unsigned char *)(uintptr_t)g_race_participant_base)
#define FT_L(ptr, off) (*(int32_t *)(void *)((ptr) + (off)))
#define FT_D(ptr, off) (*(double *)(void *)((ptr) + (off)))

/* Origine : 0x00422680 UpdateRaceCars. */
/** Avance la physique de toutes les voitures du temps delta (unités de jeu), par
 *  demi-pas. */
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
        /* Les décalages ne servent qu'après le test du nombre positif. */
        if (g_sim_active_car_count > 0) {
            car_offset = 0;
            participant_offset = 0;
            body_offset = 0;
            do {
                car = FT_CAR_BASE + car_offset;
                ((FtSimCar *)(car))->probe_spread = ((FtSimCar *)(car))->speed_kmh *
                    0.004545454545454545 + 1.0;

                car = FT_CAR_BASE + car_offset;
                if (((FtSimCar *)(car))->is_recovering_fall == 0 && ((FtSimCar *)(car))->is_recovering_crash == 0 &&
                        ((FtSimCar *)(car))->is_recovering_drowned == 0 && ((FtSimCar *)(car))->is_just_recovered == 0) {
                    participant_type = FT_L(FT_PARTICIPANT_BASE, participant_offset + 4);
                    if ((participant_type == 2 && car_offset != 0) ||
                            (participant_type == 1 && g_race_network_mode == 4)) {
                        ft_sim_change_car_mesh_for_state(car_index, ((FtSimCar *)(car))->network_event);
                    } else {
                        ft_sim_update_car_race_state(car_index);
                    }

                    car = FT_CAR_BASE + car_offset;
                    if (((FtSimCar *)(car))->landing_frames > 0) {
                        if (((FtSimCar *)(car))->landing_frames == 1) {
                            sound_value = (int32_t)(fabs(((FtSimCar *)(car))->velocity_y * 8192.0) + 4096.0);
                            if (sound_value > FT_SOUND_ARG_LIMIT) sound_value = FT_SOUND_ARG_LIMIT;
                            ft_sound_start_positional_sound(0, 2, 9, 0, sound_value, 0x55f0, 0, (float)(int32_t)((FtSimCar *)(car))->position_x, (float)(int32_t)((FtSimCar *)(car))->position_z);
                        }
                        car = FT_CAR_BASE + car_offset;
                        ((FtSimCar *)(car))->landing_frames++;
                        car = FT_CAR_BASE + car_offset;
                        if (((FtSimCar *)(car))->landing_frames > 4) {
                            ((FtSimCar *)(car))->landing_frames = 0;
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
                    if (((FtSimCar *)(car))->grip > 0.4) {
                        collision_scale = 1.0;
                    } else {
                        collision_scale = 4.0;
                    }
                    participant_type = FT_L(FT_PARTICIPANT_BASE, participant_offset + 4);

                    if ((participant_type == 2 && car_offset != 0) ||
                            (participant_type == 1 && g_race_network_mode == 4)) {
                        if (((FtSimCar *)(car))->has_finished == 0) {
                            ft_sim_integrate_car_planar_position(car_index);
                            ft_sim_update_car_vertical_transition(car_index);
                        }
                    } else {
                        ft_sim_update_car_planar_motion((FtSimCarBody *)body, ((FtSimCar *)(car))->is_airborne, collision_scale);
                        ft_app_emit_car_recovery_sound_and_particles(car_index);
                        if (g_race_network_mode != 2) {
                            ft_sim_update_car_planar_response(car_index);
                        }
                    }

                    car = FT_CAR_BASE + car_offset;
                    if (((FtSimCar *)(car))->ground_height + 30.0 < ((FtSimCar *)(car))->position_y) {
                        ((FtSimCar *)(car))->is_airborne = 1;
                    }
                    ft_sim_transform_car_planar_points((FtSimCarBody *)(FT_BODY_BASE + body_offset), ((FtSimCar *)(FT_CAR_BASE + car_offset))->probe_spread);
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
            ((FtSimCar *)(FT_CAR_BASE + car_offset))->is_network_driven = 0;
            car_offset += FT_CAR_STRIDE;
            car_index++;
        }

        car_index = 0;
        body_offset = 0;
        car_offset = 0;
        participant_offset = 0;
        while (car_index < g_sim_active_car_count - 1) {
            other_index = car_index + 1;
            if (g_sim_active_car_count > other_index) {
                other_body_offset = other_index * FT_BODY_STRIDE;
                other_participant_offset = other_index * FT_PARTICIPANT_STRIDE;
                other_car_offset = other_index * FT_CAR_STRIDE;
                do {
                    car = FT_CAR_BASE;
                    if (fabs(FT_D(car, car_offset) - FT_D(car, other_car_offset)) < 200.0) {
                        other_car = FT_CAR_BASE + other_car_offset;
                        car = (unsigned char *)(uintptr_t)g_car_state_base + car_offset;
                        collision_scale = fabs(((FtSimCar *)(car))->position_z - ((FtSimCar *)(other_car))->position_z);
                        if (collision_scale < 200.0 &&
                            ((FtSimCar *)(car))->is_recovering_fall == 0 && ((FtSimCar *)(car))->is_recovering_crash == 0 &&
                            ((FtSimCar *)(car))->is_recovering_drowned == 0 && ((FtSimCar *)(other_car))->is_recovering_fall == 0 &&
                            ((FtSimCar *)(other_car))->is_recovering_crash == 0 && ((FtSimCar *)(other_car))->is_recovering_drowned == 0 &&
                            ((FtSimCar *)(car))->is_just_recovered == 0 && ((FtSimCar *)(other_car))->is_just_recovered == 0 &&
                            ((FtSimCar *)(car))->flattened_frames == 0 && ((FtSimCar *)(other_car))->flattened_frames == 0 &&
                            fabs(((FtSimCar *)(car))->position_y - ((FtSimCar *)(other_car))->position_y) < 70.0) {
                            if (fabs(((FtSimCar *)(car))->position_x - ((FtSimCar *)(other_car))->position_x) < 25.0 &&
                                    collision_scale < 25.0) {
                                if (((FtSimCar *)(car))->velocity_y < ((FtSimCar *)(other_car))->velocity_y) {
                                    ((FtSimCar *)(car))->flattened_frames = 1;
                                    car = FT_CAR_BASE + car_offset;
                                    ((FtSimCar *)(car))->is_flattened = 1;
                                    if (FT_L(FT_PARTICIPANT_BASE, participant_offset + 4) != 2 ||
                                            car_offset == 0) {
                                        car = FT_CAR_BASE + car_offset;
                                        ((FtSimCar *)(car))->is_flattening_locked = 1;
                                    }
                                    ft_sim_rebuild_car_mesh(car_index);
                                } else {
                                    ((FtSimCar *)(other_car))->flattened_frames = 1;
                                    other_car = FT_CAR_BASE + other_car_offset;
                                    ((FtSimCar *)(other_car))->is_flattened = 1;
                                    if (FT_L(FT_PARTICIPANT_BASE, other_participant_offset + 4) != 2 ||
                                            other_car_offset == 0) {
                                        other_car = FT_CAR_BASE + other_car_offset;
                                        ((FtSimCar *)(other_car))->is_flattening_locked = 1;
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
                                ft_sound_start_positional_sound(0, 2, 3, 0, sound_value, 0x55f0, 0, (float)(int32_t)((FtSimCar *)(car))->position_x, (float)(int32_t)((FtSimCar *)(car))->position_z);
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
            if (((FtSimCar *)(car))->has_wall_contact == 1) {
                if (((FtSimCar *)(car))->is_recovering_fall == 0 && ((FtSimCar *)(car))->is_recovering_crash == 0 &&
                        ((FtSimCar *)(car))->is_recovering_drowned == 0 && ((FtSimCar *)(car))->is_just_recovered == 0 &&
                        (FT_L(FT_PARTICIPANT_BASE, participant_offset + 4) != 2 || car_offset == 0) &&
                        (FT_L(FT_PARTICIPANT_BASE, participant_offset + 4) != 1 || g_race_network_mode != 4)) {
                    table_index = ((FtSimCar *)(car))->track_segment;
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
                    g_world_renderer_state->position[0] = ((FtSimCar *)(car))->position_x;
                    g_world_renderer_state->position[1] = ((FtSimCar *)(car))->position_y + 500.0;
                    g_world_renderer_state->position[2] = ((FtSimCar *)(car))->position_z;
                    g_world_renderer_state->angles[0] = 850.0;
                    g_world_renderer_state->angles[1] = 0.0;
                    g_world_renderer_state->angles[2] = 0.0;
                    g_world_renderer_state->roll = 0;
                    g_world_renderer_state->scaled_width = FT_L(((unsigned char *)(uintptr_t)g_sim_car_camera_base), auxiliary_offset + 0x58);
                    g_world_renderer_state->scaled_height = FT_L(((unsigned char *)(uintptr_t)g_sim_car_camera_base), auxiliary_offset + 0x5c);
                    g_world_renderer_state->combined_dimension_scale = (int32_t)FT_D(((unsigned char *)(uintptr_t)g_sim_car_camera_base), auxiliary_offset + 0x60);
                    ft_scene_collect_nearby_world_spatial_objects();
                    car = FT_CAR_BASE + car_offset;
                    if (fabs(((FtSimCar *)(car))->position_x - ((FtSimCar *)(car))->nearby_border_origin_x) > 150.0 ||
                            fabs(((FtSimCar *)(car))->position_z - ((FtSimCar *)(car))->nearby_border_origin_z) > 150.0) {
                        transient_value = ft_sim_collect_nearby_track_collision_geometry(g_car_state_base[car_index].nearby_border_edges,
                                                        (int32_t)((FtSimCar *)(car))->position_x,
                                                        (int32_t)((FtSimCar *)(car))->position_y,
                                                        (int32_t)((FtSimCar *)(car))->position_z,
                                                        ((FtSimCar *)(car))->is_on_upper_level);
                        ((FtSimCar *)(car))->nearby_border_edge_count = transient_value;
                        car = FT_CAR_BASE + car_offset;
                        ((FtSimCar *)(car))->nearby_border_origin_x = ((FtSimCar *)(car))->position_x;
                        ((FtSimCar *)(car))->nearby_border_origin_z = ((FtSimCar *)(car))->position_z;
                    }
                    transient_value = ((FtSimCar *)(FT_CAR_BASE + car_offset))->nearby_border_edge_count;
                } else {
                    transient_value = 0;
                }
                car = FT_CAR_BASE + car_offset;
                if (((FtSimCar *)(car))->is_recovering_drowned == 0) {
                    ft_app_resolve_car_barrier_contact((FtCarContactBody *)(FT_BODY_BASE + body_offset),
                                 (const FtCarBarrierSegment *)((FtSimCar *)(car))->nearby_border_edges,
                                 transient_value);
                }
                if (FT_D(FT_BODY_BASE, body_offset + 0x1b8) > 5.0) {
                    sound_value = (int32_t)((FT_D(FT_BODY_BASE, body_offset + 0x1b8) - 5.0) * 2500.0);
                    if (sound_value > FT_SOUND_ARG_LIMIT) sound_value = FT_SOUND_ARG_LIMIT;
                    car = FT_CAR_BASE + car_offset;
                    ft_sound_start_positional_sound(0, 2, 3, 0, sound_value, 0x55f0, 0, (float)(int32_t)((FtSimCar *)(car))->position_x, (float)(int32_t)((FtSimCar *)(car))->position_z);
                }
                body = FT_BODY_BASE + body_offset;
                FT_L(body, 0x1b8) = 0;
                FT_L(body, 0x1bc) = 0;
                ((FtSimCar *)(FT_CAR_BASE + car_offset))->has_wall_contact = 0;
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
            if (((FtSimCar *)(car))->is_recovering_fall == 0 && ((FtSimCar *)(car))->is_recovering_crash == 0 &&
                    ((FtSimCar *)(car))->is_recovering_drowned == 0 && ((FtSimCar *)(car))->is_just_recovered == 0) {
                ((FtSimCar *)(car))->heading_rad = ft_math_wrap_radians(FT_D(body, 0x28));
                car = FT_CAR_BASE + car_offset;
                ((FtSimCar *)(car))->previous_velocity_x = ((FtSimCar *)(car))->velocity_x;
                ((FtSimCar *)(car))->previous_velocity_z = ((FtSimCar *)(car))->velocity_z;
                car = FT_CAR_BASE + car_offset;
                body = FT_BODY_BASE + body_offset;
                ((FtSimCar *)(car))->velocity_x = FT_D(body, 0x68) * 21.76 - ((FtSimCar *)(car))->position_x;
                car = FT_CAR_BASE + car_offset;
                body = FT_BODY_BASE + body_offset;
                ((FtSimCar *)(car))->velocity_z = FT_D(body, 0x70) * 21.76 - ((FtSimCar *)(car))->position_z;
                car = FT_CAR_BASE + car_offset;
                body = FT_BODY_BASE + body_offset;
                ((FtSimCar *)(car))->position_x = FT_D(body, 0x68) * 21.76;
                car = FT_CAR_BASE + car_offset;
                body = FT_BODY_BASE + body_offset;
                ((FtSimCar *)(car))->position_z = FT_D(body, 0x70) * 21.76;

                car = FT_CAR_BASE + car_offset;
                front_x = ((FtSimCar *)(car))->position_x - ft_cos(((FtSimCar *)(car))->heading_rad) * (double)((FtSimCar *)(car))->rear_axle_distance;
                front_z = ((FtSimCar *)(car))->position_z - ft_sin(((FtSimCar *)(car))->heading_rad) * (double)((FtSimCar *)(car))->rear_axle_distance;
                rear_x = ft_cos(((FtSimCar *)(car))->heading_rad) * (double)((FtSimCar *)(car))->front_axle_distance + ((FtSimCar *)(car))->position_x;
                rear_z = ft_sin(((FtSimCar *)(car))->heading_rad) * (double)((FtSimCar *)(car))->front_axle_distance + ((FtSimCar *)(car))->position_z;
                ((FtSimCar *)(car))->rear_axle_velocity_x = front_x - ((FtSimCar *)(car))->rear_axle_x;
                car = FT_CAR_BASE + car_offset;
                ((FtSimCar *)(car))->rear_axle_velocity_z = front_z - ((FtSimCar *)(car))->rear_axle_z;
                car = FT_CAR_BASE + car_offset;
                ((FtSimCar *)(car))->front_axle_velocity_x = rear_x - ((FtSimCar *)(car))->front_axle_x;
                car = FT_CAR_BASE + car_offset;
                ((FtSimCar *)(car))->front_axle_velocity_z = rear_z - ((FtSimCar *)(car))->front_axle_z;
                car = FT_CAR_BASE + car_offset;
                ((FtSimCar *)(car))->rear_axle_x = front_x;
                car = FT_CAR_BASE + car_offset;
                ((FtSimCar *)(car))->rear_axle_z = front_z;
                car = FT_CAR_BASE + car_offset;
                ((FtSimCar *)(car))->front_axle_x = rear_x;
                car = FT_CAR_BASE + car_offset;
                ((FtSimCar *)(car))->front_axle_z = rear_z;

                car = FT_CAR_BASE + car_offset;
                if (((FtSimCar *)(car))->forced_skid_frames > 0) {
                    ((FtSimCar *)(car))->forced_skid_frames--;
                }
                car = FT_CAR_BASE + car_offset;
                if (((FtSimCar *)(car))->velocity_z == 0.0 && ((FtSimCar *)(car))->velocity_x == 0.0) {
                    ((FtSimCar *)(car))->motion_heading_rad = 0.0;
                } else {
                    ((FtSimCar *)(car))->motion_heading_rad = ft_atan2(((FtSimCar *)(car))->velocity_z, ((FtSimCar *)(car))->velocity_x);
                }
                car = FT_CAR_BASE + car_offset;
                body = FT_BODY_BASE + body_offset;
                ((FtSimCar *)(car))->speed_kmh = fabs(FT_D(body, 0x98) * 3.6);
                car = FT_CAR_BASE + car_offset;
                if (((FtSimCar *)(car))->rear_axle_velocity_z == 0.0 && ((FtSimCar *)(car))->rear_axle_velocity_x == 0.0) {
                    ((FtSimCar *)(car))->rear_motion_heading_rad = 0.0;
                } else {
                    ((FtSimCar *)(car))->rear_motion_heading_rad = ft_atan2(((FtSimCar *)(car))->rear_axle_velocity_z, ((FtSimCar *)(car))->rear_axle_velocity_x);
                }
                if (g_race_network_mode == 2 ||
                        (g_race_network_mode == 3 && FT_L(FT_PARTICIPANT_BASE, participant_offset + 4) == 1) ||
                        car_offset == 0) {
                    car = FT_CAR_BASE + car_offset;
                    ((FtSimCar *)(car))->rear_slip_angle_rad = ft_math_wrap_to_period(((FtSimCar *)(car))->rear_motion_heading_rad - ((FtSimCar *)(car))->heading_rad,
                                                   6.2831853071796);
                }
                car = FT_CAR_BASE + car_offset;
                if (((FtSimCar *)(car))->front_axle_velocity_z == 0.0 && ((FtSimCar *)(car))->front_axle_velocity_x == 0.0) {
                    ((FtSimCar *)(car))->front_motion_heading_rad = 0.0;
                } else {
                    ((FtSimCar *)(car))->front_motion_heading_rad = ft_atan2(((FtSimCar *)(car))->front_axle_velocity_z, ((FtSimCar *)(car))->front_axle_velocity_x);
                }
                if (g_race_network_mode == 2 ||
                        (g_race_network_mode == 3 && FT_L(FT_PARTICIPANT_BASE, participant_offset + 4) == 1) ||
                        car_offset == 0) {
                    car = FT_CAR_BASE + car_offset;
                    body = FT_BODY_BASE + body_offset;
                    ((FtSimCar *)(car))->front_slip_angle_rad = ft_math_wrap_to_period(((FtSimCar *)(car))->front_motion_heading_rad -
                        (FT_D(body, 0xac) + ((FtSimCar *)(car))->heading_rad), 6.2831853071796);
                }

                if (g_race_is_second_half_step == 1 &&
                        (FT_L(FT_PARTICIPANT_BASE, participant_offset + 4) == 1 ||
                         ((FtSimCar *)(FT_CAR_BASE + car_offset))->is_qualified == 1)) {
                    g_app_active_race_participant_index = car_index;
                    if (g_race_network_mode == 2 || g_race_network_mode == 3) {
                        if ((FT_L(FT_PARTICIPANT_BASE, participant_offset + 0x0c) == 1 &&
                                ((FtSimCar *)(FT_CAR_BASE + car_offset))->gear != 0) ||
                                ((FtSimCar *)(FT_CAR_BASE + car_offset))->is_qualified == 1) {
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
