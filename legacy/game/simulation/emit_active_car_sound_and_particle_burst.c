/*
 * ft_sim_emit_active_car_sound_and_particle_burst (0x00443440): an original source file of its own.
 * Boundary with the previous file (update_active_car_sound_and_particle_effects): 2.0 at
 * 0x0047AB20 and 0x0047AAC8; 20.0 at 0x0047AB28 and 0x0047AAE0.
 * Boundary with the next file (emit_active_car_particle_effects): 1024.0 at 0x0047AB10
 * and 0x0047AB40; 4.0 at 0x0047AB18 and 0x0047AB70; 2.0 at 0x0047AB20 and 0x0047AB78.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "simulation/emit_active_car_sound_and_particle_burst.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* active car sound particle burst */


/* Origine : 0x00443440 EmitActiveCarSoundAndParticleBurst. */
void ft_sim_emit_active_car_sound_and_particle_burst(void)
{
    FtSoundParticleCarPartial *car;
    FtSoundParticleCommandPartial *command;
    FtActiveSoundVoicePartial *voice;
    int32_t index;
    double random_height;

    index = FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_ACTIVE_CAR_INDEX;
    car = &FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_CARS[index];
    ft_sound_start_positional_sound(
        0, 3, FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_PARTICIPANT_WORDS[FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_ACTIVE_CAR_INDEX * 19] + 4,
        0, 0x10000u, 0x55F0u, 0,
        (float)(int32_t)car->sound_position_x_048,
        (float)(int32_t)car->sound_position_z_050);

    index = FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_ACTIVE_CAR_INDEX;
    car = &FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_CARS[index];
    voice = ft_audio_resolve_sound_voice_handle(car->sound_handle_5c4);
    if (FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_PARTICIPANT_WORDS[FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_ACTIVE_CAR_INDEX * 19] == 3 &&
            voice == 0) {
        car = &FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_CARS[FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_ACTIVE_CAR_INDEX];
        car->sound_handle_5c4 = ft_sound_start_positional_sound(
            0, 3, 3, 1, 0xE000u, 0, 0,
            (float)(int32_t)car->position_x_000,
            (float)(int32_t)car->position_z_010);
    }

    index = 10;
    do {
        command = FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_EFFECT_COMMAND;
        /* Acces au mot global direct: retablit le load index avant ce store. */
        FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_EFFECT_TYPE_WORD = 1;
        car = &FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_CARS[FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_ACTIVE_CAR_INDEX];
        command->position_x_04 =
            (int32_t)(car->position_x_000 * 1024.0);
        command->position_y_08 =
            (int32_t)(car->position_y_008 * 1024.0);
        command->position_z_0c =
            (int32_t)(car->position_z_010 * 1024.0);
        command->velocity_x_10 = (int32_t)(
            ((double)ft_math_draw_random_unit() * 4.0 -
                2.0) * 1024.0);
        command->velocity_y_14 = (int32_t)(
            (double)ft_math_draw_random_unit() * 1024.0);
        command->velocity_z_18 = (int32_t)(
            ((double)ft_math_draw_random_unit() * 4.0 -
                2.0) * 1024.0);
        command->field_20 = 0;
        command->field_1c = 0x400;
        command->field_24 = 4;
        command->field_2c = 0x99;
        command->field_30 = 0x32000;
        command->field_34 = 0x800;
        command->resource_38 = FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_EFFECT_RESOURCE;
        command->field_28 = 0;

        /* Recharger la voiture apres cet appel, comme l ASM a +0x233..+0x256. */
        random_height = (double)ft_math_draw_random_unit() * 20.0;
        car = &FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_CARS[FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_ACTIVE_CAR_INDEX];
        command->field_3c = (int32_t)(random_height + car->particle_height_5b8);
        command->field_40 = 0;
        command->field_44 = (int32_t)(
            (double)ft_math_draw_random_unit() * 60.0 -
                30.0);

        car = &FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_CARS[FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_ACTIVE_CAR_INDEX];
        command->field_48 =
            (int32_t)(car->particle_axis_108 * 1024.0);
        command->field_4c =
            (int32_t)(car->particle_axis_0f8 * 1024.0);
        command->field_50 =
            (int32_t)(car->particle_axis_110 * 1024.0);
        command->field_58 = 50;
        command->field_54 = 0;
        ft_sim_insert_dynamic_world_object((const int32_t *)command);
        --index;
    } while (index != 0);
}
