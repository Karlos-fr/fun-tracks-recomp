/**
 * @file race_render_and_audio_setup.h
 * @brief Configuration de rendu de la course, ressources de rendu, temps et sons du jeu.
 */
#ifndef FT_RACE_RENDER_AND_AUDIO_SETUP_H
#define FT_RACE_RENDER_AND_AUDIO_SETUP_H

#include "game/application/race_session.h"

/** Choisit la configuration de rendu de la course (0, 1 ou 2) selon le
 *  mode graphique et le nombre de vues. */
void ft_app_select_race_render_configuration(void);
/** Remet à jour les images du tableau de bord pour la configuration de rendu choisie. */
void ft_app_apply_race_renderer_resource_set(void);
/** Remet à zéro les temps de la course. */
void ft_app_reset_race_timing_state(void);
/** Charge les sons du jeu. */
void ft_app_initialize_game_audio_assets(void);

#endif /* FT_RACE_RENDER_AND_AUDIO_SETUP_H */
