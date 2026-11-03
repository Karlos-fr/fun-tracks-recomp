/**
 * @file software_rasterizer_command_list.h
 * @brief Distributeur des listes de commandes du rastériseur et préparation de ses
 * tables.
 */
#ifndef FUNTRACKS_SOFTWARE_RASTERIZER_COMMAND_LIST_H
#define FUNTRACKS_SOFTWARE_RASTERIZER_COMMAND_LIST_H

#include "game/base_types.h"

/*
 * Recomp (étape 8.2) : distributeur des listes de commandes du rastériseur, en C. Les commandes
 * d'une couleur (types 0 et 15) sont tracées par render/software/ft_render_flat ; les autres
 * passent encore une à une par le distributeur assembleur d'origine (0x0044F219).
 */

/**
 * @brief Trace une liste de commandes (FtRenderCommandList : commandes, image, table d'ombrage, découpe).
 *        Avec skip_scene_commands, seules les commandes de remplissage (type 0, le fond) sont tracées : la
 *        carte graphique trace le reste de la scène en 3D.
 * @param list Liste de commandes.
 * @param skip_scene_commands Non nul pour ne tracer que le fond.
 * @return 0, ou -1 sur un type de commande inconnu (comme l'original, qui s'arrête là).
 */
int ft_raster_draw_command_list(const void *list, int skip_scene_commands);

/**
 * @brief Prépare le rastériseur pour une image (1 400 × 600 au plus) : noyau assembleur 0x0044F1A0 en 32
 *        bits, qui prend ses arguments dans EAX, EBX et ESI et remplit ses tables ; le C n'en a pas besoin.
 * @param width Largeur de l'image.
 * @param height Hauteur de l'image.
 * @param context État du noyau assembleur (ignoré en 64 bits).
 */
void ft_raster_initialize_kernels(uint32_t width, uint32_t height, uint8_t *context);

/**
 * @brief 64 bits : pose la découpe d'une liste de commandes, comme l'entrée du distributeur d'origine
 *        (0x0044F219).
 * @param min_x Bord gauche.
 * @param min_y Bord haut.
 * @param max_x Bord droit (compris).
 * @param max_y Bord bas (compris).
 */
void ft_raster_set_list_clip(int32_t min_x, int32_t min_y, int32_t max_x, int32_t max_y);

#endif
