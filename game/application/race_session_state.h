/**
 * @file race_session_state.h
 * @brief État de la session de course, maillages spéciaux et table des bandes 800 × 405.
 */
#ifndef FT_RACE_SESSION_STATE_H
#define FT_RACE_SESSION_STATE_H

#include "game/application/race_session.h"

/** Remet à zéro l'état de la session de course et prépare le fantôme. */
void ft_app_initialize_race_session_state(void);
/** Reconstruit les enregistrements des maillages spéciaux du circuit. */
void ft_app_rebuild_special_level_mesh_records(void);
/** Prépare la table des bandes d'octets du mode 800 × 405. */
void ft_app_initialize_800x405_byte_band_lookup(void);

#endif /* FT_RACE_SESSION_STATE_H */
