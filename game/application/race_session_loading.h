/**
 * @file race_session_loading.h
 * @brief Données globales définies par race_session_loading.c.
 */
#ifndef FT_GAME_APPLICATION_RACE_SESSION_LOADING_H
#define FT_GAME_APPLICATION_RACE_SESSION_LOADING_H

#include "game/base_types.h"
#include "game/simulation/car.h"

#ifdef __cplusplus
extern "C" {
#endif

extern uint8_t *g_level_color_file_buffer;
extern uint8_t *g_level_shadow_data;
extern uint8_t *g_race_color_lookup_table;
extern int32_t g_race_is_two_players;
extern uint8_t *g_race_large_work_buffer;
extern FtSimRaceParticipant *g_race_participant_base;
extern uint8_t *g_race_small_work_buffer_a;
extern uint8_t *g_race_small_work_buffer_b;
extern uint8_t *g_race_world_render_data;

#ifdef __cplusplus
}
#endif

#endif
