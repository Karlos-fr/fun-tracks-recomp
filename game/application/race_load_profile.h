/**
 * @file race_load_profile.h
 * @brief Recomp (docs/RECOMP_LAYER_PLAN.md, étape 4) : profil de chargement d'une course.
 *
 * Le code des courses charge tout ce qu'une course jouée demande. La course de démo des menus
 * (menu_demo.h) en charge moins : pas d'écran de chargement, de son, de HUD, de fantôme ni de CD,
 * et elle garde l'affichage des menus. L'appelant choisit le profil avant de charger ; le
 * chargement lit ce qu'il doit faire dans le profil en service.
 *
 * Origine : aucune ; ajout de la recomp.
 */
#ifndef FUNTRACKS_RACE_LOAD_PROFILE_H
#define FUNTRACKS_RACE_LOAD_PROFILE_H

#include "game/settings/settings_file.h"

/** Ce qu'un chargement de course prépare. */
typedef struct FtRaceLoadProfile {
    int shows_loading_screen; /**< Écran de chargement : image du circuit et barre de progression. */
    int loads_sound;          /**< Sons de la course. */
    int loads_interface;      /**< HUD : polices, images et ressources de rendu de l'interface. */
    int loads_ghost;          /**< Enregistrement du fantôme. */
    int plays_cd_audio;       /**< Piste du CD audio. */
    int sets_race_display;    /**< Mode graphique et mise en page de la course (sinon ceux des menus). */
    /** NULL : réglages lus dans fun_win.btz ; sinon les réglages des menus, passés à cette fonction. */
    void (*configure_settings)(FtSettings *settings);
    int resource_owner;       /**< Propriétaire des zones déclarées au rendu (FtRenderResourceOwner). */
} FtRaceLoadProfile;

/**
 * @brief Profil en service.
 * @return Le profil choisi par ft_race_set_load_profile, ou celui d'une course jouée.
 */
const FtRaceLoadProfile *ft_race_load_profile(void);

/**
 * @brief Choisit le profil des chargements et de la course qui suivent.
 * @param profile Profil, ou NULL pour celui d'une course jouée.
 */
void ft_race_set_load_profile(const FtRaceLoadProfile *profile);

#endif
