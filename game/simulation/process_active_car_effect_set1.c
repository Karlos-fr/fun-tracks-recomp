/* ft_sim_process_active_car_effect_set1 (0x004333E0). Original file: pool
 * 0x0047A380-0x0047A3BF; ft_sim_process_active_car_effect_set2 repeats 1024 (0x0047A3A0
 * here, 0x0047A3C8 there).
 */
#include "game/simulation/process_active_car_effect_set1.h"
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

/* Origine : 0x004333E0 ProcessActiveCarEffectSet1. */
/*
 * Emits two dynamic type-8 effects from one of four active-car effect slots.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_sim_process_active_car_effect_set1(void)
{
    /* Keep the participant byte offset separate from the table offset.
     * Together with direct command access, this preserves the EBP address
     * chain in the emission loop under MSVC 4.2. */
    int participant_offset;
    int table_index;
    int emit_count;
    int32_t slot_state;
    /* Shorter final-block input lifetimes recover its x87 form. */
    double local_x;
    int32_t last_z;
    int slot_index;
    double local_z;
    double scaled_z_velocity;
    double heading_sin;
    double heading_cos;
    double offset_x;
    double offset_z;
    int vertical_base;
    /* Keep random X in slot 0x10 and scaled X in slot 0x2C. */
    double scaled_y_velocity;
    double random_z;
    int last_x;
    double scaled_x_velocity;
    double random_x;
    /* Declaration position recovers the emission allocation. */
    FtSimCar *car;

    car = &FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_CARS[g_app_active_race_participant_index];
    /* AH,0x41 rejects equality, less-than and unordered. */
    if (!(car->speed_kmh > 5.0)) {
        return;
    }
    if (car->is_airborne != 0) {
        return;
    }

    slot_index = 0;

slot_loop:
    car = &FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_CARS[g_app_active_race_participant_index];
    car->is_surface_sound_playing = 0;

    car = &FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_CARS[g_app_active_race_participant_index];
    slot_state = car->wheel_surface_codes[0];
    if (slot_state == 6 || slot_state == 16 || slot_state == 26 ||
            FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_GLOBAL_EFFECT_GATE == 1) {
        if (slot_index == 0) {
            heading_cos = cos(car->heading_rad);
            /* Participant stride is 19 words; table_index is a byte offset. */
            table_index = FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_RACE_PARTICIPANT_INDEX_TABLE[
                g_app_active_race_participant_index * 19] * 16;
            local_z = *(int32_t *)((unsigned char *)FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_LOCAL_Z_TABLE + table_index + 12);
            heading_sin = sin(car->heading_rad);
            local_x = *(int32_t *)((unsigned char *)FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_LOCAL_X_TABLE + table_index + 12);
            offset_x = heading_cos * (double)local_z -
                heading_sin * (double)local_x;
            offset_z = heading_sin * (double)local_z +
                heading_cos * (double)local_x;
            car->is_surface_sound_playing = 1;
        }
    }

    car = &FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_CARS[g_app_active_race_participant_index];
    slot_state = car->wheel_surface_codes[1];
    if (slot_state == 6 || slot_state == 16 || slot_state == 26 ||
            FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_GLOBAL_EFFECT_GATE == 1) {
        if (slot_index == 1) {
            heading_cos = cos(car->heading_rad);
            /* Participant stride is 19 words; table_index is a byte offset. */
            table_index = FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_RACE_PARTICIPANT_INDEX_TABLE[
                g_app_active_race_participant_index * 19] * 16;
            local_z = *(int32_t *)((unsigned char *)FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_LOCAL_Z_TABLE + table_index + 8);
            heading_sin = sin(car->heading_rad);
            local_x = *(int32_t *)((unsigned char *)FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_LOCAL_X_TABLE + table_index + 8);
            offset_x = heading_cos * (double)local_z -
                heading_sin * (double)local_x;
            offset_z = heading_sin * (double)local_z +
                heading_cos * (double)local_x;
            car->is_surface_sound_playing = 1;
        }
    }

    car = &FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_CARS[g_app_active_race_participant_index];
    slot_state = car->wheel_surface_codes[2];
    if (slot_state == 6 || slot_state == 16 || slot_state == 26 ||
            FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_GLOBAL_EFFECT_GATE == 1) {
        if (slot_index == 2) {
            heading_cos = cos(car->heading_rad);
            /* Participant stride is 19 words; table_index is a byte offset. */
            table_index = FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_RACE_PARTICIPANT_INDEX_TABLE[
                g_app_active_race_participant_index * 19] * 16;
            local_z = *(int32_t *)((unsigned char *)FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_LOCAL_Z_TABLE + table_index + 4);
            heading_sin = sin(car->heading_rad);
            local_x = *(int32_t *)((unsigned char *)FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_LOCAL_X_TABLE + table_index + 4);
            offset_x = heading_cos * (double)local_z -
                heading_sin * (double)local_x;
            offset_z = heading_sin * (double)local_z +
                heading_cos * (double)local_x;
            car->is_surface_sound_playing = 1;
        }
    }

    car = &FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_CARS[g_app_active_race_participant_index];
    slot_state = car->wheel_surface_codes[3];
    if (slot_state == 6 || slot_state == 16 || slot_state == 26 ||
            FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_GLOBAL_EFFECT_GATE == 1) {
        if (slot_index == 3) {
            heading_cos = cos(car->heading_rad);
            /* Participant stride is 19 words; table_index is a byte offset. */
            table_index = FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_RACE_PARTICIPANT_INDEX_TABLE[
                g_app_active_race_participant_index * 19] * 16;
            last_z = *(int32_t *)((unsigned char *)FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_LOCAL_Z_TABLE + table_index);
            last_x = *(int32_t *)((unsigned char *)FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_LOCAL_X_TABLE + table_index);
            heading_sin = sin(car->heading_rad);
            offset_x = heading_cos * (double)last_z;
            offset_x -= heading_sin * (double)last_x;
            heading_cos *= (double)last_x;
            heading_sin *= (double)last_z;
            offset_z = heading_sin + heading_cos;
            car->is_surface_sound_playing = 1;
        }
    }

    car = &FT_PROCESS_ACTIVE_CAR_EFFECT_SET1_CARS[g_app_active_race_participant_index];
    if (car->is_surface_sound_playing == 1) {
        scaled_x_velocity = car->velocity_x * 0.2857142857142857;
        scaled_y_velocity = (*(double *)&car->speed_kmh) * 0.06666666666666667;
        scaled_y_velocity += 1.0;
        scaled_z_velocity = (*(double *)&car->velocity_z) * 0.2857142857142857;
        vertical_base = (int32_t)(scaled_y_velocity * 1024.0);
        emit_count = 2;

emit_loop:
        random_x = (double)ft_math_draw_random_unit() *
            4.0 - 2.0;
        random_z = (double)ft_math_draw_random_unit() *
            4.0 - 2.0;
        /* Capture the byte offset before publishing the command type. */
        participant_offset = g_app_active_race_participant_index * sizeof(FtSimCar);
        g_sim_dynamic_effect_request.words[0] = 8;
        car = (FtSimCar *)((unsigned char *)g_car_state_base + participant_offset);
        g_sim_dynamic_effect_request.words[1] = (int32_t)((car->position_x + offset_x) *
            1024.0);
        g_sim_dynamic_effect_request.words[2] = (int32_t)(car->position_y * 1024.0);
        g_sim_dynamic_effect_request.words[3] = (int32_t)((car->position_z + offset_z) *
            1024.0);
        g_sim_dynamic_effect_request.words[4] = (int32_t)((random_x + scaled_x_velocity) *
            1024.0);
        g_sim_dynamic_effect_request.words[5] = vertical_base;
        g_sim_dynamic_effect_request.words[6] = (int32_t)((random_z + scaled_z_velocity) *
            1024.0);
        g_sim_dynamic_effect_request.words[12] = 0;
        g_sim_dynamic_effect_request.words[13] = 0;
        g_sim_dynamic_effect_request.words[14] = 0;
        g_sim_dynamic_effect_request.words[7] = 983;
        g_sim_dynamic_effect_request.words[8] = -153;
        g_sim_dynamic_effect_request.words[9] = 125952;
        g_sim_dynamic_effect_request.words[10] = -32;
        g_sim_dynamic_effect_request.words[11] = 1;
        g_sim_dynamic_effect_request.words[15] = (int32_t)((double)ft_math_draw_random_unit() *
            100.0);
        g_sim_dynamic_effect_request.words[16] = (int32_t)((double)ft_math_draw_random_unit() *
            100.0);
        g_sim_dynamic_effect_request.words[17] = (int32_t)((double)ft_math_draw_random_unit() *
            100.0);
        g_sim_dynamic_effect_request.words[18] = 0;
        g_sim_dynamic_effect_request.words[19] = 60;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
        --emit_count;
        if (emit_count != 0) {
            goto emit_loop;
        }
    }

    ++slot_index;
    if (slot_index < 4) {
        goto slot_loop;
    }
}
