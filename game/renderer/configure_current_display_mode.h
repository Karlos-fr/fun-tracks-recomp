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
/**
 * @brief Joue un son sans position.
 * @param block_index Bloc de la banque des menus.
 * @param resource_index Son dans le bloc.
 * @param volume Volume.
 * @param playback_rate_hz Fréquence de lecture, en hertz.
 * @return La poignée de la voix, 0 si elle n'a pu partir, -1 si la file des sons est inactive.
 */
int32_t ft_gfx_start_non_positional_sound(
    uint32_t block_index,
    uint32_t resource_index,
    uint32_t volume,
    uint32_t playback_rate_hz);
/**
 * @brief Présente l'image logicielle des menus.
 * @return Le code de ft_render_flip_graphics_surface.
 */
int32_t ft_gfx_present_software_framebuffer(void);
/**
 * @brief Temps écoulé depuis l'appel précédent en unités de jeu, 0,01 au lieu de 0 et plafonné à 10,8.
 * @return Le temps écoulé.
 */
double ft_gfx_update_and_read_clamped_application_time_delta(void);
/**
 * @brief Traite la file des sons si elle est active.
 * @return Le code de ft_audio_process_sound_queue, ou 0 si la file est inactive.
 */
int32_t ft_gfx_process_sound_queue_if_enabled(void);

#endif /* FUNTRACKS_RENDERER_CONFIGURE_CURRENT_DISPLAY_MODE_H */
