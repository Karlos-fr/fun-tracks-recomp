/**
 * @file race_load_profile.c
 * @brief Recomp (docs/RECOMP_LAYER_PLAN.md, étape 4) : profil de chargement d'une course (voir
 * race_load_profile.h).
 *
 * Origine : aucune ; ajout de la recomp.
 */
#include "game/application/race_load_profile.h"
#include "render/ft_render_resources.h"

#include <stddef.h>

/** Course jouée : tout est chargé, réglages lus dans fun_win.btz. */
static const FtRaceLoadProfile k_played_race = { 1, 1, 1, 1, 1, 1, NULL, FT_RENDER_OWNER_RACE };

static const FtRaceLoadProfile *s_profile = &k_played_race;

/** @brief Profil en service (voir race_load_profile.h). */
const FtRaceLoadProfile *ft_race_load_profile(void)
{
    return s_profile;
}

/** @brief Choisit le profil des chargements qui suivent (voir race_load_profile.h). */
void ft_race_set_load_profile(const FtRaceLoadProfile *profile)
{
    s_profile = profile != NULL ? profile : &k_played_race;
}
