/**
 * @file game_settings.h
 * @brief Les deux copies des réglages du jeu (structure : game/settings/settings_file.h).
 *
 * Deux copies : g_settings_menu, modifiée par les menus et écrite dans
 * le fichier, et g_settings_race, relue depuis le fichier au départ de chaque course.
 *
 * Origine : FUN_WIN.EXE 0x004BF580 (copie des menus) et 0x005C2170 (copie de la course) ; champs
 * établis d'après les menus d'options, l'initialisation des réglages (0x004047E0) et la lecture du
 * fichier au départ de la course (0x00418C70), vérifiés sur le fichier d'origine de l'installeur.
 */
#ifndef FT_GAME_SETTINGS_H
#define FT_GAME_SETTINGS_H

#include <stddef.h>
#include "game/base_types.h"
#include "game/settings/settings_file.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Copie des menus : modifiée par les pages d'options, écrite dans fun_win.btz. Origine : 0x004BF580. */
extern FtSettings g_settings_menu;
/** Copie de la course : relue depuis fun_win.btz au départ de chaque course. Origine : 0x005C2170. */
extern FtSettings g_settings_race;

#ifdef __cplusplus
}
#endif

#endif /* FT_GAME_SETTINGS_H */
