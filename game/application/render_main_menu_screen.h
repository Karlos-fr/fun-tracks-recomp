/**
 * @file render_main_menu_screen.h
 * @brief Écran du menu principal, résultats et aperçus des objets.
 */
#ifndef FUNTRACKS_APPLICATION_RENDER_MAIN_MENU_SCREEN_H
#define FUNTRACKS_APPLICATION_RENDER_MAIN_MENU_SCREEN_H

#include "game/application/main_menu_runtime.h"

/**
 * Dessine le menu principal dans l'image de fond des menus : régions de fond des libellés de la page
 * affichée et de ses valeurs, ou le générique, puis les messages (touche déjà affectée, confirmations,
 * calibrage des manettes et des pédales).
 */
void ft_app_render_main_menu_screen(void);
/** Dessine les résultats de la course dans les menus. */
void ft_app_render_race_results(void);
/** Écrit une durée pour les résultats et rend le texte. */
char *ft_app_format_duration_for_race_results(double elapsed_seconds);
/** Dessine l'aperçu d'un objet du monde dans les menus (voiture qui
 *  tourne). */
void ft_app_render_menu_world_object_preview(
    int32_t object_key,
    int32_t angle_delta,
    double preview_scale,
    int32_t x_offset,
    int32_t y_offset);
/** Submit a software-render state to the rasterizer dispatcher.
 * Recomp (étape 8.2) : distributeur en C (raster/renderer/software_rasterizer_command_list.c). */
int ft_app_submit_menu_software_render_state(const FtSoftwareRenderParameters *state);
/** Avance la séquence de rendu active et envoie son état au
 *  rendu logiciel. */
void ft_app_advance_and_submit_software_render_frame(void);
/**
 * Remet les réglages des menus (g_settings_menu) à leurs valeurs par défaut : options, voitures,
 * noms PL1 et PL2, touches des deux joueurs, langue française.
 *
 * Parameters: none.
 * Returns: nothing.
 */
void ft_app_initialize_input_defaults(void);

#endif /* FUNTRACKS_APPLICATION_RENDER_MAIN_MENU_SCREEN_H */
