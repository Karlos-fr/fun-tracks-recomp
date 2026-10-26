/**
 * @file update_race_participant_rankings.h
 * @brief Classement des participants ; les routines sont déclarées dans
 * race_session.h.
 */
#ifndef FT_APPLICATION_UPDATE_RACE_PARTICIPANT_RANKINGS_H
#define FT_APPLICATION_UPDATE_RACE_PARTICIPANT_RANKINGS_H

#include "game/application/race_session.h"

/** Comparaison avec le fantôme à l'arrivée (1 : le fantôme est devant, 2 : le joueur), écrite et
 *  lue par aucun code. */
extern int32_t g_race_unread_ghost_comparison;

#endif
