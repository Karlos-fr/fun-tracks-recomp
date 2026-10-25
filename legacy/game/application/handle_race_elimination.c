#define FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
/* ft_app_handle_race_elimination (0x00423620). Original file: pool
 * 0x00479B18-0x00479B2F (0.0, 1024, 1.0). Its 0.0 and 1.0 (unreferenced: the
 * field_60c test and store) are second copies of those of ft_app_update_race_cars
 * (0x00479AD0, 0x00479A60): MSVC 4.2 keeps one copy of a constant per file,
 * so the two routines were separate files.
 */
#include "application/handle_race_elimination.h"
#include "settings/game_settings.h"

#define FT_CAR_STRIDE_23620 0x484c
#define FT_CARS_23620 ((FtRaceEliminationCar23620 *)(uintptr_t)g_car_state_base)
#define FT_PARTICIPANTS_23620 \
    ((FtRaceEliminationParticipant23620 *)(uintptr_t)g_race_participant_base)
#define FT_CAR_DOUBLE_23620(ptr, off) (*(double *)((unsigned char *)(ptr) + (off)))
/* Preserve the interleaved low-word, slot, high-word stores. */
#define FT_DISTANCE_WORD_23620(i) (((long *)(void *)&g_dynamic_world_object_distance_gate_value)[i])

/* Origine : 0x00423620 HandleRaceElimination. */
/*
 * Handles race elimination state and messages.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_handle_race_elimination(void)
{
    long best_progress;
    long remaining_count;
    long *scan;
    long eligible_count;
    long selected_index;
    long index;
    FtRaceEliminationCar23620 *car;
    char message[100];

    remaining_count = g_sim_active_car_count;
    best_progress = 0;
    eligible_count = 0;

    /* The progress cursor keeps the original +374 bias. The stop flag is
     * 109 DWORDs later in each car; both fields keep their native addresses. */
    if (remaining_count > 0) {
        scan = &FT_CARS_23620->field_374;
        do {
            /* The later scan index can first capture this progress value;
             * this keeps the original CMP and the following CU context. */
            if (scan[109] == 0 && (index = *scan) > best_progress) {
                best_progress = index;
            }
            scan += FT_CAR_STRIDE_23620 / sizeof(*scan);
        } while (--remaining_count);
    }

    index = 0;
    while (index < g_sim_active_car_count) {
        car = (FtRaceEliminationCar23620 *)
            ((unsigned char *)(void *)FT_CARS_23620 + index * FT_CAR_STRIDE_23620);
        /* Keep both tests relative to the stop flag, as in the original. */
        scan = &car->field_528;
        if (*scan == 0 && scan[-109] < best_progress) {
            eligible_count++;
            selected_index = index;
        }
        index++;
    }

    if (!(eligible_count == 1 && g_FtRaceModeByOffset552F10 != 4)) {
        if (g_app_pending_multiplayer_event_code != 3 || g_FtRaceModeByOffset552F10 != 4) {
            return;
        }
    }

    if (g_app_pending_multiplayer_event_code == 3 && g_FtRaceModeByOffset552F10 == 4) {
        selected_index = g_app_pending_multiplayer_participant_index;
    }

    car = (FtRaceEliminationCar23620 *)
        ((unsigned char *)(void *)FT_CARS_23620 + selected_index * FT_CAR_STRIDE_23620);
    if (car->field_60c != 0.0) {
        return;
    }

    ft_diag_debug_log("BIL %d RACEEND %d BLOW %.3f", selected_index, car->field_528,
             FT_CAR_DOUBLE_23620(car, 0x60c));

    car = (FtRaceEliminationCar23620 *)((unsigned char *)FT_CARS_23620 + selected_index * FT_CAR_STRIDE_23620);
    car->field_354 = 1;
    g_FtDynamicEffectCommand[0] = 3;
    car = (FtRaceEliminationCar23620 *)((unsigned char *)FT_CARS_23620 + selected_index * FT_CAR_STRIDE_23620);
    g_FtDynamicEffectCommand[1] = (long)(FT_CAR_DOUBLE_23620(car, 0x48) * 1024.0);
    g_FtDynamicEffectCommand[2] = (long)(FT_CAR_DOUBLE_23620(car, 8) * 1024.0);
    g_FtDynamicEffectCommand[3] = (long)(FT_CAR_DOUBLE_23620(car, 0x50) * 1024.0);
    g_FtDynamicEffectCommand[4] = selected_index;
    g_FtDynamicEffectCommand[5] = 0;
    g_FtDynamicEffectCommand[6] = 0x50;
    g_FtDynamicEffectCommand[7] = 1;
    ft_sim_insert_dynamic_world_object(g_FtDynamicEffectCommand);

    car = (FtRaceEliminationCar23620 *)((unsigned char *)FT_CARS_23620 + selected_index * FT_CAR_STRIDE_23620);
    car->field_60c = 1.0;
    /* The original uses car zero, with direct double-to-float conversion. */
    ft_sound_start_positional_sound(0, 2, 4, 0, 0xc000, 0x55f0, 0,
        (float)FT_CAR_DOUBLE_23620(FT_CARS_23620, 0),
        (float)FT_CAR_DOUBLE_23620(FT_CARS_23620, 0x10));
    car = (FtRaceEliminationCar23620 *)((unsigned char *)FT_CARS_23620 + selected_index * FT_CAR_STRIDE_23620);
    car->field_528 = 1;
    car = (FtRaceEliminationCar23620 *)((unsigned char *)FT_CARS_23620 + selected_index * FT_CAR_STRIDE_23620);
    car->field_3a0 = car->field_39c;

    if ((g_FtRaceModeByOffset55306C == 0 && FT_CARS_23620[0].field_528 == 1) ||
            (g_FtRaceModeByOffset55306C == 1 && FT_CARS_23620[0].field_528 == 1 &&
             ((FtRaceEliminationCar23620 *)((unsigned char *)FT_CARS_23620 + FT_CAR_STRIDE_23620))->field_528 == 1)) {
        if (0.0 > g_dynamic_world_object_distance_gate_value) {
            FT_DISTANCE_WORD_23620(0) = 0;
            ((long *)(void *)g_FtObservedAbsoluteData_00527F40)[0] = 0;
            FT_DISTANCE_WORD_23620(1) = 0;
            ((long *)(void *)g_FtObservedAbsoluteData_00527F40)[1] = 0;
        }
    }

    if (g_settings_race.language == 0) {
        sprintf(message, "%s IS OUT", FT_PARTICIPANTS_23620[selected_index].text_3c);
    } else if (g_settings_race.language == 1) {
        sprintf(message, "%s IST AUSGESCHIEDEN", FT_PARTICIPANTS_23620[selected_index].text_3c);
    } else if (g_settings_race.language == 2) {
        sprintf(message, "%s \310 FUORI", FT_PARTICIPANTS_23620[selected_index].text_3c);
    } else if (g_settings_race.language == 3) {
        sprintf(message, "%s ESTA FUERA", FT_PARTICIPANTS_23620[selected_index].text_3c);
    } else if (g_settings_race.language == 4) {
        sprintf(message, "%s bR UTE", FT_PARTICIPANTS_23620[selected_index].text_3c);
    } else if (g_settings_race.language == 5) {
        sprintf(message, "%s EST ELIMINE", FT_PARTICIPANTS_23620[selected_index].text_3c);
    }

    if (g_FtRaceModeByOffset55306C == 0) {
        ft_app_add_timed_message(message, 0x50, 8, -1);
    } else {
        ft_app_add_timed_message(message, 0x50, 8, 0);
        ft_app_add_timed_message(message, 0x50, 8, 1);
    }

    g_FtRaceParticipantProcessingCountByOffset553280++;
    g_FtRemainingRaceParticipantCountByOffset527F24--;
    if (g_FtRemainingRaceParticipantCountByOffset527F24 == 1) {
        /* The maximum is finished; reusing it for this index preserves the
         * three original loop registers in MSVC 4.2. */
        best_progress = 0;
        /* This operand order retains the original CMP/JG in MSVC 4.2. */
        while (g_sim_active_car_count > best_progress) {
            car = (FtRaceEliminationCar23620 *)
                ((unsigned char *)(void *)FT_CARS_23620 + best_progress * FT_CAR_STRIDE_23620);
            /* Keep the tested flag's address for its following write. */
            scan = &car->field_528;
            if (*scan == 0) {
                *scan = 1;
                car = (FtRaceEliminationCar23620 *)((unsigned char *)FT_CARS_23620 + best_progress * FT_CAR_STRIDE_23620);
                car->field_3a0 = car->field_39c;
                if (0.0 > g_dynamic_world_object_distance_gate_value) {
                    FT_DISTANCE_WORD_23620(0) = 0;
                    ((long *)(void *)g_FtObservedAbsoluteData_00527F40)[best_progress] = 0;
                    FT_DISTANCE_WORD_23620(1) = 0;
                }
                g_FtRaceParticipantProcessingCountByOffset553280 = g_sim_active_car_count;
            }
            best_progress++;
        }
    }

    if (g_FtRaceModeByOffset552F10 == 3) {
        g_app_pending_multiplayer_event_code = 3;
        g_app_pending_multiplayer_participant_index = selected_index;
    }

    if (selected_index == 0 ||
            (selected_index == 1 && g_FtRaceModeByOffset55306C == 1)) {
        g_car_sound_reference_variant = 3;
        g_app_observed_car_switch_delay = 100;
        FT_DISTANCE_WORD_23620(0) = 0;
        ((long *)(void *)g_FtObservedAbsoluteData_00527F40)[selected_index] = 0;
        FT_DISTANCE_WORD_23620(1) = 0;
    }
}
#undef FT_EFFECT_SCALE_23620
#undef FT_CAR_STRIDE_23620
#undef FT_CARS_23620
#undef FT_PARTICIPANTS_23620
#undef FT_CAR_DOUBLE_23620
#undef FT_DISTANCE_WORD_23620



/* Tracking declarations are read here so the 21 existing bodies keep their context. */
#undef FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
#include "application/race_session.h"
