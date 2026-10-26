/**
 * @file configure_current_display_mode.h
 * @brief Mode d'affichage, son des menus, présentation de l'image et horloge.
 */
#ifndef FUNTRACKS_RENDERER_CONFIGURE_CURRENT_DISPLAY_MODE_H
#define FUNTRACKS_RENDERER_CONFIGURE_CURRENT_DISPLAY_MODE_H

#include "game/renderer/display_menu_runtime.h"


/** Applique le mode d'affichage choisi dans les menus. */
void ft_gfx_configure_current_display_mode(void);
/** Prépare le son des menus et avertit s'il n'y a pas de
 *  carte son. */
void ft_gfx_initialize_menu_sound_and_warn_if_unavailable(void);
/** Joue un son sans position (bloc, ressource, volume, fréquence). */
int32_t ft_gfx_start_non_positional_sound(
    uint32_t block_index,
    uint32_t resource_index,
    uint32_t volume,
    uint32_t playback_rate_hz);
/** Présente l'image logicielle des menus. */
int32_t ft_gfx_present_software_framebuffer(void);
/** Temps écoulé depuis l'appel précédent en unités de
 *  jeu, 0,01 au lieu de 0 et plafonné à 10,8. */
double ft_gfx_update_and_read_clamped_application_time_delta(void);
/** Traite la file des sons si elle est active. */
int32_t ft_gfx_process_sound_queue_if_enabled(void);

#endif /* FUNTRACKS_RENDERER_CONFIGURE_CURRENT_DISPLAY_MODE_H */
