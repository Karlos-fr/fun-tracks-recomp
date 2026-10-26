/**
 * @file region_rendering.h
 * @brief Fond des menus : chargement de MenuBkg.dat et dessin des régions (cadres arrondis) des
 * pages de menu et des écrans hors course.
 */
#ifndef FUNTRACKS_REGION_RENDERING_H
#define FUNTRACKS_REGION_RENDERING_H

#include "game/base_types.h"

/** Charge MenuBkg.dat et prépare la table de correspondance des caractères des menus. */
void ft_gfx_load_menu_background_data(void);

/** Libère les données de MenuBkg.dat. */
void ft_gfx_release_menu_background_data(void);

/** Libère toutes les régions enregistrées et repart d'une liste vide. */
void ft_gfx_reset_region_node_chain(void);

/**
 * Ajoute une région rectangulaire à dessiner : bord gauche x, ligne logique du menu, largeur en
 * pixels, décalage vertical en pixels, et remap_mode non nul pour passer les couleurs par la
 * table de correspondance.
 */
void ft_gfx_append_region_node(int x, int logical_row, int width, int vertical_offset, int remap_mode);

/** Dessine toutes les régions enregistrées dans l'image target_base (row_stride_bytes octets par
 *  ligne), avec leurs coins et leurs bords selon les régions voisines. */
void ft_gfx_render_region_node_chain_to_buffer(unsigned char *target_base, int row_stride_bytes);

#endif /* FUNTRACKS_REGION_RENDERING_H */
