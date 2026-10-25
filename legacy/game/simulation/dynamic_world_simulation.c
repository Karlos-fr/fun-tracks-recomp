/* ft_sim_process_active_car_effect_set3, ft_sim_update_dynamic_world_objects and
 * ft_sim_insert_dynamic_world_object (0x00433F90-0x00434571). Original file: pool
 * 0x0047A3E8-0x0047A447, no value repeated between the three. The file ends
 * before 0x00434580 (race_session). The declarations of all the former dynamic
 * world simulation files stay in dynamic_world_simulation.h.
 */
#include "simulation/dynamic_world_simulation.h"

/* Origine : 0x00433F90 ProcessActiveCarEffectSet3. */
void ft_sim_process_active_car_effect_set3(void)
{
    /* Named-owner stores keep the command PUSH after fields 0x48/0x4C,
     * matching the original MSVC 4.2 schedule. */
    FtSurfaceEffectCarPartial *car;
    FtDynamicEffectCommand *command;
    int32_t surface_state;
    double scaled_magnitude;

    car = &FT_ACTIVE_CAR_SURFACE_EFFECT_CAR_STATES[FT_ACTIVE_CAR_SURFACE_EFFECT_ACTIVE_CAR_INDEX];
    surface_state = car->surface_state_158;
    if (surface_state < 0 || surface_state > 39) {
        surface_state = car->alternate_surface_state_15c;
        if (surface_state < 0 || surface_state > 39) {
            surface_state = 0;
        }
    }

    if (surface_state != 4 && surface_state != 14 && surface_state != 24) {
        return;
    }
    if (car->magnitude_118 <= 20.0) {
        return;
    }
    if (car->effect_blocked_270 != 0) {
        return;
    }

    scaled_magnitude = car->magnitude_118 * car->magnitude_118 *
        0.001;
    if ((double)ft_math_draw_random_unit() * 70.0 >=
            scaled_magnitude) {
        return;
    }

    car = &FT_ACTIVE_CAR_SURFACE_EFFECT_CAR_STATES[FT_ACTIVE_CAR_SURFACE_EFFECT_ACTIVE_CAR_INDEX];
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->type_00 = 1;
    command = FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->position_x_04 =
        (int32_t)(car->effect_position_x_048 * 1024.0);
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->position_y_08 =
        (int32_t)(car->position_y_008 * 1024.0);
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->position_z_0c =
        (int32_t)(car->effect_position_z_050 * 1024.0);
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->field_10 = 0;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->field_14 = (int32_t)(((double)ft_math_draw_random_unit() *
        0.5 - 1.0) * 1024.0);
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->field_18 = 0;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->field_1c = 0x3F5;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->field_24 = 4;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->field_28 = 0x800;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->field_2c = 0x3D;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->field_20 = 0;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->field_30 = (int32_t)(((double)ft_math_draw_random_unit() *
        FT_ACTIVE_CAR_SURFACE_EFFECT_RANDOM_RANGE + FT_ACTIVE_CAR_SURFACE_EFFECT_RANDOM_RANGE) * 1024.0);
    /* Literal keeps the stack value loaded before the proven 0x0047A428 constant. */
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->field_34 = (int32_t)(((double)ft_math_draw_random_unit() *
        2.0 + scaled_magnitude *
        0.125) * 1024.0);
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->field_3c = 0;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->field_40 = 0;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->field_44 = 0;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->field_48 = 0;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->field_4c = 0;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->field_50 = 0;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->resource_38 = FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_RESOURCE;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->field_58 = 100;
    FT_ACTIVE_CAR_SURFACE_EFFECT_EFFECT_COMMAND->field_54 = 0;
    ft_sim_insert_dynamic_world_object((const int32_t *)command);
}

/* Origine : 0x00434190 UpdateDynamicWorldObjects. */
void ft_sim_update_dynamic_world_objects(void)
{
    FtDynamicWorldObject *object;
    FtWorldUpdateCarPartial *car;
    float interval;
    int32_t object_index;
    int32_t car_offset;
    int32_t car_index;
    int32_t zero;

    object = FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_OBJECTS;
    object_index = 0;
    do {
        if (object->type != 0) {
            switch (object->type) {
            case 1:
                ft_sim_update_transparent_sprite_object(object, object_index);
                break;
            case 2:
                ft_sim_update_plot_object(object, object_index);
                break;
            case 3:
                ft_sim_update_dynamic_world_object_type3(object, object_index);
                break;
            case 4:
                ft_sim_update_transparent_sprite_object_alt(object, object_index);
                break;
            case 5:
                ft_sim_update_flying_parts_object(object, object_index);
                break;
            case 6:
                ft_sim_update_lightning_object(object, object_index);
                break;
            case 7:
                ft_sim_update_dynamic_world_object_type7(object, object_index);
                break;
            case 8:
                ft_sim_update_super_plot_object(object, object_index);
                break;
            case 9:
                ft_sim_update_dynamic_world_object_spatial_state(object, object_index);
                break;
            case 10:
                ft_sim_update_dynamic_world_object_type10(object, object_index);
                break;
            case 11:
                ft_sim_update_transient_car_spatial_object(object, object_index);
                break;
            }
        }
        ++object;
        ++object_index;
    } while (object < FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_OBJECTS_END);

    FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_FRAME_ACCUMULATOR += 1.0f;
    interval = (float)FT_DYNAMIC_WORLD_OBJECT_UPDATE_TRACK_WORLD_FRAME_INTERVALS[FT_DYNAMIC_WORLD_OBJECT_UPDATE_SELECTED_TRACK_INDEX];
    if (interval <= FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_FRAME_ACCUMULATOR) {
        ft_app_apply_nested_allocation_record_frame_deltas();
        interval =
            (float)FT_DYNAMIC_WORLD_OBJECT_UPDATE_TRACK_WORLD_FRAME_INTERVALS[FT_DYNAMIC_WORLD_OBJECT_UPDATE_SELECTED_TRACK_INDEX];
        if (interval <= FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_FRAME_ACCUMULATOR) {
            do {
                FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_FRAME_ACCUMULATOR -= interval;
            } while (interval <= FT_DYNAMIC_WORLD_OBJECT_UPDATE_DYNAMIC_WORLD_FRAME_ACCUMULATOR);
        }
    }

    if (FT_DYNAMIC_WORLD_OBJECT_UPDATE_WORLD_RECORD_COUNT_54F954 > 0) {
        ft_sim_update_collision_object();
    }
    if (FT_DYNAMIC_WORLD_OBJECT_UPDATE_WORLD_RECORD_COUNT_563CF0 > 0) {
        ft_sim_update_world_object_sound_voices();
    }
    if (FT_DYNAMIC_WORLD_OBJECT_UPDATE_WORLD_RECORD_COUNT_563D78 > 0) {
        ft_sim_update_dynamic_object_emitters();
    }
    if (FT_DYNAMIC_WORLD_OBJECT_UPDATE_WORLD_RECORD_COUNT_552F78 > 0) {
        ft_sim_update_track_effect_emitters();
    }

    if (FT_DYNAMIC_WORLD_OBJECT_UPDATE_SELECTION_MODE == 3) {
        zero = 0;
        car_index = zero;
        if (FT_DYNAMIC_WORLD_OBJECT_UPDATE_ACTIVE_CAR_COUNT > zero) {
            car_offset = zero;
            do {
                car = (FtWorldUpdateCarPartial *)((uint8_t *)FT_DYNAMIC_WORLD_OBJECT_UPDATE_CAR_STATES +
                    car_offset);
                if (car->participant_order_039c ==
                        FT_DYNAMIC_WORLD_OBJECT_UPDATE_REMAINING_RACE_PARTICIPANTS &&
                    FT_DYNAMIC_WORLD_OBJECT_UPDATE_RACE_CONTROL_TIME < 0.0 &&
                    car->state_0354 == zero &&
                    car->state_0358 == zero &&
                    car->state_035c == zero &&
                    car->state_0528 == zero) {
                    EmitCarDynamicParticleEffects(car_index);
                }
                car_offset += FT_DYNAMIC_WORLD_OBJECT_UPDATE_CAR_STATE_STRIDE;
                ++car_index;
            } while (FT_DYNAMIC_WORLD_OBJECT_UPDATE_ACTIVE_CAR_COUNT > car_index);
        }
    }

    ft_app_update_timed_message_slot_lifetimes();
}

/* Origine : 0x00434380 InsertDynamicWorldObject. */
/* Insert a complete 100-byte record, respecting proximity and type priority.
 * Parameters: record points to 25 words. Returns: slot index, or -1.
 */
long ft_sim_insert_dynamic_world_object(const long *record)
{
    long selection;
    long chosen_slot;
    long priority;
    long record_x;
    long record_priority;
    long index;
    long observed_delta;
    long remaining;
    unsigned char *observed_car;
    FtDynamicWorldObject *cursor;
    long *destination;

    selection = 1;
    if (record[0] == 1 || record[0] == 2 || record[0] == 8) {
        selection = 0;
        record_x = record[1] / 1024;
        observed_car = (unsigned char *)g_car_state_base +
            FT_DYNAMIC_WORLD_OBJECT_INSERT_OBSERVED_CAR_INDEX * FT_DYNAMIC_WORLD_OBJECT_INSERT_CAR_STATE_STRIDE;
        observed_delta = record_x - (long)*(double *)observed_car;
        if (abs(observed_delta) < 3500) {
            observed_delta = record[3] / 1024 - (long)*(double *)(observed_car + 16);
            if (abs(observed_delta) < 3500) {
                selection = 1;
                goto observed_gate_done;
            }
        }
        /* Keep the ordered test: an unordered distance requires the flag. */
        if (FT_DYNAMIC_WORLD_OBJECT_INSERT_DISTANCE_GATE_VALUE >= 120.0 ||
            FT_DYNAMIC_WORLD_OBJECT_INSERT_DISTANCE_GATE_FLAG == 1)
            selection = 1;
    observed_gate_done:
        if (FT_DYNAMIC_WORLD_OBJECT_INSERT_RACE_MODE == 1) {
            if ((abs(record_x - (long)*(double *)((unsigned char *)g_car_state_base +
                        FT_DYNAMIC_WORLD_OBJECT_INSERT_CAR_STATE_STRIDE)) < 2500 &&
                 abs(record[3] / 1024 - (long)*(double *)((unsigned char *)g_car_state_base +
                        FT_DYNAMIC_WORLD_OBJECT_INSERT_CAR_STATE_STRIDE + 16)) < 2500) ||
                FT_DYNAMIC_WORLD_OBJECT_INSERT_DISTANCE_GATE_VALUE >= 120.0)
                selection = 1;
        }
    }
    if (selection == 1) {
        index = 0;
        cursor = FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECTS;
        do {
            if (cursor->type == 0)
                break;
            ++cursor;
            ++index;
        } while ((unsigned long)cursor < (unsigned long)(FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECTS + FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECT_COUNT));
        if (index >= FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECT_COUNT) {
            /* Table full: replace the first slot of lowest priority, if the
             * new record ranks above it. chosen_slot is only set when a slot
             * ranks below 100 (the original never initializes it). */
            index = record[0];
            record_priority = FT_DYNAMIC_WORLD_OBJECT_INSERT_TYPE_PRIORITY[index];
            selection = 100;
            cursor = FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECTS;
            index = 0;
            do {
                priority = FT_DYNAMIC_WORLD_OBJECT_INSERT_TYPE_PRIORITY[cursor->type];
                if (priority < selection) {
                    selection = priority;
                    chosen_slot = index;
                }
                ++cursor;
                ++index;
            } while ((unsigned long)cursor < (unsigned long)(FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECTS + FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECT_COUNT));
            if (record_priority > selection)
                index = chosen_slot;
        }
        if (index < FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECT_COUNT) {
            destination = (long *)&FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECTS[index];
            remaining = FT_DYNAMIC_WORLD_OBJECT_INSERT_DYNAMIC_WORLD_OBJECT_DWORDS;
            do {
                *destination = *record;
                ++record;
                ++destination;
                --remaining;
            } while (remaining != 0);
            return index;
        }
        return -1;
    }
    return -1;
}
