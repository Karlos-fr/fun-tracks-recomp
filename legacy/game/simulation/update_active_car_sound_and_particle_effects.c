/*
 * ft_sim_update_active_car_control_intensity_state, UpdateActiveCarSoundAndParticleEffects: one
 * original source file (0x00442E90, 0x00442FE0).
 * Boundary with the previous file (integrate_active_car_dynamics): 0.4 at 0x0047AAB8 and
 * 0x0047AA30; -1.0 at 0x0047AAC0 and 0x0047AA90; 2.0 at 0x0047AAC8 and 0x0047AA48.
 * Boundary with the next file (emit_active_car_sound_and_particle_burst): 2.0 at
 * 0x0047AAC8 and 0x0047AB20; 20.0 at 0x0047AAE0 and 0x0047AB28.
 * No duplicated constant between ft_sim_update_active_car_control_intensity_state and
 * UpdateActiveCarSoundAndParticleEffects: kept together.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "simulation/update_active_car_sound_and_particle_effects.h"
#include "reconstruction/global_data_links.h"
#include "simulation/emit_active_car_sound_and_particle_burst.h"
#include "simulation/emit_active_car_particle_effects.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* update active car control intensity */

/* Origine : 0x00442E90 UpdateActiveCarControlIntensityState. */
/* Applies the caller's intensity to the active car's control flags. */
void ft_sim_update_active_car_control_intensity_state(long intensity)
{
    unsigned char *car;
    car = FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_CAR;
    if (FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_LONG(car, 0x528) == 1 && FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_LONG(car, 0x604) == 0) {
        /* C0 also accepts an unordered comparison in the original. */
        if (!((g_sim_active_car_count - FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_LONG(car, 0x3a0)) *
              0.4 + FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_DOUBLE(car, 0x3a4) >=
              g_race_elapsed_seconds))
            intensity = 100;
    }
    if (intensity > 50)
        FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_LONG(FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_MOTION, 0xd4) = 1;
    else
        FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_LONG(FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_MOTION, 0xd4) = 0;
    /* The literal keeps FLD time / FCOMP threshold; extern reverses them. */
    if (g_race_start_countdown_time > -1.0)
        FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_LONG(FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_MOTION, 0xd4) = 1;
    if (intensity > 80 && FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_DOUBLE(FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_MOTION, 0x98) > 2.0)
        FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_LONG(FT_UPDATE_ACTIVE_CAR_CONTROL_INTENSITY_CONTROL_CAR, 0x2f8) = 10;
}

/* active car sound and particles */
/* Active-car sound requests and temporary motion effects.
 */

// FUNCTION: FUNWIN 0x00442FE0
/* Updates sound handles, temporary motion values and particle emission.
 * Literal constants retain the original operands; the merged pool is compared memberwise.
 * Parameters: none. Returns: nothing.
 */
void UpdateActiveCarSoundAndParticleEffects(void)
{
    unsigned char *car;
    unsigned char *motion;
    unsigned char *participant;
    unsigned char *voice;
    double *field;
    long handle;
    long mode;
    float extra;

    if (FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_LONG(FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_CAR,0x550) == 1) {
        ft_sim_emit_active_car_sound_and_particle_burst();
        handle = FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_LONG(FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_CAR,0x544);
        if (handle != 0) {
            voice = (unsigned char *)ft_audio_resolve_sound_voice_handle(handle);
            if (voice != 0)
                FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_LONG(voice,0x10) = 0;
        }
        car = FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_CAR;
        FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_LONG(car,0x544) = ft_sound_start_positional_sound(0,3,0,0,40960,22000,0,
            (float)(long)FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(car,0x48),
            (float)(long)FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(car,0x50));
        FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_LONG(FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_CAR,0x550) = 0;
    }
    car = FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_CAR;
    mode = FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_LONG(car,0x53c);
    if (mode != 0) {
        FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(car,0x534) -= 2.5;
        field = &FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_CAR,0x534);
        /* Original compares zero with the field; unordered skips clearing. */
        if (0.0 >= *field) {
            *field = 0.0;
            FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_LONG(FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_CAR,0x53c) = 0;
            FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_LONG(FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_CAR,0x54c) = 0;
        }
        motion = FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_MOTION;
        extra = (float)((20.0 - FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(motion,0x98)) * 10000.0);
        if (!(extra >= 0.0f))
            extra = 0.0f;
        car = FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_CAR;
        if (FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_LONG(car,0x53c) == 1) {
            participant = FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_PARTICIPANT;
            if (FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_LONG(participant,4) != 1)
                FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(motion,0xd8) =
                    g_sim_computer_car_effect_coefficient_by_model[FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_LONG(participant,0)] *
                    FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(car,0x534) + FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(motion,0xd8) + extra;
            else {
                /* Original advances the captured pointer before FADD/FSTP. */
                motion += 0xd8;
                FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(motion,0) =
                    g_sim_player_car_effect_coefficient * FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(car,0x534) + FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(motion,0) + extra;
            }
        } else if (FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_LONG(car,0x53c) == 2) {
            motion += 0xd8;
            FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(motion,0) = FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(car,0x534) * 20000.0 + FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(motion,0) + extra;
            field = &FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_MOTION,0x78);
            car = FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_CAR;
            *field += cos(FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(car,0xf8)) * FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(car,0x534) * 0.01;
            field = &FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_MOTION,0x80);
            car = FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_CAR;
            *field += sin(FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(car,0xf8)) * FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(car,0x534) * 0.01;
        }
    } else {
        field = &FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(car,0x534);
        if (!(*field >= 100.0) && mode == 0) {
            participant = FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_PARTICIPANT;
            *field += *(const double *)(const void *)(((uint8_t *)&g_sim_car_effect_rate_by_model[0]) + FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_LONG(participant,0) * 8);
        } else if (*field > 100.0) {
            if (g_app_active_race_participant_index == 0 ||
                (g_race_is_two_players == 1 && g_app_active_race_participant_index == 1)) {
                FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_LONG(car,0x544) = ft_sound_start_positional_sound(0,3,2,0,65536,22000,0,
                    (float)(long)FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(car,0x48),
                    (float)(long)FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(car,0x50));
            }
            FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_DOUBLE(FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_CAR,0x534) = 100.0;
        }
    }
    if (FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_LONG(FT_ACTIVE_CAR_SOUND_AND_PARTICLES_EFFECT_CAR,0x53c) > 0)
        EmitActiveCarParticleEffects();
}

/* Defined by update_script_player_object_transforms.c (0x004923D8). */
extern int32_t g_sim_computer_car_effect_coefficient_by_model[11];

/* Defined by update_script_player_object_transforms.c (0x00492404). */
