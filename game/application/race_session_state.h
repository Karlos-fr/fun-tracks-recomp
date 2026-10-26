/* Race session state reset, special level meshes and the 800x405 band lookup (0x0041FE50-0x0042022F). */
#ifndef FT_RACE_SESSION_STATE_H
#define FT_RACE_SESSION_STATE_H

#include "game/application/race_session.h"

void ft_app_initialize_race_session_state(void);
void ft_app_rebuild_special_level_mesh_records(void);
void ft_app_initialize_800x405_byte_band_lookup(void);

#endif /* FT_RACE_SESSION_STATE_H */
