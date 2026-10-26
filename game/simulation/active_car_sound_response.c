/**
 * @file active_car_sound_response.c
 * @brief Choix de la caméra du bord de piste après l'arrivée (l'auditeur des sons la suit).
 */
#include "game/simulation/car_simulation_runtime.h"
#include "game/simulation/active_car_sound_response.h"



/**
 * Caméra suivie après l'arrivée : 0 à 2 caméras fixes du circuit (FtSimTrackCamera, index
 * circuit x 3 + valeur), 3 caméra de la voiture observée. Changée par le joueur.
 */
/* Origine : 0x00563D20 g_FtCarSoundReferenceVariant. */
int32_t g_sim_trackside_camera_index;
