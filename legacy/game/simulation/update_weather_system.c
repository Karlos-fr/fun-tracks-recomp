/* ft_sim_update_weather_system, animated objects and quantized curve
 * (0x00435350-0x0043590A). Original file: pool 0x0047A4D8-0x0047A53F, no value
 * repeated between ft_sim_update_weather_system and ft_sim_evaluate_quantized_curve; the file
 * ends before car_simulation_runtime (0x00435910). Its constant pool is
 * emitted by this source alone; the routines without constants after it stay
 * with it (no evidence either way).
 */
#include "simulation/update_weather_system.h"

/* Origine : 0x00435350 UpdateWeatherSystem. */
void ft_sim_update_weather_system(void)
{
    FtSimCar *car;
    double *weather_value;
    double wrapped_value;
    int32_t active_car_count;
    int32_t *counter;
    int32_t next_stage;
    int32_t observed_value;

    FT_WEATHER_SYSTEM_UPDATE_ACTIVE_PARTICIPANT_INDEX = 0;
    if (FT_WEATHER_SYSTEM_UPDATE_ACTIVE_CAR_COUNT <= 0) goto update_weather_object;
per_car_loop:
    car = &FT_WEATHER_SYSTEM_UPDATE_WEATHER_CARS[FT_WEATHER_SYSTEM_UPDATE_ACTIVE_PARTICIPANT_INDEX];
    if (car->flip_frames == 0) {
        car->body_roll_tenth_deg = ((car->roll_rad * 57.295779513082195 + car->body_roll_tilt_deg) * 10.0 - car->body_roll_tenth_deg) * 0.25 + car->body_roll_tenth_deg;
        wrapped_value = fmod((FT_WEATHER_SYSTEM_UPDATE_WEATHER_CARS[FT_WEATHER_SYSTEM_UPDATE_ACTIVE_PARTICIPANT_INDEX].pitch_rad * 57.295779513082195 + FT_WEATHER_SYSTEM_UPDATE_WEATHER_CARS[FT_WEATHER_SYSTEM_UPDATE_ACTIVE_PARTICIPANT_INDEX].body_pitch_tilt_deg) * 10.0 - FT_WEATHER_SYSTEM_UPDATE_WEATHER_CARS[FT_WEATHER_SYSTEM_UPDATE_ACTIVE_PARTICIPANT_INDEX].body_pitch_tenth_deg, 3600.0);
        car = &FT_WEATHER_SYSTEM_UPDATE_WEATHER_CARS[FT_WEATHER_SYSTEM_UPDATE_ACTIVE_PARTICIPANT_INDEX];
        if (wrapped_value > 1800.0) {
            do { wrapped_value -= 3600.0; } while (wrapped_value > 1800.0);
        }
        while (wrapped_value < (-1800.0)) wrapped_value += 3600.0;
        car->body_pitch_tenth_deg = wrapped_value * 0.25 + car->body_pitch_tenth_deg;
    } else {
        car->body_roll_tenth_deg = (car->roll_rad * 57.295779513082195) * 10.0;
        car = &FT_WEATHER_SYSTEM_UPDATE_WEATHER_CARS[FT_WEATHER_SYSTEM_UPDATE_ACTIVE_PARTICIPANT_INDEX];
        car->body_pitch_tenth_deg = (car->pitch_rad * 57.295779513082195) * 10.0;
    }
    ft_sim_spawn_weather_dynamic_objects();
    weather_value = &FT_WEATHER_SYSTEM_UPDATE_WEATHER_CARS[FT_WEATHER_SYSTEM_UPDATE_ACTIVE_PARTICIPANT_INDEX].weather_values[0];
    if (0.0 < *weather_value) {
        if (*weather_value < 10.0) *weather_value += 0.3;
    }
    ++FT_WEATHER_SYSTEM_UPDATE_ACTIVE_PARTICIPANT_INDEX;
    active_car_count = *(int32_t *)&FT_WEATHER_SYSTEM_UPDATE_ACTIVE_CAR_COUNT;
    if (active_car_count > FT_WEATHER_SYSTEM_UPDATE_ACTIVE_PARTICIPANT_INDEX) goto per_car_loop;
update_weather_object:
    ft_sim_update_weather_object();
    if (FT_WEATHER_SYSTEM_UPDATE_RACE_MODE != 0) goto check_two_player_weather_gate;
    if (FT_WEATHER_SYSTEM_UPDATE_WEATHER_CARS[0].has_finished == 1) goto weather_gate_open;
check_two_player_weather_gate:
    if (FT_WEATHER_SYSTEM_UPDATE_RACE_MODE != 1) goto increment_frame_counters;
    if (FT_WEATHER_SYSTEM_UPDATE_WEATHER_CARS[0].has_finished != 1) goto increment_frame_counters;
    if (FT_WEATHER_SYSTEM_UPDATE_WEATHER_CARS[1].has_finished != 1) goto increment_frame_counters;
weather_gate_open:
    /* Reuse the finished angle temporary: MSVC 4.2 then keeps the
     * original value-first FPU comparison without another stack slot. */
    wrapped_value = FT_WEATHER_SYSTEM_UPDATE_DISTANCE_GATE_VALUE;
    if (wrapped_value < 120.0) goto increment_frame_counters;
    if (FT_WEATHER_SYSTEM_UPDATE_SIMULATION_THRESHOLD_REACHED != 0) goto increment_frame_counters;
    FT_WEATHER_SYSTEM_UPDATE_WEATHER_STAGE_TIMER += 10;
    if (FT_WEATHER_SYSTEM_UPDATE_WEATHER_STAGE_TIMER <= 319) goto increment_frame_counters;
    FT_WEATHER_SYSTEM_UPDATE_WEATHER_STAGE_TIMER = 319;
    switch (FT_WEATHER_SYSTEM_UPDATE_SELECTION_MODE) { case 3: goto reverse_stage_selection; }
    if (FT_WEATHER_SYSTEM_UPDATE_PARTICIPANT_PROCESSING_COUNT - 1 <= FT_WEATHER_SYSTEM_UPDATE_WEATHER_STAGE_INDEX) goto compare_observed_time;
    FT_WEATHER_SYSTEM_UPDATE_WEATHER_STAGE_TIMER = 0;
    FT_WEATHER_SYSTEM_UPDATE_WEATHER_STAGE_INDEX = FT_WEATHER_SYSTEM_UPDATE_WEATHER_STAGE_INDEX + 1;
compare_observed_time:
    observed_value = FT_WEATHER_SYSTEM_UPDATE_OBSERVED_FRAME_VALUE / 100;
    if ((double)observed_value >= FT_WEATHER_SYSTEM_UPDATE_RACE_ELAPSED_SECONDS) goto increment_frame_counters;
    if (FT_WEATHER_SYSTEM_UPDATE_WEATHER_STAGE_INDEX >= 2) goto increment_frame_counters;
    if (FT_WEATHER_SYSTEM_UPDATE_WEATHER_CARS[0].has_finished != 0) goto check_single_participant_stage;
    if (FT_WEATHER_SYSTEM_UPDATE_PARTICIPANT_PROCESSING_COUNT == 0) goto advance_stage;
check_single_participant_stage:
    if (FT_WEATHER_SYSTEM_UPDATE_WEATHER_CARS[0].has_finished != 1) goto increment_frame_counters;
    if (FT_WEATHER_SYSTEM_UPDATE_PARTICIPANT_PROCESSING_COUNT != 1) goto increment_frame_counters;
advance_stage:
    next_stage = FT_WEATHER_SYSTEM_UPDATE_WEATHER_STAGE_INDEX + 1;
    goto store_stage;
reverse_stage_selection:
    if (5 - FT_WEATHER_SYSTEM_UPDATE_WEATHER_STAGE_INDEX >= FT_WEATHER_SYSTEM_UPDATE_PARTICIPANT_PROCESSING_COUNT - 1) goto increment_frame_counters;
    next_stage = FT_WEATHER_SYSTEM_UPDATE_WEATHER_STAGE_INDEX - 1;
store_stage:
    FT_WEATHER_SYSTEM_UPDATE_WEATHER_STAGE_TIMER = 0;
    FT_WEATHER_SYSTEM_UPDATE_WEATHER_STAGE_INDEX = next_stage;
increment_frame_counters:
    counter = FT_WEATHER_SYSTEM_UPDATE_POST_FRAME_COUNTERS;
    do { ++*counter; ++counter; ++counter[9]; } while (counter < FT_WEATHER_SYSTEM_UPDATE_POST_FRAME_COUNTERS + 10);
    /* Étape 7 des résultats : l'image « game over » descend en quart de sinus (race_presentation.c). */
    if (FT_WEATHER_SYSTEM_UPDATE_RACE_SETUP_STATE != 7) return;
    if (FT_WEATHER_SYSTEM_UPDATE_RESULTS_DROP_ANGLE_RAD >= 1.57) return;
    FT_WEATHER_SYSTEM_UPDATE_RESULTS_DROP_ANGLE_RAD = FT_WEATHER_SYSTEM_UPDATE_RESULTS_DROP_ANGLE_RAD + 0.1;
}

/* Origine : 0x004356D0 BuildCyclicAnimationTranslationDeltas. */
/* Convert each sequence's translations to cyclic differences.
 * Parameters: none. Returns: nothing.
 * The final frame is compared with the saved initial translation.
 */
void ft_sim_build_cyclic_animation_translation_deltas(void)
{
    int32_t *next_frame;
    int32_t *frames;
    int32_t *sequence;
    int32_t *frame;
    int32_t initial_x;
    int32_t initial_y;
    int32_t initial_z;
    int32_t frame_index;
    int32_t frame_count_minus_one;
    int32_t sequence_index;
    int32_t object_index;

    object_index = 0;
    if (FT_ANIMATED_OBJECT_ANIMATED_OBJECT_COUNT <= 0) {
        return;
    }

    do {
        sequence_index = (*(int32_t **)(void *)&FT_ANIMATED_OBJECT_ANIMATION_SEQUENCE_TABLE)[object_index];
        if (sequence_index != -1) {
            sequence = (*(int32_t **)(void *)&FT_ANIMATED_OBJECT_ANIMATION_SEQUENCE_TABLE) +
                (sequence_index + object_index);
            frames = sequence + 2;
            initial_x = frames[0];
            initial_y = frames[1];
            initial_z = frames[2];
            frame_index = 0;
            frame_count_minus_one = sequence[0] - 1;
            if (frame_count_minus_one > 0) {
                next_frame = frames + 6;
                frame = frames;
                do {
                    frame[0] -= next_frame[0];
                    frame[1] -= next_frame[1];
                    frame[2] -= next_frame[2];
                    frame += 6;
                    ++frame_index;
                    next_frame += 6;
                    /* The original reloads the count after each frame write. */
                } while (sequence[0] - 1 > frame_index);
            }
            frame = frames + frame_index * 6;
            frame[0] -= initial_x;
            frame[1] -= initial_y;
            frame[2] -= initial_z;
        }
        ++object_index;
    } while (FT_ANIMATED_OBJECT_ANIMATED_OBJECT_COUNT > object_index);
}

/* Origine : 0x004357A0 UpdateAnimatedObject. */
void ft_sim_update_animated_object(void)
{
    FtAnimationSequencePartial *sequence;
    int32_t *field;
    int32_t frame_address;
    int32_t sequence_index;
    int32_t transform_offset;
    int32_t sequence_map_offset;
    int32_t object_index;

    sequence_map_offset = 0;
    object_index = 0;
    if (FT_ANIMATED_OBJECT_ANIMATED_OBJECT_COUNT <= 0) {
        return;
    }

    transform_offset = 0;
    do {
        if ((*(int32_t *)(uintptr_t)(((uint8_t *)FT_ANIMATED_OBJECT_ANIMATION_SEQUENCE_TABLE) +
                    sequence_map_offset) != -1) &&
                (*(int32_t *)(uintptr_t)(((uint8_t *)FT_ANIMATED_OBJECT_ANIMATED_OBJECT_TRANSFORMS) +
                    0x1c + transform_offset) == 1)) {
            sequence_index = *(int32_t *)(uintptr_t)
                (((uint8_t *)FT_ANIMATED_OBJECT_ANIMATION_SEQUENCE_TABLE) + sequence_map_offset) +
                object_index;
            sequence = (FtAnimationSequencePartial *)(uintptr_t)
                (((uint8_t *)FT_ANIMATED_OBJECT_ANIMATION_SEQUENCE_TABLE) + sequence_index * 4);
            if (sequence->current_frame == sequence->frame_count) {
                sequence->current_frame = 0;
            }

            frame_address = sequence->current_frame;
            frame_address = frame_address + frame_address * 2;
            frame_address = (int32_t)(uintptr_t)sequence + 8 +
                frame_address * 8;
            field = (int32_t *)(uintptr_t)(((uint8_t *)FT_ANIMATED_OBJECT_ANIMATED_OBJECT_TRANSFORMS) +
                4 + transform_offset);
            *field = *field - *(int32_t *)(uintptr_t)frame_address;
            field = (int32_t *)(uintptr_t)(((uint8_t *)FT_ANIMATED_OBJECT_ANIMATED_OBJECT_TRANSFORMS) +
                8 + transform_offset);
            *field = *field - *(int32_t *)(uintptr_t)(frame_address + 4);
            field = (int32_t *)(uintptr_t)(((uint8_t *)FT_ANIMATED_OBJECT_ANIMATED_OBJECT_TRANSFORMS) +
                0x0c + transform_offset);
            *field = *field - *(int32_t *)(uintptr_t)(frame_address + 8);
            *(int32_t *)(uintptr_t)(((uint8_t *)FT_ANIMATED_OBJECT_ANIMATED_OBJECT_TRANSFORMS) +
                0x10 + transform_offset) =
                *(int32_t *)(uintptr_t)(frame_address + 0x0c);
            *(int32_t *)(uintptr_t)(((uint8_t *)FT_ANIMATED_OBJECT_ANIMATED_OBJECT_TRANSFORMS) +
                0x14 + transform_offset) =
                *(int32_t *)(uintptr_t)(frame_address + 0x10);
            *(int32_t *)(uintptr_t)(((uint8_t *)FT_ANIMATED_OBJECT_ANIMATED_OBJECT_TRANSFORMS) +
                0x18 + transform_offset) =
                *(int32_t *)(uintptr_t)(frame_address + 0x14);

            frame_address = *(int32_t *)(uintptr_t)
                (((uint8_t *)FT_ANIMATED_OBJECT_ANIMATED_OBJECT_TRANSFORMS) + 0x10 + transform_offset);
            if (frame_address >= 3600) {
                *(int32_t *)(uintptr_t)(((uint8_t *)FT_ANIMATED_OBJECT_ANIMATED_OBJECT_TRANSFORMS) +
                    0x10 + transform_offset) = frame_address - 3600;
            }
            frame_address = *(int32_t *)(uintptr_t)
                (((uint8_t *)FT_ANIMATED_OBJECT_ANIMATED_OBJECT_TRANSFORMS) + 0x14 + transform_offset);
            if (frame_address >= 3600) {
                *(int32_t *)(uintptr_t)(((uint8_t *)FT_ANIMATED_OBJECT_ANIMATED_OBJECT_TRANSFORMS) +
                    0x14 + transform_offset) = frame_address - 3600;
            }
            frame_address = *(int32_t *)(uintptr_t)
                (((uint8_t *)FT_ANIMATED_OBJECT_ANIMATED_OBJECT_TRANSFORMS) + 0x18 + transform_offset);
            if (frame_address >= 3600) {
                *(int32_t *)(uintptr_t)(((uint8_t *)FT_ANIMATED_OBJECT_ANIMATED_OBJECT_TRANSFORMS) +
                    0x18 + transform_offset) = frame_address - 3600;
            }

            frame_address = ft_scene_move_world_object(
                (FtAnimatedObjectTransform *)(uintptr_t)
                    (((uint8_t *)FT_ANIMATED_OBJECT_ANIMATED_OBJECT_TRANSFORMS) + transform_offset));
            if (frame_address != 0) {
                ft_diag_debug_log("FEL VID LI_MOVEOBJECT ANIM OBJ\n");
            }
            sequence->current_frame = sequence->current_frame + 1;
        }

        transform_offset = transform_offset + 0x20;
        sequence_map_offset = sequence_map_offset + 4;
    } while (FT_ANIMATED_OBJECT_ANIMATED_OBJECT_COUNT > (object_index = object_index + 1));
}

/* Origine : 0x004358E0 EvaluateQuantizedCurve. */
double ft_sim_evaluate_quantized_curve(double value)
{
    int32_t index;

    index = (int32_t)(value * 200.0);
    return (double)g_app_quantized_curve_lookup[index] *
        0.005;
}
