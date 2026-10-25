/* Audit 2026-10-17: reconstructed bodies 0x0043E830-0x0043EAD0 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include "audio/positional_sound.h"

/* Origine : 0x0043E830 StartPositionalSound. */
/* Apply attenuation from the route reference or observed car, optionally using
 * the larger contribution from the second car, then start a sound voice.
 * Parameters: three resource keys, request fields, signed level, float X/Z.
 * Returns: ft_audio_start_sound_voice's handle. is_kept_when_finished of the shared request is left as is.
 */
long ft_sound_start_positional_sound(
    long bank_index, long block_index, long resource_index,
    long loop_count, long level, long playback_rate_hz, long priority_bias,
    float position_x, float position_z)
{
    double delta_x;
    double delta_z;
    double attenuation;
    FtCarStatePartial *car;
    long reference_index;
    long observed_index;

    if (g_dynamic_world_object_distance_gate_value >= 120.0 &&
        ((g_FtRaceModeByOffset55306C == 0 && FT_CARS[0].state_flag_528 == 1) ||
         (g_FtRaceModeByOffset55306C == 1 && FT_CARS[0].state_flag_528 == 1 &&
          FT_CARS[1].state_flag_528 == 1))) {
        /* Course finie : l'auditeur est la caméra de fin de course du circuit. */
        reference_index = g_app_selected_track_index*3 + g_car_sound_reference_variant;
        delta_x = fabs((double)position_x - g_car_sound_track_references[reference_index].x);
        delta_z = fabs((double)position_z - g_car_sound_track_references[reference_index].z);
    } else {
        observed_index = g_app_observed_car_index;
        car = &FT_CARS[observed_index];
        delta_x = fabs((double)position_x - car->pos_00);
        delta_z = fabs((double)position_z - car->pos_10);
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
    if (g_FtRaceModeByOffset55306C == 1 && FT_SECOND_LISTENER_SELECTOR == 0) {
        delta_x = fabs((double)position_x - FT_CARS[1].pos_00);
        delta_z = fabs((double)position_z - FT_CARS[1].pos_10);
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
    FT_SOUND_REQUEST.volume = (long)attenuation;
    FT_SOUND_REQUEST.playback_rate_hz = playback_rate_hz;
    FT_SOUND_REQUEST.priority_bias = priority_bias;
    return ft_audio_start_sound_voice(&FT_SOUND_REQUEST);
}
