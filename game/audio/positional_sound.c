/* Audit 2026-10-17: reconstructed bodies 0x0043E830-0x0043EAD0 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include "game/audio/positional_sound.h"
#include "game/audio/sound_runtime.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/race_session_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/data/global_data_links.h"
#include "game/simulation/active_car_auxiliary_position.h"
#include "game/simulation/active_car_sound_response.h"
#include "game/simulation/dynamic_world_object_insert.h"

/* Origine : 0x0043E830 StartPositionalSound. */
/* Apply attenuation from the route reference or observed car, optionally using
 * the larger contribution from the second car, then start a sound voice.
 * Parameters: three resource keys, request fields, signed level, float X/Z.
 * Returns: ft_audio_start_sound_voice's handle. is_kept_when_finished of the shared request is left as is.
 */
int32_t ft_sound_start_positional_sound(
    int32_t bank_index, int32_t block_index, int32_t resource_index,
    int32_t loop_count, int32_t level, int32_t playback_rate_hz, int32_t priority_bias,
    float position_x, float position_z)
{
    double delta_x;
    double delta_z;
    double attenuation;
    FtSimCar *car;
    int32_t reference_index;
    int32_t observed_index;

    if (g_dynamic_world_object_distance_gate_value >= 120.0 &&
        ((g_race_is_two_players == 0 && FT_CARS[0].has_finished == 1) ||
         (g_race_is_two_players == 1 && FT_CARS[0].has_finished == 1 &&
          FT_CARS[1].has_finished == 1))) {
        /* Course finie : l'auditeur est la caméra de fin de course du circuit. */
        reference_index = g_app_selected_track_index*3 + g_sim_trackside_camera_index;
        delta_x = fabs((double)position_x - g_car_sound_track_references[reference_index].x);
        delta_z = fabs((double)position_z - g_car_sound_track_references[reference_index].z);
    } else {
        observed_index = g_app_observed_car_index;
        car = &FT_CARS[observed_index];
        delta_x = fabs((double)position_x - car->position_x);
        delta_z = fabs((double)position_z - car->position_z);
    }
    if (delta_x != 0.0 || delta_z != 0.0) {
        delta_x *= 0.8;
        delta_z *= 0.8;
    }
    delta_x = delta_x*delta_x;
    delta_x += delta_z*delta_z;
    if (delta_x != 0.0) {
        attenuation = (1500.0 - sqrt(delta_x))*(1.0/1500.0);
    } else {
        attenuation = (1500.0 - delta_x)*(1.0/1500.0);
    }
    if (0.0 > attenuation) {
        attenuation = 0.0;
    }
    if (g_race_is_two_players == 1 && FT_SECOND_LISTENER_SELECTOR == 0) {
        delta_x = fabs((double)position_x - FT_CARS[1].position_x);
        delta_z = fabs((double)position_z - FT_CARS[1].position_z);
        if (delta_x != 0.0 || delta_z != 0.0) {
            delta_x *= 0.8;
            delta_z *= 0.8;
        }
        delta_x = delta_x*delta_x;
        delta_x += delta_z*delta_z;
        if (delta_x != 0.0) {
            delta_x = (1500.0 - sqrt(delta_x))*(1.0/1500.0);
        } else {
            delta_x = (1500.0 - delta_x)*(1.0/1500.0);
        }
        /* The second contribution is not clamped before this comparison. */
        if (attenuation < delta_x) {
            attenuation = delta_x;
        }
    }
    /* Reuse this local so MSVC schedules FILD before the request stores. */
    attenuation *= (double)level;
    FT_SOUND_REQUEST.bank_index = bank_index;
    FT_SOUND_REQUEST.block_index = block_index;
    FT_SOUND_REQUEST.resource_index = resource_index;
    FT_SOUND_REQUEST.loop_count = loop_count;
    FT_SOUND_REQUEST.volume = (int32_t)attenuation;
    FT_SOUND_REQUEST.playback_rate_hz = playback_rate_hz;
    FT_SOUND_REQUEST.priority_bias = priority_bias;
    return ft_audio_start_sound_voice(&FT_SOUND_REQUEST);
}
