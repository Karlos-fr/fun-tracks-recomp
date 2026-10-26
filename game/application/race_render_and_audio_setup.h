/* Race render configuration, renderer resources, race timing reset and game audio assets (0x0041F390-0x0041FE4F). */
#ifndef FT_RACE_RENDER_AND_AUDIO_SETUP_H
#define FT_RACE_RENDER_AND_AUDIO_SETUP_H

#include "game/application/race_session.h"

void ft_app_select_race_render_configuration(void);
/** Remet à jour les images du tableau de bord pour la configuration de rendu choisie. */
void ft_app_apply_race_renderer_resource_set(void);
void ft_app_reset_race_timing_state(void);
void ft_app_initialize_game_audio_assets(void);

#endif /* FT_RACE_RENDER_AND_AUDIO_SETUP_H */
