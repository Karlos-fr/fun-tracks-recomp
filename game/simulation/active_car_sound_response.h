/**
 * @file active_car_sound_response.h
 * @brief Données globales définies par active_car_sound_response.c.
 */
#ifndef FT_GAME_SIMULATION_ACTIVE_CAR_SOUND_RESPONSE_H
#define FT_GAME_SIMULATION_ACTIVE_CAR_SOUND_RESPONSE_H

#include "game/base_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Caméra suivie après l'arrivée : 0 à 2 caméras fixes du circuit (FtSimTrackCamera, index
 * circuit x 3 + valeur), 3 caméra de la voiture observée. Changée par le joueur.
 */
extern int32_t g_sim_trackside_camera_index;

#ifdef __cplusplus
}
#endif

#endif
