/*
 * SpawnActiveCarDynamicEffects (0x00444570): an original source file of its own.
 * Boundary with the previous file (emit_active_car_particle_effects): 1024.0 at
 * 0x0047ABC8 and 0x0047AB40; 512.0 at 0x0047ABD0 and 0x0047AB48; 921.6 at 0x0047ABD8 and
 * 0x0047ABA8.
 * Boundary with the next file (emit_car_dynamic_particle_effects): 3.6 at 0x0047ABC0 and
 * 0x0047AC68; 1024.0 at 0x0047ABC8 and 0x0047ABE8; 512.0 at 0x0047ABD0 and 0x0047ABF0.
 * Compiler profile: MSVC 4.2 /O2 /G5.
 */
#include "simulation/spawn_active_car_dynamic_effects.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* active car dynamic effects */
/*
 * Active car dynamic effect spawning.
 */


// FUNCTION: FUNWIN 0x00444570
/*
 * Spawns up to two dynamic visual effects around the active car.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void SpawnActiveCarDynamicEffects(void)
{

    /* Local order and 32-bit spellings preserve measured MSVC 4.2 codegen. */    FtSimSpriteEffectCommand *command;
    double current_value;
    int active_index;
    int initial_gate;
    int scale_400;
    FtSimCarBody *motion;
    FtSimCar *car;

    initial_gate = (long)fmod(g_ghost_frame_time, 3.0);
    if (initial_gate != 0) {
        return;
    }

    if (!((double)ft_math_draw_random_unit() * 160.0 >
            FT_ACTIVE_CAR_DYNAMIC_EFFECTS_CAR_MOTION_BASE[g_app_active_race_participant_index].forward_speed_mps *
            3.6)) {
        goto second_effect_path;
    }

    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_DYNAMIC_EFFECTS_CAR_STATE_BASE[active_index];
    if (car->is_full_throttle != 1) {
        goto second_effect_path;
    }

    command = FT_ACTIVE_CAR_DYNAMIC_EFFECTS_EFFECT_COMMAND;
    command->type = 1;
    command->position_x = (long)(car->position_x * 1024.0);
    command->position_y = (long)(car->position_y * 1024.0);
    command->position_z = (long)(car->position_z * 1024.0);

    command->velocity_x = (long)(((double)ft_math_draw_random_unit() *
        1024.0 - 512.0) + car->velocity_x * 921.6);
    scale_400 = 0x400;
    command->velocity_y = scale_400;

    current_value = (double)ft_math_draw_random_unit() * 1024.0;
    current_value = current_value - (((512.0)));
    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_DYNAMIC_EFFECTS_CAR_STATE_BASE[active_index];
    command->velocity_z = (long)(current_value + car->velocity_z * 921.6);
    command->horizontal_damping = scale_400;

    command->vertical_acceleration = 0;
    command->spatial_record_value = 5;
    command->animation_step = 0x3D;
    command->width_scale = 0x19000;
    command->animation_frames = FT_ACTIVE_CAR_DYNAMIC_EFFECTS_EFFECT_RESOURCE;
    command->animation_position = 0x1000;
    command->width_step = 0x1000;
    command->sprite_offset_x = -25;
    /* The index is read again here, after the fixed stores: MSVC 4.2 then
     * loads it straight into the car-address register (original size). */
    car = &FT_ACTIVE_CAR_DYNAMIC_EFFECTS_CAR_STATE_BASE[g_app_active_race_participant_index];
    /* Fixed-command stores keep MSVC 4.2 from interleaving these writes
     * differently with the final car-address calculation. */
    FT_ACTIVE_CAR_DYNAMIC_EFFECTS_EFFECT_COMMAND->sprite_offset_y = -50;
    FT_ACTIVE_CAR_DYNAMIC_EFFECTS_EFFECT_COMMAND->sprite_offset_z = 22;
    command->orientation_x = (long)(car->roll_rad * 572.957795130822);
    command->orientation_y = (long)(car->heading_rad * 572.957795130822);
    command->orientation_z = (long)(car->pitch_rad * 572.957795130822);
    command->age = 0;
    command->lifetime = 50;
    ft_sim_insert_dynamic_world_object((const long *)command);

second_effect_path:
    if (initial_gate != 0) {
        return;
    }

    if (!((double)ft_math_draw_random_unit() * 160.0 >
            FT_ACTIVE_CAR_DYNAMIC_EFFECTS_CAR_MOTION_BASE[g_app_active_race_participant_index].forward_speed_mps *
            3.6)) {
        return;
    }

    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_DYNAMIC_EFFECTS_CAR_STATE_BASE[active_index];
    if (car->is_full_throttle != 1) {
        return;
    }

    command = FT_ACTIVE_CAR_DYNAMIC_EFFECTS_EFFECT_COMMAND;
    command->type = 1;
    command->position_x = (long)(car->position_x * 1024.0);
    command->position_y = (long)(car->position_y * 1024.0);
    command->position_z = (long)(car->position_z * 1024.0);

    command->velocity_x = (long)(((double)ft_math_draw_random_unit() *
        1024.0 - 512.0) + car->velocity_x * 921.6);
    scale_400 = 0x400;
    command->velocity_y = scale_400;

    current_value = (double)ft_math_draw_random_unit() * 1024.0;
    active_index = g_app_active_race_participant_index;
    car = &FT_ACTIVE_CAR_DYNAMIC_EFFECTS_CAR_STATE_BASE[active_index];
    current_value -= (((512.0)));
    command->velocity_z = (long)(current_value + car->velocity_z * 921.6);
    command->horizontal_damping = scale_400;

    command->vertical_acceleration = 0;
    command->spatial_record_value = 5;
    command->animation_step = 0x3D;
    command->width_scale = 0x19000;
    command->animation_frames = FT_ACTIVE_CAR_DYNAMIC_EFFECTS_EFFECT_RESOURCE;
    command->animation_position = 0x1000;
    command->width_step = 0x1000;
    command->sprite_offset_x = -25;
    /* The index is read again here, after the fixed stores: MSVC 4.2 then
     * loads it straight into the car-address register (original size). */
    car = &FT_ACTIVE_CAR_DYNAMIC_EFFECTS_CAR_STATE_BASE[g_app_active_race_participant_index];
    /* Same fixed-command stores as the first path. */
    FT_ACTIVE_CAR_DYNAMIC_EFFECTS_EFFECT_COMMAND->sprite_offset_y = -50;
    FT_ACTIVE_CAR_DYNAMIC_EFFECTS_EFFECT_COMMAND->sprite_offset_z = -22;
    command->orientation_x = (long)(car->roll_rad * 572.957795130822);
    command->orientation_y = (long)(car->heading_rad * 572.957795130822);
    command->orientation_z = (long)(car->pitch_rad * 572.957795130822);
    command->age = 0;
    command->lifetime = 50;
    ft_sim_insert_dynamic_world_object((const long *)command);
}
