/**
 * @file update_car_looping_sound_voices.h
 * @brief Sons en boucle des voitures et objets de la voiture fantôme.
 */
#ifndef FUNTRACKS_UPDATE_CAR_LOOPING_SOUND_VOICES_H
#define FUNTRACKS_UPDATE_CAR_LOOPING_SOUND_VOICES_H

#include "game/simulation/car_simulation_runtime.h"

/** Sons en boucle de deux voitures et, s'il y a lieu, du fantôme. */
extern void ft_sim_update_car_looping_sound_voices(void);
/** Applique une image du fantôme à sa caisse et à ses quatre roues. */
void ft_sim_update_ghost_car_objects(void);

#endif
