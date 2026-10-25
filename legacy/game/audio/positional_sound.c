/* Audit 2026-10-17: reconstructed bodies 0x0043E830-0x0043EAD0 inclusive; 1 physical run(s).
 * Original object boundary remains unproven; see reconstruction/reports/UNIT_AUDIT.md. */
#include "audio/positional_sound.h"

/* Origine : 0x0043E830 StartPositionalSound. */
/* Apply attenuation from the route reference or observed car, optionally using
 * the larger contribution from the second car, then start a sound voice.
 * Parameters: three resource keys, request fields, signed level, float X/Z.
 * Returns: ft_audio_start_sound_voice's handle. Request field1C is retained.
 */
long ft_sound_start_positional_sound(
    long lookup_key_00, long lookup_key_04, long lookup_key_08,
    long field_0c, long level, long field_14, long field_18,
    float position_x, float position_z)
{
    double delta_x;
    double delta_z;
    double attenuation;
    FtSimCar *car;
    long reference_index;
    long observed_index;

    if (g_dynamic_world_object_distance_gate_value >= 120.0 &&
        ((g_FtRaceModeByOffset55306C == 0 && FT_CARS[0].has_finished == 1) ||
         (g_FtRaceModeByOffset55306C == 1 && FT_CARS[0].has_finished == 1 &&
          FT_CARS[1].has_finished == 1))) {
        /* A byte offset preserves the original address calculation. */
        reference_index = (g_app_selected_track_index*3 + g_car_sound_reference_variant)*20;
        delta_x = fabs((double)position_x - *(float *)((unsigned char *)g_car_sound_track_references + reference_index));
        delta_z = fabs((double)position_z - *(float *)((unsigned char *)g_car_sound_track_references + reference_index + 8));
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
    if (g_FtRaceModeByOffset55306C == 1 && FT_SECOND_LISTENER_SELECTOR == 0) {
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
    FT_SOUND_REQUEST.lookup_key_00 = lookup_key_00;
    FT_SOUND_REQUEST.lookup_key_04 = lookup_key_04;
    FT_SOUND_REQUEST.lookup_key_08 = lookup_key_08;
    FT_SOUND_REQUEST.field_0c = field_0c;
    FT_SOUND_REQUEST.attenuated_field_10 = (long)attenuation;
    FT_SOUND_REQUEST.field_14 = field_14;
    FT_SOUND_REQUEST.field_18 = field_18;
    return ft_audio_start_sound_voice(&FT_SOUND_REQUEST);
}
