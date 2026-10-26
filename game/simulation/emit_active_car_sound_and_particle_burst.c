/*
 * ft_sim_emit_active_car_sound_and_particle_burst (0x00443440): an original source file of its own.
 * Boundary with the previous file (update_active_car_sound_and_particle_effects): 2.0 at
 * 0x0047AB20 and 0x0047AAC8; 20.0 at 0x0047AB28 and 0x0047AAE0.
 * Boundary with the next file (emit_active_car_particle_effects): 1024.0 at 0x0047AB10
 * and 0x0047AB40; 4.0 at 0x0047AB18 and 0x0047AB70; 2.0 at 0x0047AB20 and 0x0047AB78.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "game/simulation/emit_active_car_sound_and_particle_burst.h"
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

/* active car sound particle burst */


/* Origine : 0x00443440 EmitActiveCarSoundAndParticleBurst. */
void ft_sim_emit_active_car_sound_and_particle_burst(void)
{
    FtSimCar *car;
    FtSimSpriteParticle *command;
    FtAudioVoice *voice;
    int32_t index;
    double random_height;

    index = FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_ACTIVE_CAR_INDEX;
    car = &FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_CARS[index];
    ft_sound_start_positional_sound(
        0, 3, FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_PARTICIPANT_WORDS[FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_ACTIVE_CAR_INDEX * 19] + 4,
        0, 0x10000u, 0x55F0u, 0,
        (float)(int32_t)car->rear_axle_x,
        (float)(int32_t)car->rear_axle_z);

    index = FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_ACTIVE_CAR_INDEX;
    car = &FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_CARS[index];
    voice = ft_audio_resolve_sound_voice_handle(car->burst_sound_handle);
    if (FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_PARTICIPANT_WORDS[FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_ACTIVE_CAR_INDEX * 19] == 3 &&
            voice == 0) {
        car = &FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_CARS[FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_ACTIVE_CAR_INDEX];
        car->burst_sound_handle = ft_sound_start_positional_sound(
            0, 3, 3, 1, 0xE000u, 0, 0,
            (float)(int32_t)car->position_x,
            (float)(int32_t)car->position_z);
    }

    index = 10;
    do {
        command = FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_EFFECT_COMMAND;
        /* Acces au mot global direct: retablit le load index avant ce store. */
        FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_EFFECT_TYPE_WORD = 1;
        car = &FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_CARS[FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_ACTIVE_CAR_INDEX];
        command->position_x =
            (int32_t)(car->position_x * 1024.0);
        command->position_y =
            (int32_t)(car->position_y * 1024.0);
        command->position_z =
            (int32_t)(car->position_z * 1024.0);
        command->velocity_x = (int32_t)(
            ((double)ft_math_draw_random_unit() * 4.0 -
                2.0) * 1024.0);
        command->velocity_y = (int32_t)(
            (double)ft_math_draw_random_unit() * 1024.0);
        command->velocity_z = (int32_t)(
            ((double)ft_math_draw_random_unit() * 4.0 -
                2.0) * 1024.0);
        command->vertical_acceleration = 0;
        command->horizontal_damping = 0x400;
        command->resource_index = 4;
        command->animation_step = 0x99;
        command->size = 0x32000;
        command->size_step = 0x800;
        command->animation_frames = FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_EFFECT_RESOURCE;
        command->animation_position = 0;

        /* Recharger la voiture apres cet appel, comme l ASM a +0x233..+0x256. */
        random_height = (double)ft_math_draw_random_unit() * 20.0;
        car = &FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_CARS[FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_ACTIVE_CAR_INDEX];
        command->vertex_x = (int32_t)(random_height + car->body_min_x);
        command->vertex_y = 0;
        command->vertex_z = (int32_t)(
            (double)ft_math_draw_random_unit() * 60.0 -
                30.0);

        car = &FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_CARS[FT_ACTIVE_CAR_SOUND_PARTICLE_BURST_ACTIVE_CAR_INDEX];
        command->angle_x =
            (int32_t)(car->roll_rad * 1024.0);
        command->angle_y =
            (int32_t)(car->heading_rad * 1024.0);
        command->angle_z =
            (int32_t)(car->pitch_rad * 1024.0);
        command->lifetime = 50;
        command->age = 0;
        ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);
        --index;
    } while (index != 0);
}
