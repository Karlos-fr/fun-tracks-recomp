/* ft_sim_update_world_object_sound_voices (0x0042AA00). Original file: pool
 * 0x00479F30-0x00479F67. Its own 0.0 (0x00479F50, between 1.0 and 0.75) is a
 * second copy of the 0.0 of ft_sim_update_collision_object (0x00479EB8): MSVC 4.2 keeps
 * one copy of a constant per file, so the two routines were separate files.
 */
#include "game/simulation/update_world_object_sound_voices.h"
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

/* Origine : 0x0042AA00 UpdateWorldObjectSoundVoices. */
/*
 * Updates attenuation on world-object sound voices from their current position
 * relative to either track reference points or the observed car.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_sim_update_world_object_sound_voices(void)
{
    int32_t sound_handle;
    FtAudioVoice *voice;
    int32_t object_index;
    int32_t object_table_offset;
    int32_t object_id;
    FtWorldObjectSoundPosition *position;
    int32_t component_x;
    int32_t component_z;
    int32_t squared_distance;
    double attenuation;
    double secondary_attenuation;
    double scaled_attenuation;
    int32_t reference_byte_offset;
    int32_t observed_index;
    uint8_t *car_base;

    object_index = 0;
    if (FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_SOUND_COUNT <= 0) {
        return;
    }

    object_table_offset = 0;
    do {
        sound_handle = *(int32_t *)((unsigned char *)(uintptr_t)FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_SOUND_TABLE +
            object_table_offset + 4);
        voice = ft_audio_resolve_sound_voice_handle(sound_handle);

        if (FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_SOUND_REQUIRE_SEQUENCE == 0) {
            object_id = *(int32_t *)((unsigned char *)(uintptr_t)FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_SOUND_TABLE +
                object_table_offset);
            if (((int32_t *)(uintptr_t)FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_SOUND_SEQUENCE_TABLE)
                    [object_id] != -1) {
                goto next_object;
            }
        }

        /* Literal120 emits the original FLD gate / FCOMP constant sequence. */
        if (FT_WORLD_OBJECT_SOUND_VOICES_DISTANCE_GATE_VALUE < 120.0) {
            goto use_observed_car;
        }

        if (FT_WORLD_OBJECT_SOUND_VOICES_RACE_MODE == 0) {
            if (*(int32_t *)(uintptr_t)(((uint8_t *)FT_WORLD_OBJECT_SOUND_VOICES_CAR_STATE_BASE) +
                    FT_WORLD_OBJECT_SOUND_VOICES_CAR_STATE_FLAG_OFFSET) == 1) {
                goto use_track_reference;
            }
        }

        if (FT_WORLD_OBJECT_SOUND_VOICES_RACE_MODE != 1) {
            goto use_observed_car;
        }
        if (*(int32_t *)(uintptr_t)(((uint8_t *)FT_WORLD_OBJECT_SOUND_VOICES_CAR_STATE_BASE) +
                FT_WORLD_OBJECT_SOUND_VOICES_CAR_STATE_FLAG_OFFSET) != 1) {
            goto use_observed_car;
        }
        if (*(int32_t *)(uintptr_t)(((uint8_t *)FT_WORLD_OBJECT_SOUND_VOICES_CAR_STATE_BASE) + FT_WORLD_OBJECT_SOUND_VOICES_CAR_STATE_STRIDE +
                FT_WORLD_OBJECT_SOUND_VOICES_CAR_STATE_FLAG_OFFSET) != 1) {
            goto use_observed_car;
        }
use_track_reference:
        /* The variant bound applies to both race modes in the original. */
        if (FT_WORLD_OBJECT_SOUND_VOICES_ROUTE_REFERENCE_VARIANT >= 3) {
            goto use_observed_car;
        }
        object_id = *(int32_t *)((unsigned char *)(uintptr_t)FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_SOUND_TABLE +
            object_table_offset);
        position = (FtWorldObjectSoundPosition *)(uintptr_t)
            (((uint8_t *)FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_POSITION_BASE) +
                object_id * FT_WORLD_OBJECT_SOUND_VOICES_ANIMATED_OBJECT_TRANSFORM_STRIDE);
        /* Each track-reference record occupies twenty bytes. */
        reference_byte_offset =
            (FT_WORLD_OBJECT_SOUND_VOICES_SELECTED_TRACK_INDEX * 3 + FT_WORLD_OBJECT_SOUND_VOICES_ROUTE_REFERENCE_VARIANT) * 20;
        component_x = (int32_t)fabs((double)position->position_x -
            (double)*(float *)((unsigned char *)FT_WORLD_OBJECT_SOUND_VOICES_TRACK_REFERENCE_TABLE + reference_byte_offset));
        component_z = (int32_t)fabs((double)position->position_z -
            (double)*(float *)((unsigned char *)FT_WORLD_OBJECT_SOUND_VOICES_TRACK_REFERENCE_TABLE + reference_byte_offset + 8));
        goto compute_attenuation;

use_observed_car:
        object_id = *(int32_t *)((unsigned char *)(uintptr_t)FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_SOUND_TABLE +
            object_table_offset);
        position = (FtWorldObjectSoundPosition *)(uintptr_t)
            (((uint8_t *)FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_POSITION_BASE) +
                object_id * FT_WORLD_OBJECT_SOUND_VOICES_ANIMATED_OBJECT_TRANSFORM_STRIDE);
        observed_index = FT_WORLD_OBJECT_SOUND_VOICES_OBSERVED_CAR_INDEX;
        car_base = ((uint8_t *)FT_WORLD_OBJECT_SOUND_VOICES_CAR_STATE_BASE) + (((observed_index << 8) +
            observed_index) * 18 + observed_index) * 4;
        component_x = (int32_t)fabs((double)position->position_x -
            FT_WORLD_OBJECT_SOUND_VOICES_DOUBLE_AT(car_base));
        component_z = (int32_t)fabs((double)position->position_z -
            FT_WORLD_OBJECT_SOUND_VOICES_DOUBLE_AT(car_base + 16));

compute_attenuation:
        squared_distance = component_x * component_x +
            component_z * component_z;
        if (squared_distance != 0) {
            attenuation = (1500.0 -
                sqrt((double)squared_distance)) *
                0.0006666666666666666;
        } else {
            attenuation = 1.0;
        }

        if (attenuation < 0.0) {
            attenuation = 0.0;
        }

        if (FT_WORLD_OBJECT_SOUND_VOICES_RACE_MODE == 1) {
            object_id = *(int32_t *)((unsigned char *)(uintptr_t)FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_SOUND_TABLE +
                object_table_offset);
            position = (FtWorldObjectSoundPosition *)(uintptr_t)
                (((uint8_t *)FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_POSITION_BASE) +
                    object_id * FT_WORLD_OBJECT_SOUND_VOICES_ANIMATED_OBJECT_TRANSFORM_STRIDE);
            component_x = (int32_t)fabs((double)position->position_x -
                FT_WORLD_OBJECT_SOUND_VOICES_DOUBLE_AT(((uint8_t *)FT_WORLD_OBJECT_SOUND_VOICES_CAR_STATE_BASE) + FT_WORLD_OBJECT_SOUND_VOICES_CAR_STATE_STRIDE));
            component_z = (int32_t)fabs((double)position->position_z -
                FT_WORLD_OBJECT_SOUND_VOICES_DOUBLE_AT(((uint8_t *)FT_WORLD_OBJECT_SOUND_VOICES_CAR_STATE_BASE) + FT_WORLD_OBJECT_SOUND_VOICES_CAR_STATE_STRIDE + 16));
            squared_distance = component_x * component_x +
                component_z * component_z;
            if (squared_distance != 0) {
                secondary_attenuation = (1500.0 -
                    sqrt((double)squared_distance)) *
                    0.0006666666666666666;
            } else {
                secondary_attenuation = 1.0;
            }

            /* Reuse the gain temporary for a fresh primary snapshot. This
             * retains FLD primary / FCOMP secondary and the unordered branch. */
            scaled_attenuation = *(double *)&attenuation;
            if (!(scaled_attenuation >= secondary_attenuation)) {
                attenuation = secondary_attenuation;
            }
        }

        if (voice != 0) {
            /* Keep the two multiplies separate to retain their original order. */
            scaled_attenuation = attenuation * 0.75;
            voice->volume = (uint32_t)(int32_t)(scaled_attenuation * 65536.0);
            if (object_table_offset < 16 && FT_WORLD_OBJECT_SOUND_VOICES_SELECTED_TRACK_INDEX == 4) {
                voice->volume = (uint32_t)(int32_t)(
                    attenuation * 65536.0);
            }
        }

next_object:
        object_table_offset += 8;
        ++object_index;
    } while (object_index < FT_WORLD_OBJECT_SOUND_VOICES_WORLD_OBJECT_SOUND_COUNT);
}
