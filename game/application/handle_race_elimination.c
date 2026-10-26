#define FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
/* ft_app_handle_race_elimination (0x00423620). Original file: pool
 * 0x00479B18-0x00479B2F (0.0, 1024, 1.0). Its 0.0 and 1.0 (unreferenced: the
 * weather_values[0] test and store) are second copies of those of ft_app_update_race_cars
 * (0x00479AD0, 0x00479A60): MSVC 4.2 keeps one copy of a constant per file,
 * so the two routines were separate files.
 */
#include "game/application/handle_race_elimination.h"
#include "game/application/race_participant.h"
#include "game/data/global_data_links.h"
#include "game/settings/game_settings.h"
#include "game/application/game_lifecycle_graphics.h"
#include "game/application/multiplayer_notifications.h"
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

#define FT_ELIMINATION_CARS ((FtSimCar *)(uintptr_t)g_car_state_base)
#define FT_ELIMINATION_PARTICIPANTS ((FtRaceParticipant *)(uintptr_t)g_race_participant_base)
/* Les deux mots du double g_dynamic_world_object_distance_gate_value, remis à zéro un par un
 * autour d'une autre écriture, comme dans l'original. */
#define FT_ELIMINATION_DISTANCE_WORD(i) (((int32_t *)(void *)&g_dynamic_world_object_distance_gate_value)[i])

/* Origine : 0x00423620 HandleRaceElimination. */
/*
 * Élimine la voiture la plus en retard : celle, seule encore en course, dont les tours terminés
 * sont inférieurs à ceux du meilleur concurrent encore en course (ou le participant réseau
 * signalé par l'événement 3). La voiture explose, est arrêtée et prend sa place courante comme
 * place d'arrivée ; s'il ne reste qu'un concurrent, toutes les voitures encore en course sont
 * arrêtées.
 */
void ft_app_handle_race_elimination(void)
{
    int32_t best_laps;
    int32_t car_index;
    int32_t eligible_count;
    int32_t selected_index;
    FtSimCar *cars;
    FtSimCar *car;
    char message[100];

    cars = FT_ELIMINATION_CARS;
    best_laps = 0;
    eligible_count = 0;

    for (car_index = 0; car_index < g_sim_active_car_count; car_index++) {
        if (cars[car_index].has_finished == 0 && cars[car_index].laps_completed > best_laps) {
            best_laps = cars[car_index].laps_completed;
        }
    }

    for (car_index = 0; car_index < g_sim_active_car_count; car_index++) {
        if (cars[car_index].has_finished == 0 && cars[car_index].laps_completed < best_laps) {
            eligible_count++;
            selected_index = car_index;
        }
    }

    if (!(eligible_count == 1 && g_race_network_mode != 4)) {
        if (g_app_pending_multiplayer_event_code != 3 || g_race_network_mode != 4) {
            return;
        }
    }

    if (g_app_pending_multiplayer_event_code == 3 && g_race_network_mode == 4) {
        selected_index = g_app_pending_multiplayer_participant_index;
    }

    car = &cars[selected_index];
    /* weather_values[0] sert ici de marque « déjà éliminée » (0 puis 1). */
    if (car->weather_values[0] != 0.0) {
        return;
    }

    ft_diag_debug_log("BIL %d RACEEND %d BLOW %.3f", selected_index, car->has_finished,
             car->weather_values[0]);

    car->is_recovering_fall = 1;
    g_sim_dynamic_effect_request.words[0] = 3;
    g_sim_dynamic_effect_request.words[1] = (int32_t)(car->rear_axle_x * 1024.0);
    g_sim_dynamic_effect_request.words[2] = (int32_t)(car->position_y * 1024.0);
    g_sim_dynamic_effect_request.words[3] = (int32_t)(car->rear_axle_z * 1024.0);
    g_sim_dynamic_effect_request.words[4] = selected_index;
    g_sim_dynamic_effect_request.words[5] = 0;
    g_sim_dynamic_effect_request.words[6] = 0x50;
    g_sim_dynamic_effect_request.words[7] = 1;
    ft_sim_insert_dynamic_world_object(&g_sim_dynamic_effect_request);

    car->weather_values[0] = 1.0;
    /* Bizarrerie d'origine : le son de l'explosion est placé sur la première voiture, pas sur
     * la voiture éliminée. */
    ft_sound_start_positional_sound(0, 2, 4, 0, 0xc000, 0x55f0, 0,
        (float)cars[0].position_x,
        (float)cars[0].position_z);
    car->has_finished = 1;
    car->finish_position = car->race_position;

    if ((g_race_is_two_players == 0 && cars[0].has_finished == 1) ||
            (g_race_is_two_players == 1 && cars[0].has_finished == 1 &&
             cars[1].has_finished == 1)) {
        if (0.0 > g_dynamic_world_object_distance_gate_value) {
            FT_ELIMINATION_DISTANCE_WORD(0) = 0;
            g_race_finish_banner_timers[0] = 0;
            FT_ELIMINATION_DISTANCE_WORD(1) = 0;
            g_race_finish_banner_timers[1] = 0;
        }
    }

    if (g_settings_race.language == 0) {
        sprintf(message, "%s IS OUT", FT_ELIMINATION_PARTICIPANTS[selected_index].name);
    } else if (g_settings_race.language == 1) {
        sprintf(message, "%s IST AUSGESCHIEDEN", FT_ELIMINATION_PARTICIPANTS[selected_index].name);
    } else if (g_settings_race.language == 2) {
        sprintf(message, "%s \310 FUORI", FT_ELIMINATION_PARTICIPANTS[selected_index].name);
    } else if (g_settings_race.language == 3) {
        sprintf(message, "%s ESTA FUERA", FT_ELIMINATION_PARTICIPANTS[selected_index].name);
    } else if (g_settings_race.language == 4) {
        sprintf(message, "%s bR UTE", FT_ELIMINATION_PARTICIPANTS[selected_index].name);
    } else if (g_settings_race.language == 5) {
        sprintf(message, "%s EST ELIMINE", FT_ELIMINATION_PARTICIPANTS[selected_index].name);
    }

    if (g_race_is_two_players == 0) {
        ft_app_add_timed_message(message, 0x50, 8, -1);
    } else {
        ft_app_add_timed_message(message, 0x50, 8, 0);
        ft_app_add_timed_message(message, 0x50, 8, 1);
    }

    g_race_result_row_count++;
    g_sim_remaining_participant_count--;
    if (g_sim_remaining_participant_count == 1) {
        for (car_index = 0; car_index < g_sim_active_car_count; car_index++) {
            car = &cars[car_index];
            if (car->has_finished == 0) {
                car->has_finished = 1;
                car->finish_position = car->race_position;
                if (0.0 > g_dynamic_world_object_distance_gate_value) {
                    FT_ELIMINATION_DISTANCE_WORD(0) = 0;
                    g_race_finish_banner_timers[car_index] = 0;
                    FT_ELIMINATION_DISTANCE_WORD(1) = 0;
                }
                g_race_result_row_count = g_sim_active_car_count;
            }
        }
    }

    if (g_race_network_mode == 3) {
        g_app_pending_multiplayer_event_code = 3;
        g_app_pending_multiplayer_participant_index = selected_index;
    }

    if (selected_index == 0 ||
            (selected_index == 1 && g_race_is_two_players == 1)) {
        g_sim_trackside_camera_index = 3;
        g_app_observed_car_switch_delay = 100;
        FT_ELIMINATION_DISTANCE_WORD(0) = 0;
        g_race_finish_banner_timers[selected_index] = 0;
        FT_ELIMINATION_DISTANCE_WORD(1) = 0;
    }
}
#undef FT_ELIMINATION_CARS
#undef FT_ELIMINATION_PARTICIPANTS
#undef FT_ELIMINATION_DISTANCE_WORD



/* Tracking declarations are read here so the 21 existing bodies keep their context. */
#undef FT_RACE_SESSION_DEFER_TRACKING_DECLARATIONS
#include "game/application/race_session.h"
