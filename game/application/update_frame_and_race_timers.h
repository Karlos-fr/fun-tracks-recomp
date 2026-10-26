/**
 * @file update_frame_and_race_timers.h
 * @brief Horloges de la course : temps d'image et participant actif ; les routines sont
 * déclarées dans race_session.h.
 */
#ifndef FT_APPLICATION_UPDATE_FRAME_AND_RACE_TIMERS_H
#define FT_APPLICATION_UPDATE_FRAME_AND_RACE_TIMERS_H

#include "game/application/race_session.h"

/** Participant dont les commandes sont traitées. */
extern int32_t g_app_active_race_participant_index;
/** Temps de l'image en cours, en unités de jeu. */
extern double g_app_simulation_frame_delta;

#endif
