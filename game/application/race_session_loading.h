/**
 * @file race_session_loading.h
 * @brief Données chargées pour la session de course : couleurs, ombres, zones de travail et
 * participants.
 */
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

/** Contenu du fichier des couleurs du circuit (.COL). */
extern uint8_t *g_level_color_file_buffer;
/** Ombres du circuit (fichier .SHD), passées au rendu logiciel. */
extern uint8_t *g_level_shadow_data;
/** Table de correspondance des couleurs du niveau, publiée comme table active du rendu logiciel
 *  pendant la course. */
extern uint8_t *g_race_color_lookup_table;
/** Course à deux joueurs sur écran partagé (réglage is_two_players, 0 ou 1), recopié au départ
 *  de la course ; la voiture 1 est alors pilotée par le second joueur. */
extern int32_t g_race_is_two_players;
/** Grande zone de travail de la course (fond composé de la pause et des messages). */
extern uint8_t *g_race_large_work_buffer;
/** Participants de la course (FtSimRaceParticipant[8]). */
extern FtSimRaceParticipant *g_race_participant_base;
/** Petite zone de travail de la course, allouée au chargement. */
extern uint8_t *g_race_small_work_buffer_a;
/** Petite zone de travail de la course, allouée au chargement. */
extern uint8_t *g_race_small_work_buffer_b;
/** Données de rendu du monde chargées avec le niveau, passées à la scène du monde. */
extern uint8_t *g_race_world_render_data;

#ifdef __cplusplus
}
#endif

#endif
