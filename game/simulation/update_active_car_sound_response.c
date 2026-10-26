/*
 * ft_sim_update_active_car_sound_response (0x004450C0): an original source file of its own.
 * Boundary with the previous file (emit_car_dynamic_particle_effects): 10.0 at
 * 0x0047ACA8 and 0x0047ABF8; 0.01 at 0x0047ACB8 and 0x0047AC30.
 * Boundary with the next file (update_car_looping_sound_voices): 120.0 at 0x0047AC88 and
 * 0x0047ACC0; 0.8 at 0x0047AC90 and 0x0047ACD0; 1500.0 at 0x0047AC98 and 0x0047ACD8.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "game/simulation/update_active_car_sound_response.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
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

/* active car sound response */


/* Origine : 0x004450C0 UpdateActiveCarSoundResponse. */
void ft_sim_update_active_car_sound_response(void)
{
    FtSimCar *active_car;
    FtSimCar *reference_car;
    int32_t track_offset;
    FtAudioVoice *voice;
    int32_t component_a;
    int32_t component_b;
    int32_t squared_distance;
    int32_t distance_response;
    int32_t alternate_response;
    int32_t response_value;
    /* Local order preserves EBX route and the original CMP operand order. */
    int32_t sound_index;
    int32_t route;
    int32_t route_value;
    int32_t attenuation;
    FtSimCar *gate_cars;

    active_car = &FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CARS[FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_ACTIVE_INDEX];
    if (active_car->is_recovering_fall != 0 ||
            active_car->is_recovering_crash != 0 ||
            active_car->is_recovering_drowned != 0 ||
            active_car->is_airborne != 0) {
        goto disabled;
    }

    /* Literal keeps FLD state / FCOMP threshold; its pool bytes match 0x0047AC88. */
    if (FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_DISTANCE_STATE >= 120.0) {
        if (FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_RACE_MODE == 0 &&
                FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CARS[0].has_finished == 1) {
            goto track_gate;
        }
        if (FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_RACE_MODE == 1) {
            gate_cars = FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CARS;
            /* This pair shares one base load in the original. */
            if (gate_cars[0].has_finished == 1 &&
                    gate_cars[1].has_finished == 1) {
                goto track_gate;
            }
        }
    }
    goto observed_distance;
track_gate:
    if (FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_REFERENCE_VARIANT == 3 ||
            FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CARS[0].is_qualified == 1) {
        goto observed_distance;
    }
    {
        /* Retain the byte offset across FTOL, rather than the full pointer. */
        track_offset = (FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_SELECTED_TRACK * 3 +
            FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_REFERENCE_VARIANT) * sizeof(FtSimTrackCamera);
        component_a = (int32_t)fabs(active_car->position_x -
            (double)*(float *)((unsigned char *)FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_TRACK_REFERENCES + track_offset));
        component_b = (int32_t)fabs(active_car->position_z -
            (double)*(float *)((unsigned char *)FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_TRACK_REFERENCES + track_offset + 8));
        goto distance_ready;
    }
observed_distance:
    {
        reference_car = &FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CARS[FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_OBSERVED_INDEX];
        component_a = (int32_t)fabs(active_car->position_x -
            reference_car->position_x);
        component_b = (int32_t)fabs(active_car->position_z -
            reference_car->position_z);
    }

distance_ready:
    if (component_a != 0 || component_b != 0) {
        component_a = (int32_t)((double)component_a *
            0.8);
        component_b = (int32_t)((double)component_b *
            0.8);
    }
    /* Separate products reproduce the original IMUL scheduling. */
    component_a *= component_a;
    component_b *= component_b;
    squared_distance = component_a + component_b;
    if (squared_distance != 0) {
        distance_response = (int32_t)((1500.0 -
            sqrt((double)squared_distance)) *
            0.0006666666666666666);
    } else {
        distance_response = (1500 - squared_distance) / 1500;
    }
    if (distance_response < 0) {
        distance_response = 0;
    }

    if (FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_RACE_MODE == 1 && FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_TRACK_FLAG == 0) {
        component_a = (int32_t)fabs(active_car->position_x -
            FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CARS[1].position_x);
        squared_distance = component_a * component_a * 2;
        if (squared_distance != 0) {
            alternate_response = (int32_t)((1500.0 -
                sqrt((double)squared_distance)) *
                0.0006666666666666666);
        } else {
            alternate_response = (1500 - squared_distance) / 1500;
        }
        if (distance_response < alternate_response) {
            distance_response = alternate_response;
        }
    }

    route = (int32_t)fmod((double)active_car->wheel_surface_codes[2],
        10.0);
    if (route == 9) {
        route = 4;
    }
    /* Code de surface négatif (-1 sans sol) : l'original lit les mots qui précèdent la table, la
     * fin de la configuration des effets (ft_app_read_car_table_block). */
    if (route >= 0) {
        route_value = FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_ROUTE_VALUES[route];
    } else {
        ft_app_read_car_table_block(0x200 + route * 4, &route_value, sizeof(route_value));
    }
    response_value = (int32_t)(
        (double)route_value +
        active_car->speed_kmh * 100.0);
    attenuation = (int32_t)((double)(
        distance_response * route_value) *
        active_car->speed_kmh * 0.01);
    if (attenuation > 0x10000) {
        attenuation = 0x10000;
    }

    for (sound_index = 0; sound_index < FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_HANDLE_COUNT;
            ++sound_index) {
        voice = ft_audio_resolve_sound_voice_handle(FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CARS[FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_ACTIVE_INDEX].response_sound_handles[sound_index]);
        if (voice != 0) {
            voice->playback_rate_hz = (uint32_t)response_value;
            voice->volume = (uint32_t)attenuation;
            if (route != sound_index) {
                voice->volume = 0;
            }
        }
    }
    return;
disabled:
    for (sound_index = 0; sound_index < FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_HANDLE_COUNT;
            ++sound_index) {
        voice = ft_audio_resolve_sound_voice_handle(FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CARS[FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_ACTIVE_INDEX].response_sound_handles[sound_index]);
        if (voice != 0) {
            voice->playback_rate_hz = 1000;
            voice->volume = 0;
        }
    }
    return;
}
