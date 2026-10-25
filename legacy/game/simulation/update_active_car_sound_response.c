/*
 * ft_sim_update_active_car_sound_response (0x004450C0): an original source file of its own.
 * Boundary with the previous file (emit_car_dynamic_particle_effects): 10.0 at
 * 0x0047ACA8 and 0x0047ABF8; 0.01 at 0x0047ACB8 and 0x0047AC30.
 * Boundary with the next file (update_car_looping_sound_voices): 120.0 at 0x0047AC88 and
 * 0x0047ACC0; 0.8 at 0x0047AC90 and 0x0047ACD0; 1500.0 at 0x0047AC98 and 0x0047ACD8.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "simulation/update_active_car_sound_response.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* active car sound response */


/* Origine : 0x004450C0 UpdateActiveCarSoundResponse. */
void ft_sim_update_active_car_sound_response(void)
{
    FtCarSoundStatePartial *active_car;
    FtCarSoundStatePartial *reference_car;
    long track_offset;
    FtActiveSoundVoicePartial *voice;
    long component_a;
    long component_b;
    long squared_distance;
    long distance_response;
    long alternate_response;
    long response_value;
    /* Local order preserves EBX route and the original CMP operand order. */
    long sound_index;
    long route;
    long attenuation;
    FtCarSoundStatePartial *gate_cars;

    active_car = &FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CARS[FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_ACTIVE_INDEX];
    if (active_car->state_flag_354 != 0 ||
            active_car->state_flag_358 != 0 ||
            active_car->state_flag_35c != 0 ||
            active_car->state_flag_270 != 0) {
        goto disabled;
    }

    /* Literal keeps FLD state / FCOMP threshold; its pool bytes match 0x0047AC88. */
    if (FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_DISTANCE_STATE >= 120.0) {
        if (FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_RACE_MODE == 0 &&
                FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CARS[0].state_flag_528 == 1) {
            goto track_gate;
        }
        if (FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_RACE_MODE == 1) {
            gate_cars = FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CARS;
            /* This pair shares one base load in the original. */
            if (gate_cars[0].state_flag_528 == 1 &&
                    gate_cars[1].state_flag_528 == 1) {
                goto track_gate;
            }
        }
    }
    goto observed_distance;
track_gate:
    if (FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_REFERENCE_VARIANT == 3 ||
            FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CARS[0].state_flag_604 == 1) {
        goto observed_distance;
    }
    {
        /* Retain the byte offset across FTOL, rather than the full pointer. */
        track_offset = (FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_SELECTED_TRACK * 3 +
            FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_REFERENCE_VARIANT) * sizeof(FtCarSoundReferencePartial);
        component_a = (long)fabs(active_car->position_00 -
            (double)*(float *)((unsigned char *)FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_TRACK_REFERENCES + track_offset));
        component_b = (long)fabs(active_car->position_10 -
            (double)*(float *)((unsigned char *)FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_TRACK_REFERENCES + track_offset + 8));
        goto distance_ready;
    }
observed_distance:
    {
        reference_car = &FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CARS[FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_OBSERVED_INDEX];
        component_a = (long)fabs(active_car->position_00 -
            reference_car->position_00);
        component_b = (long)fabs(active_car->position_10 -
            reference_car->position_10);
    }

distance_ready:
    if (component_a != 0 || component_b != 0) {
        component_a = (long)((double)component_a *
            0.8);
        component_b = (long)((double)component_b *
            0.8);
    }
    /* Separate products reproduce the original IMUL scheduling. */
    component_a *= component_a;
    component_b *= component_b;
    squared_distance = component_a + component_b;
    if (squared_distance != 0) {
        distance_response = (long)((1500.0 -
            sqrt((double)squared_distance)) *
            0.0006666666666666666);
    } else {
        distance_response = (1500 - squared_distance) / 1500;
    }
    if (distance_response < 0) {
        distance_response = 0;
    }

    if (FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_RACE_MODE == 1 && FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_TRACK_FLAG == 0) {
        component_a = (long)fabs(active_car->position_00 -
            FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CARS[1].position_00);
        squared_distance = component_a * component_a * 2;
        if (squared_distance != 0) {
            alternate_response = (long)((1500.0 -
                sqrt((double)squared_distance)) *
                0.0006666666666666666);
        } else {
            alternate_response = (1500 - squared_distance) / 1500;
        }
        if (distance_response < alternate_response) {
            distance_response = alternate_response;
        }
    }

    route = (long)fmod((double)active_car->route_selector_158,
        10.0);
    if (route == 9) {
        route = 4;
    }
    response_value = (long)(
        (double)FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_ROUTE_VALUES[route] +
        active_car->response_118 * 100.0);
    attenuation = (long)((double)(
        distance_response * FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_ROUTE_VALUES[route]) *
        active_car->response_118 * 0.01);
    if (attenuation > 0x10000) {
        attenuation = 0x10000;
    }

    for (sound_index = 0; sound_index < FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_HANDLE_COUNT;
            ++sound_index) {
        voice = ft_audio_resolve_sound_voice_handle(FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CARS[FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_ACTIVE_INDEX].sound_handles_978[sound_index]);
        if (voice != 0) {
            voice->field_10 = (unsigned long)response_value;
            voice->field_0c = (unsigned long)attenuation;
            if (route != sound_index) {
                voice->field_0c = 0;
            }
        }
    }
    return;
disabled:
    for (sound_index = 0; sound_index < FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_HANDLE_COUNT;
            ++sound_index) {
        voice = ft_audio_resolve_sound_voice_handle(FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_CARS[FT_ACTIVE_CAR_SOUND_RESPONSE_CAR_SOUND_ACTIVE_INDEX].sound_handles_978[sound_index]);
        if (voice != 0) {
            voice->field_10 = 1000;
            voice->field_0c = 0;
        }
    }
    return;
}
