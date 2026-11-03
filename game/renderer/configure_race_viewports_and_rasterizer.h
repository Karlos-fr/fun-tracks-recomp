/**
 * @file configure_race_viewports_and_rasterizer.h
 * @brief Vues de la course, préparation du rastériseur et présentation.
 */
#ifndef FUNTRACKS_CONFIGURE_RACE_VIEWPORTS_AND_RASTERIZER_H
#define FUNTRACKS_CONFIGURE_RACE_VIEWPORTS_AND_RASTERIZER_H
#include "game/renderer/race_render_runtime.h"
#include "game/data/global_data_links.h"


/** Règle les rectangles des vues des participants et le
 *  rastériseur logiciel. */
void __cdecl ft_gfx_configure_race_viewports_and_rasterizer(void);
/**
 * @brief Prépare le rastériseur pour une image : pont vers le noyau (EAX largeur, EBX hauteur, ESI contexte),
 *        dont le résultat est ignoré.
 * @param width Largeur de l'image.
 * @param height Hauteur de l'image.
 * @param context État du noyau.
 * @return 1.
 */
int32_t ft_gfx_initialize_software_rasterizer_for_frame(
    uint32_t width,
    uint32_t height,
    uint8_t *context);
/**
 * @brief Présente l'image (pilote graphique).
 * @return Le code de ft_gfx_present_frame_impl.
 */
int32_t ft_gfx_present_frame(void);
/** Envoie une liste de commandes vide au rendu logiciel. */
void ft_gfx_submit_empty_software_render_command_stream(void);

#endif
