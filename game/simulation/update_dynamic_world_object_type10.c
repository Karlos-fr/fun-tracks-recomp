/* ft_sim_update_dynamic_world_object_type10 (0x00432040-0x00432F1F). Original file: pool
 * 0x0047A2C0-0x0047A337; ft_sim_spawn_weather_dynamic_objects repeats 1024 (0x0047A2F8
 * here, 0x0047A350 there). Its constant pool is emitted by this source alone;
 * the routines without constants after it stay with it (no evidence either
 * way).
 */
#include "game/simulation/update_dynamic_world_object_type10.h"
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

/* Origine : 0x00432040 UpdateDynamicWorldObjectType10. */
/*
 * Updates a type 10 dynamic world object and restores the car after its initial motion.
 *
 * Parameters:
 *   object_record: dynamic object update record.
 *   object_index: caller supplied object index, currently kept for ABI shape.
 * Returns: nothing.
 */
void ft_sim_update_dynamic_world_object_type10(FtType10WorldObjectPartial *object_record, int32_t object_index)
{
    FtType10WorldObjectPartial *record;
    int32_t lifetime;
    int32_t z_value;
    int32_t x_value;
    int32_t mode;
    int32_t y_value;
    int32_t car_index;
    unsigned char *car;
    int32_t sum_x, sum_y, sum_z, vertex_count;
    int32_t direction, magnitude, geometry_id, steps;
    int32_t origin_x, origin_y, origin_z, remaining;
    int32_t a, b, c, blocked, i;
    int32_t *geometry, *mesh, *face;
    const FtSimTrackSegment *segments;
    const FtSimTrackSegment *reverse_slot;
    unsigned char *other;
    int loop_count;
    double motion_step, heading, selected_heading, alternate_heading, curve_input, curve;
    void *handle_record;


    (void)object_index;
    record = (FtType10WorldObjectPartial *)object_record;
    sum_x = 0;
    sum_z = 0;
    sum_y = 0;
    vertex_count = 0;
    x_value = record->x;
    y_value = record->y;
    z_value = record->z;
    car_index = record->car_index;
    mode = record->phase;
    lifetime = record->lifetime;

    ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->turbo_charge = 100.0;
    ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->turbo_mode = 0;

    if (mode == 0) {
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->recovery_start_x = ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->position_x;
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->recovery_start_y = ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->position_y;
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->recovery_start_z = ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->position_z;
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->recovery_start_heading_rad = ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->heading_rad;
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->is_airborne = 1;

        if (((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->is_rear_skidding == 1) {
            handle_record = ft_audio_resolve_sound_voice_handle(((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->rear_skid_sound_handle);
            if (handle_record != 0) {
                FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040(handle_record, 0x10) = 0;
            }
            ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(g_app_active_race_participant_index))->is_rear_skidding = 0;
        }
        if (((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->is_front_skidding == 1) {
            handle_record = ft_audio_resolve_sound_voice_handle(((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->front_skid_sound_handle);
            if (handle_record != 0) {
                FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_L432040(handle_record, 0x10) = 0;
            }
            ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(g_app_active_race_participant_index))->is_front_skidding = 0;
        }

    }

    if (mode <= 30) {
        steps = 30 - mode;
        if (steps > 10) steps = 10;
        /* The scratch double is reused for heading/elapsed later in the ASM. */
        motion_step = (double)steps;
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->recovery_start_x =
            motion_step + ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->recovery_start_x;
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->recovery_start_z += motion_step;
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->position_x += motion_step;
        if (mode < 10)
            ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->position_y += 4.0;
        else
            ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->position_y -= 10.0;
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->position_z += motion_step;
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->roll_rad += 0.2;
        ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->pitch_rad += 0.25;
        if ((double)ft_math_draw_random_unit() == 1.0) {
            car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index);
            ft_sound_start_positional_sound(0, 2, 1, 0, 65536, 22000, 0,
                (float)(int32_t)((FtSimCar *)(void *)car)->position_x,
                (float)(int32_t)((FtSimCar *)(void *)car)->position_z);
        }
        if (30 == mode) {
            if (g_car_world_object_base[car_index].movement_mode != 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CHEAT_GATE == 0) {
                ft_scene_remove_world_spatial_object(&g_car_world_object_base[car_index]);
            }
            if (g_race_car_wheel_transforms[car_index * 4].movement_mode != 0) {
                ft_scene_remove_world_spatial_object(&g_race_car_wheel_transforms[car_index * 4]);
            }
            if (g_race_car_wheel_transforms[car_index * 4 + 1].movement_mode != 0) {
                ft_scene_remove_world_spatial_object(&g_race_car_wheel_transforms[car_index * 4 + 1]);
            }
            if (g_race_car_wheel_transforms[car_index * 4 + 2].movement_mode != 0) {
                ft_scene_remove_world_spatial_object(&g_race_car_wheel_transforms[car_index * 4 + 2]);
            }
            if (g_race_car_wheel_transforms[car_index * 4 + 3].movement_mode != 0) {
                ft_scene_remove_world_spatial_object(&g_race_car_wheel_transforms[car_index * 4 + 3]);
            }
            if (g_race_car_object_transforms[car_index].movement_mode != 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CHEAT_GATE == 0) {
                ft_scene_remove_world_spatial_object(&g_race_car_object_transforms[car_index]);
            }
            if (((int32_t *)(uintptr_t)g_race_participant_base)[
                    car_index + car_index * 18] == 7 &&
                    FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CHEAT_GATE == 0) {
                if (g_race_car_body_transforms[car_index].movement_mode != 0) {
                    ft_scene_remove_world_spatial_object(&g_race_car_body_transforms[car_index]);
                }
            }

        }
    }

    if (lifetime - mode == 20) {
        loop_count = 10;
        do {
            g_sim_dynamic_effect_request.words[0] = 11;
            g_sim_dynamic_effect_request.words[1] = car_index;
            g_sim_dynamic_effect_request.words[2] = 0;
            g_sim_dynamic_effect_request.words[3] = (int32_t)(((double)ft_math_draw_random_unit() *
                359.0) * 1024.0);
            g_sim_dynamic_effect_request.words[4] = (int32_t)(((double)ft_math_draw_random_unit() *
                359.0) * 1024.0);
            g_sim_dynamic_effect_request.words[5] = 0;
            g_sim_dynamic_effect_request.words[6] = 0;
            g_sim_dynamic_effect_request.words[7] = 10240;
            g_sim_dynamic_effect_request.words[9] = 60;
            g_sim_dynamic_effect_request.words[8] = 0;
            ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
        } while (--loop_count != 0);
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index);
        ft_sound_start_positional_sound(0, 4, 3, 0, 57344, 0, 0,
            (float)(int32_t)((FtSimCar *)(void *)car)->position_x, (float)(int32_t)((FtSimCar *)(void *)car)->position_z);
    }
    if (lifetime - 40 < mode) {
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index);
        direction = ((FtSimCar *)(void *)car)->track_segment;
        magnitude = direction < 0 ? -direction : direction;
        /* Les segments de piste de la région (g_race_track_segments) ; la
         * direction de la piste deux segments plus loin donne le cap des débris. */
        segments = (const FtSimTrackSegment *)(uintptr_t)g_race_track_segments;
        if (magnitude + 2 < g_sim_track_segment_count) {
            if (direction >= 0) {
                heading = segments[direction + 2].forward_heading_rad - 1.5707963267949;
                geometry_id = segments[direction + 2].forward_placement;
                if (heading < 0.0) heading += 6.2831853071796;
            } else {
                reverse_slot = &segments[magnitude + 2];
                heading = segments[magnitude + 2].reverse_heading_rad - 1.5707963267949;
                geometry_id = reverse_slot->reverse_placement;
                if (heading < 0.0) heading += 6.2831853071796;
                if (10000 == geometry_id) {
                    /* Bizarrerie d'origine : l'indice reste celui du sens inverse (négatif), donc
                     * lit le segment direction + 2, avant le segment courant. */
                    heading = segments[direction + 2].forward_heading_rad - 1.5707963267949;
                    geometry_id = segments[direction + 2].forward_placement;
                    if (0.0 > heading) heading += 6.2831853071796;
                }
                if (geometry_id == -2) {
                    /* -2 : segment sans objet dans ce sens ; on avance jusqu'au suivant. */
                    steps = 0;
                    do {
                        ++reverse_slot;
                        geometry_id = reverse_slot->reverse_placement;
                        steps++;
                    } while (geometry_id == -2);
                    heading = segments[magnitude + steps + 2].forward_heading_rad - 1.5707963267949;
                    geometry_id = segments[magnitude + steps + 2].forward_placement;
                    if (0.0 > heading) heading += 6.2831853071796;
                }
            }
        } else {
            heading = segments[0].forward_heading_rad - 1.5707963267949;
            geometry_id = segments[0].forward_placement;
            if (heading < 0.0) heading += 6.2831853071796;
        }
        /* Observed stride is 20, including the Z read at offset 20. */
        geometry = (int32_t *)(uintptr_t)g_sim_level_placements + geometry_id * 5;
        origin_x = geometry[3] + 25600;
        origin_y = geometry[4];
        origin_z = geometry[5] + 25600;
        mesh = (int32_t *)(uintptr_t)g_level_mesh_data + geometry[1];
        face = mesh + 2 + mesh[0] * 3;
        remaining = mesh[1];
        if (remaining > 0) {
            do {
                b = face[2] * 3;
                a = face[1] * 3;
                c = face[3] * 3;
                if (((uint32_t)face[0] & 0xffff0000UL) < 0x00280000UL) {
                    sum_x += (origin_x + mesh[a + 2]);
                    sum_x += origin_x + mesh[b + 2];
                    sum_x += (origin_x + mesh[c + 2]);
                    sum_y = sum_y - mesh[a + 3] + origin_y;
                    sum_y = sum_y - mesh[b + 3] + origin_y;
                    sum_y = sum_y - mesh[c + 3] + origin_y;
                    sum_z += mesh[a + 4] + origin_z;
                    sum_z += (mesh[b + 4] + origin_z);
                    sum_z += mesh[c + 4] + origin_z;
                    vertex_count += 3;
                }
                face += 11;
            } while (--remaining != 0);
        }
        /* No accepted face causes the original signed division exception. */
        sum_x /= vertex_count;
        sum_y = sum_y / vertex_count + 250;
        sum_z /= vertex_count;
        selected_heading = heading;
        if (0.0 > heading) selected_heading += 6.2831853071796;
        /* Reuse the former heading temporary for elapsed time, as in the ASM.
         * A separate double changes MSVC 4.2 stack-slot allocation. */
        heading = (double)(mode - lifetime + 40);
        curve_input = heading * 0.025;
        curve = ft_sim_evaluate_quantized_curve(curve_input);
        ((FtSimCar *)(void *)car)->position_x = ((double)sum_x - ((FtSimCar *)(void *)car)->recovery_start_x) * curve + ((FtSimCar *)(void *)car)->recovery_start_x;
        other = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index);
        ((FtSimCar *)(void *)other)->position_y = ((double)sum_y - ((FtSimCar *)(void *)other)->recovery_start_y) * heading *
            0.025 + ((FtSimCar *)(void *)other)->recovery_start_y;
        other = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index);
        curve = ft_sim_evaluate_quantized_curve(curve_input);
        alternate_heading = selected_heading - 6.2831853071796;
        ((FtSimCar *)(void *)other)->position_z = ((double)sum_z - ((FtSimCar *)(void *)other)->recovery_start_z) * curve + ((FtSimCar *)(void *)other)->recovery_start_z;
        other = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index);
        if (fabs(alternate_heading - ((FtSimCar *)(void *)other)->recovery_start_heading_rad) <
                fabs(selected_heading - ((FtSimCar *)(void *)other)->recovery_start_heading_rad)) selected_heading = alternate_heading;
        ((FtSimCar *)(void *)other)->heading_rad = (selected_heading - ((FtSimCar *)(void *)other)->recovery_start_heading_rad) * heading *
            0.025 + ((FtSimCar *)(void *)other)->recovery_start_heading_rad;
        if (((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->heading_rad > 3.1415926535898) ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->heading_rad -= 6.2831853071796;
        if (((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->heading_rad < (-3.1415926535898)) ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->heading_rad += 6.2831853071796;
    }
    ++mode;
    if (mode >= lifetime) {
        i = 0;
        blocked = 0;
        other = (unsigned char *)(uintptr_t)g_car_state_base;
        while (i < g_sim_active_car_count) {
            if (car_index != i) {
                car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index);
                if (fabs(((FtSimCar *)(void *)other)->position_x - ((FtSimCar *)(void *)car)->position_x) < 120.0 &&
                    fabs(((FtSimCar *)(void *)other)->position_y - ((FtSimCar *)(void *)car)->position_y) < 120.0 &&
                    fabs(((FtSimCar *)(void *)other)->position_z - ((FtSimCar *)(void *)car)->position_z) < 120.0 &&
                    ((FtSimCar *)(void *)other)->is_recovering_fall == 0 && ((FtSimCar *)(void *)other)->is_recovering_crash == 0 && ((FtSimCar *)(void *)other)->is_recovering_drowned == 0)
                    blocked = 1;
            }
            other += 18508;
            i++;
        }
        car = FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index);
        if (blocked || (((FtSimCar *)(void *)car)->has_finished != 0 && ((FtSimCar *)(void *)car)->is_qualified != 1)) {
            --mode;
        } else {
            record->type = 0;
            ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->is_just_recovered = 1;
            ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->is_recovering_drowned = 0;
            ((FtSimCar *)(void *)FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CAR432040(car_index))->turbo_charge = 100.0;
            if (g_car_world_object_base[car_index].movement_mode == 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CHEAT_GATE == 0) {
                ft_scene_insert_world_spatial_object(&g_car_world_object_base[car_index]);
            }
            if (g_race_car_wheel_transforms[car_index * 4].movement_mode == 0) {
                ft_scene_insert_world_spatial_object(&g_race_car_wheel_transforms[car_index * 4]);
            }
            if (g_race_car_wheel_transforms[car_index * 4 + 1].movement_mode == 0) {
                ft_scene_insert_world_spatial_object(&g_race_car_wheel_transforms[car_index * 4 + 1]);
            }
            if (g_race_car_wheel_transforms[car_index * 4 + 2].movement_mode == 0) {
                ft_scene_insert_world_spatial_object(&g_race_car_wheel_transforms[car_index * 4 + 2]);
            }
            if (g_race_car_wheel_transforms[car_index * 4 + 3].movement_mode == 0) {
                ft_scene_insert_world_spatial_object(&g_race_car_wheel_transforms[car_index * 4 + 3]);
            }
            if (g_race_car_object_transforms[car_index].movement_mode == 0 && FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CHEAT_GATE == 0) {
                ft_scene_insert_world_spatial_object(&g_race_car_object_transforms[car_index]);
            }
            if (((int32_t *)(uintptr_t)g_race_participant_base)[
                    car_index + car_index * 18] == 7 &&
                    FT_UPDATE_DYNAMIC_WORLD_OBJECT_TYPE10_CHEAT_GATE == 0) {
                if (g_race_car_body_transforms[car_index].movement_mode == 0) {
                    ft_scene_insert_world_spatial_object(&g_race_car_body_transforms[car_index]);
                }
            }

            ft_sim_update_car_and_wheel_objects(car_index);
        }
    }
    record->y = y_value;
    record->x = x_value;
    record->z = z_value;
    record->phase = mode;
}

/* Origine : 0x00432BB0 UpdateTransientCarSpatialObject. */
void __cdecl ft_sim_update_transient_car_spatial_object(uint8_t *state, int32_t slot)
{
    int32_t car_index;
    int32_t component2;
    int32_t component1;
    int32_t component0;
    int32_t delta0, delta1, delta2;
    int32_t limit, counter;
    uint32_t q;
    FtSimSpriteMesh *mesh;
    FtAnimatedObjectTransform *owner;

    car_index = FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x04);
    component0 = FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x08);
    component1 = FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x0c);
    component2 = FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x10);
    delta0 = FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x14);
    delta1 = FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x18);
    delta2 = FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x1c);
    counter = FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x20);
    limit = FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x24);
    mesh = &FT_UPDATE_TRANSPARENT_SPRITE_OBJECT_TRANSPARENT_SPRITE_BOUNDS[slot];
    owner = &g_sim_dynamic_world_owner_slots[slot];

    if (counter == 0) {
        mesh->vertex_count_00 = 1;
        mesh->polygon_count_04 = 1;
        mesh->vertex_x = 0;
        mesh->vertex_y = 0;
        mesh->vertex_z = 0;
        mesh->polygon_type_14 = 7;
        mesh->polygon_vertex_index = 0;
        mesh->frame_value_0_1c = 0x2100;
        mesh->frame_value_1_20 = 0x5400;
        mesh->frame_value_2_24 = 0x4200;
        mesh->frame_value_3_28 = 0x7500;
        mesh->polygon_reserved = 0;
        mesh->width_30 = g_race_view_width_scale * 150;
        mesh->height_34 = g_race_view_height_scale * 150;
        ft_scene_initialize_spatial_object(owner, (const FtWorldMesh *)mesh, 2, 200, 0, 20, 0);
    }

    mesh->vertex_x = 250 - counter * 8;
    if (mesh->vertex_x < 50)
        mesh->vertex_x = 50;

    if (component0 > 0x59c00) {
        q = (uint32_t)(component0 + 0x3ff) / 0x5a000u;
        component0 -= (int32_t)(q * 0x5a000u);
    }
    if (component1 > 0x59c00) {
        q = (uint32_t)(component1 + 0x3ff) / 0x5a000u;
        component1 -= (int32_t)(q * 0x5a000u);
    }
    if (component2 > 0x59c00) {
        q = (uint32_t)(component2 + 0x3ff) / 0x5a000u;
        component2 -= (int32_t)(q * 0x5a000u);
    }
    if (component0 < 0) {
        q = (uint32_t)(0x59fff - component0) / 0x5a000u;
        component0 += (int32_t)(q * 0x5a000u);
    }
    if (component1 < 0) {
        q = (uint32_t)(0x59fff - component1) / 0x5a000u;
        component1 += (int32_t)(q * 0x5a000u);
    }
    if (component2 < 0) {
        q = (uint32_t)(0x59fff - component2) / 0x5a000u;
        component2 += (int32_t)(q * 0x5a000u);
    }

    owner->position_x = (int32_t)g_car_state_base[car_index].position_x;
    owner->position_y = (int32_t)g_car_state_base[car_index].position_y;
    owner->position_z = (int32_t)g_car_state_base[car_index].position_z;
    owner->angle_x = (component0 * 10) / 1024;
    owner->angle_y = (component1 * 10) / 1024;
    owner->angle_z = (component2 * 10) / 1024;

    if (owner->movement_mode != 0) {
        if (ft_scene_move_world_object(owner))
            ft_diag_debug_log("FEL VID LI_MOVEOBJECT TRAN SPRITE\n");
    } else {
        ft_scene_insert_world_spatial_object(owner);
    }

    component0 += delta0;
    component1 += delta1;
    component2 += delta2;
    ++counter;
    if (counter >= limit) {
        ft_scene_remove_world_spatial_object(owner);
        FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0) = 0;
    }
    FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x08) = component0;
    FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x0c) = component1;
    FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x10) = component2;
    FT_TRANSIENT_CAR_SPATIAL_OBJECT_I32(state, 0x20) = counter;
}
