/**
 * @file render_race_hud_status.h
 * @brief Interface de course : positions et sprites ; la routine est déclarée dans
 * race_presentation.h.
 */
#ifndef FT_APPLICATION_RENDER_RACE_HUD_STATUS_H
#define FT_APPLICATION_RENDER_RACE_HUD_STATUS_H

#include "game/application/race_presentation.h"
#include "render/software/software_renderer.h"

/** Position des emplacements de l'interface de course (X puis Y). */
extern int32_t g_race_hud_slot_x[24];
/** Position verticale des emplacements de l'interface de course. */
extern int32_t g_race_hud_slot_y[20];
/** Voiture fantôme en course : réglage is_ghost_car_enabled, forcé à 0 hors du mode de jeu 2
 *  ou dès que plus d'un participant n'est pas piloté par l'ordinateur. Définie avec l'affichage
 *  du tableau de bord (render_race_hud_status.c). */
extern int32_t g_race_is_ghost_car_enabled;
/** Échelle et rotation des sprites du tableau de bord. */
extern FtSoftwareRendererTransform g_race_sprite_transform;

#endif
