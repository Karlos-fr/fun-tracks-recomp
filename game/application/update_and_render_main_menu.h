/**
 * @file update_and_render_main_menu.h
 * @brief Image du menu principal et dessin des ressources de rendu.
 */
#ifndef FUNTRACKS_APPLICATION_UPDATE_AND_RENDER_MAIN_MENU_H
#define FUNTRACKS_APPLICATION_UPDATE_AND_RENDER_MAIN_MENU_H

#include "game/application/main_menu_runtime.h"
#include "render/software/sprite_descriptor.h"
#include "game/application/menu_network_session.h"
#include "game/settings/settings_file.h"

/** Palette de travail (768 octets) où se calculent les fondus du frontend avant d'être installée. */
extern uint8_t *g_menu_blend_palette;
/** Avance de l'animation de rotation de l'image choisie sur la page de sélection (0 : immobile) ; l'échelle vaut 1 - 0,005 fois ce temps. */
extern int32_t g_menu_selector_spin_time;

/**
 * Image des menus : réglages liés à la page affichée, images du choix de voiture et de circuit, fond
 * animé, puis la page (image de fond des menus copiée par dessus), le carrousel des voitures, la page de
 * la session réseau et les coins de l'écran.
 */
void ft_app_update_and_render_main_menu(void);
/**
 * @brief Dessine une ressource de rendu à une position en pixels.
 * @param resource Ressource du rendu logiciel.
 * @param x Abscisse, en pixels.
 * @param y Ordonnée, en pixels.
 * @return Le code de ft_render_draw_software_resource.
 */
int32_t ft_app_draw_software_resource_at_pixel_position(
    const FtSoftwareRendererResourceHandle *resource,
    int32_t x,
    int32_t y);
/**
 * @brief Dessine une ressource de rendu à une position en pixels, avec une transformation.
 * @param resource Ressource du rendu logiciel.
 * @param x Abscisse, en pixels.
 * @param y Ordonnée, en pixels.
 * @param scale Échelle.
 * @param angle Angle de rotation.
 * @return Le code de ft_render_draw_software_resource.
 */
int32_t ft_app_draw_software_resource_at_pixel_position_with_transform(
    const FtSoftwareRendererResourceHandle *resource,
    int32_t x,
    int32_t y,
    float scale,
    float angle);

/** Session réseau des menus (rôle, étape d'échange, nombre de joueurs). */
extern FtMenuNetworkSession g_menu_network_session;
/** Copie des menus : modifiée par les pages d'options, écrite dans fun_win.btz. Origine : 0x004BF580. */
extern FtSettings g_settings_menu;

#endif /* FUNTRACKS_APPLICATION_UPDATE_AND_RENDER_MAIN_MENU_H */
