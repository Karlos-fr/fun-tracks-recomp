/**
 * @file update_participant_speed_range_flags.c
 * @brief Règles de vitesse propres à certains circuits (0x00434580).
 *
 * Fichier d'origine à part, entre deux fichiers du monde dynamique (0x00434380 et 0x00434840) ;
 * sans constante.
 */
#include "game/application/update_participant_speed_range_flags.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "game/application/race_session_loading.h"
#include "game/application/track_asset_names.h"
#include "game/application/update_frame_and_race_timers.h"
#include "game/application/world_asset_loading.h"
#include "game/simulation/participant_speed_range_flags.h"
#define FT_CAR_STATE ((FtSimCar *)(uintptr_t)FT_CAR_STATE_BASE)

#include "game/application/race_session.h"
#define FT_SPEED_RULE_MODE g_race_speed_range_rule_mode
#define FT_PARTICIPANT_0_RANGE_FLAG g_sim_participant0_speed_range_flag
#define FT_PARTICIPANT_1_RANGE_FLAG g_sim_participant1_speed_range_flag
#define FT_ACTIVE_PARTICIPANT g_app_active_race_participant_index
#define FT_SELECTED_TRACK g_app_selected_track_index
#define FT_RACE_MODE g_race_is_two_players
#define FT_CAR_STATE_BASE g_car_state_base

/**
 * @brief Pose le drapeau de zone de vitesse du participant actif (joueur 1, ou joueur 2 en course à deux).
 * @param value Valeur du drapeau.
 */
static __inline void set_active_participant_speed_range_flag(int32_t value)
{
    if (FT_ACTIVE_PARTICIPANT == 0) {
        FT_PARTICIPANT_0_RANGE_FLAG = value;
    } else if (FT_ACTIVE_PARTICIPANT == 1 && FT_RACE_MODE == 1) {
        FT_PARTICIPANT_1_RANGE_FLAG = value;
    }
}

/* Origine : 0x00434580 UpdateParticipantSpeedRangeFlags. */
/** Règles de vitesse propres à certains circuits (zones où le
 *  participant actif doit ralentir). */
void ft_app_update_participant_speed_range_flags(void)
{
    int32_t race_value;

    /* W12 PHASE: signed range rule for track zero. */
    if (FT_SPEED_RULE_MODE == 1 && FT_SELECTED_TRACK == 0) {
        race_value = FT_CAR_STATE[FT_ACTIVE_PARTICIPANT].track_segment;
        if (race_value > 45 && race_value < 120) {
            set_active_participant_speed_range_flag(1);
        }
    }
    if (FT_SPEED_RULE_MODE == 1 && FT_SELECTED_TRACK == 0) {
        race_value = FT_CAR_STATE[FT_ACTIVE_PARTICIPANT].track_segment;
        if (race_value <= 45 || race_value >= 120) {
            set_active_participant_speed_range_flag(0);
        }
    }

    /* W12 PHASE: narrow absolute range rule for track one. */
    if (FT_SPEED_RULE_MODE == 3 && FT_SELECTED_TRACK == 1) {
        race_value = abs(FT_CAR_STATE[FT_ACTIVE_PARTICIPANT].track_segment);
        if (race_value > 0 && race_value < 30) {
            set_active_participant_speed_range_flag(1);
        }
    }
    if (FT_SPEED_RULE_MODE == 3 && FT_SELECTED_TRACK == 1) {
        race_value = abs(FT_CAR_STATE[FT_ACTIVE_PARTICIPANT].track_segment);
        if (race_value <= 0 || race_value >= 30) {
            set_active_participant_speed_range_flag(0);
        }
    }

    /* W12 PHASE: broad absolute range rule for track four. */
    if (FT_SPEED_RULE_MODE == 2 && FT_SELECTED_TRACK == 4) {
        race_value = abs(FT_CAR_STATE[FT_ACTIVE_PARTICIPANT].track_segment);
        if (race_value > 28 && race_value < 100) {
            set_active_participant_speed_range_flag(1);
        }
    }
    if (FT_SPEED_RULE_MODE == 2 && FT_SELECTED_TRACK == 4) {
        race_value = abs(FT_CAR_STATE[FT_ACTIVE_PARTICIPANT].track_segment);
        if (race_value <= 28 || race_value >= 100) {
            set_active_participant_speed_range_flag(0);
        }
    }
}
#undef FT_CAR_STATE
